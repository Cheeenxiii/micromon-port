#!/usr/bin/env python3
"""ipa2apk: build a playable Micromon APK from your own copy of the iOS game.

The port's shell APK ships code only. This tool takes the game's assets from
a Micromon .ipa you supply, converts them to formats the Android port reads,
and packs them into the shell APK.

  python3 ipa2apk.py extract Micromon.ipa -o assets_out/
      Convert the assets into a folder (for the desktop dev build or inspection).

  python3 ipa2apk.py build Micromon.ipa --shell micromon-shell.apk -o Micromon.apk
      Convert, pack into the shell APK, zipalign and sign.

Requirements: Python 3.9+, ffmpeg (to fix Apple-crushed PNGs and to encode
audio), and for `build` the Android SDK build-tools (zipalign, apksigner) plus
keytool from a JDK.
"""
from __future__ import annotations

import argparse
import base64
import concurrent.futures as cf
import hashlib
import json
import os
import plistlib
import posixpath
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import zipfile
import zlib
from pathlib import Path

KNOWN_IPA_SHA256 = {
    "1c945d3e739b5fb7df054912ecbad4deea9fc95427c5c738747e385132663fd8": "Micromon 1.3",
    "9df55e949622dbeb4a7e2ad00e36a73adfd92e144393cc1a77421b61ce1991c4": "Micromon 1.5.1",
}
APP_DIR_RE = re.compile(r"^Payload/[^/]+\.app/")
ASSET_EXTS = {".png", ".plist", ".tmx", ".fnt", ".ttf", ".wav", ".mp3"}
SKIP_NAMES = {"Info.plist"}          # iOS bundle metadata, not a game asset
ASSET_ROOT_IN_APK = "assets/game/"   # where the port looks for assets
MANIFEST_NAME = "micromon_assets.json"
PNG_SIG = b"\x89PNG\r\n\x1a\n"
JPEG_SIG = b"\xff\xd8\xff"

# Files stored uncompressed in the APK (already compressed, or read by mmap).
STORE_EXTS = {".png", ".ogg", ".mp3", ".ttf"}


def log(msg: str) -> None:
    print(msg, flush=True)


def die(msg: str) -> "NoReturn":  # noqa: F821
    print(f"error: {msg}", file=sys.stderr)
    sys.exit(1)


# --------------------------------------------------------------------------
# Apple CgBI PNG -> standard PNG
# --------------------------------------------------------------------------
def _png_chunks(data: bytes):
    off = 8
    while off + 8 <= len(data):
        ln, typ = struct.unpack(">I4s", data[off:off + 8])
        yield typ, data[off + 8:off + 8 + ln]
        off += 12 + ln


def _mkchunk(typ: bytes, body: bytes) -> bytes:
    crc = zlib.crc32(typ + body) & 0xFFFFFFFF
    return struct.pack(">I", len(body)) + typ + body + struct.pack(">I", crc)


def is_cgbi(data: bytes) -> bool:
    return data[:8] == PNG_SIG and data[12:16] == b"CgBI"


def cgbi_to_premultiplied_png(data: bytes) -> bytes:
    """Rewrite a CgBI PNG as a standard PNG whose pixels are still premultiplied.

    CgBI stores BGRA in a raw-deflate stream. PNG row filters predict each byte
    from the same channel of neighbouring pixels, so swapping B and R inside
    the *filtered* rows is equivalent to swapping them in the pixels: no
    unfiltering is needed.
    """
    ihdr, idat = None, []
    for typ, body in _png_chunks(data):
        if typ == b"IHDR":
            ihdr = body
        elif typ == b"IDAT":
            idat.append(body)
    if ihdr is None or not idat:
        raise ValueError("CgBI PNG without IHDR/IDAT")
    w, h, depth, ctype, _, _, interlace = struct.unpack(">IIBBBBB", ihdr)
    if depth != 8 or interlace != 0 or ctype not in (2, 6):
        raise ValueError(f"unsupported CgBI layout depth={depth} type={ctype} interlace={interlace}")
    bpp = 4 if ctype == 6 else 3
    raw = bytearray(zlib.decompress(b"".join(idat), -15))
    stride = w * bpp + 1
    if len(raw) != stride * h:
        raise ValueError("CgBI pixel data has unexpected size")
    for y in range(h):
        s = y * stride + 1
        row = raw[s:s + w * bpp]
        row[0::bpp], row[2::bpp] = row[2::bpp], row[0::bpp]
        raw[s:s + w * bpp] = row
    return (PNG_SIG + _mkchunk(b"IHDR", ihdr)
            + _mkchunk(b"IDAT", zlib.compress(bytes(raw), 1))
            + _mkchunk(b"IEND", b""))


def convert_cgbi(data: bytes, out: Path) -> None:
    png = cgbi_to_premultiplied_png(data)
    has_alpha = png[25] == 6  # IHDR colour type byte
    vf = ["-vf", "unpremultiply=inplace=1"] if has_alpha else []
    cmd = ["ffmpeg", "-v", "error", "-y", "-f", "png_pipe", "-i", "-", *vf,
           "-pix_fmt", "rgba" if has_alpha else "rgb24", "-pred", "mixed",
           "-frames:v", "1", "-update", "1", str(out)]
    p = subprocess.run(cmd, input=png, capture_output=True)
    if p.returncode != 0:
        raise RuntimeError(f"ffmpeg failed on {out.name}: {p.stderr.decode(errors='replace')[:400]}")


def is_grey_png(data: bytes) -> bool:
    """Greyscale PNG, with or without alpha (IHDR colour type 0 or 4)."""
    return data[:8] == PNG_SIG and data[12:16] == b"IHDR" and data[25] in (0, 4)


def convert_grey_png(data: bytes, out: Path) -> None:
    """Re-encode a greyscale PNG as RGB(A) with the same pixels.

    iOS expanded these to RGBA when loading them. Axmol 2.11 loads them as R8/RG8 and expands them wrongly
    (grey+alpha becomes grey, alpha, grey, alpha: a green tint; grey becomes grey in every channel,
    alpha included), so the smoke puffs, some fonts and attack effects came out green or see-through.
    """
    has_alpha = data[25] == 4
    cmd = ["ffmpeg", "-v", "error", "-y", "-f", "png_pipe", "-i", "-",
           "-pix_fmt", "rgba" if has_alpha else "rgb24", "-pred", "mixed",
           "-frames:v", "1", "-update", "1", str(out)]
    p = subprocess.run(cmd, input=data, capture_output=True)
    if p.returncode != 0:
        raise RuntimeError(f"ffmpeg failed on {out.name}: {p.stderr.decode(errors='replace')[:400]}")


# --------------------------------------------------------------------------
# Other converters
# --------------------------------------------------------------------------
def unarchive(data: bytes):
    """Decode an NSKeyedArchiver plist into plain dicts/lists/scalars.

    Foundation collections become dicts/lists. Any other class becomes a dict
    with a "$class" key holding the class name.
    """
    arc = plistlib.loads(data)
    objs = arc["$objects"]
    memo: dict[int, object] = {}

    def res(v):
        return obj(v.data) if isinstance(v, plistlib.UID) else v

    def obj(i: int):
        if i in memo:
            return memo[i]
        o = objs[i]
        if o == "$null":
            return None
        if not (isinstance(o, dict) and "$class" in o):
            return o
        cname = objs[o["$class"].data]["$classname"]
        if "NS.keys" in o:
            d: dict = {}
            memo[i] = d
            for k, v in zip(o["NS.keys"], o["NS.objects"]):
                d[str(res(k))] = res(v)
            return d
        if "NS.objects" in o:
            lst: list = []
            memo[i] = lst
            lst.extend(res(v) for v in o["NS.objects"])
            return lst
        for key in ("NS.string", "NS.bytes", "NS.time"):
            if key in o:
                return o[key]
        d = {"$class": cname}
        memo[i] = d
        d.update({k: res(v) for k, v in o.items() if k != "$class"})
        return d

    return {k: res(v) for k, v in arc["$top"].items()}


def _unwrap_nested(v):
    """Some archives hold base64 strings that are themselves keyed archives."""
    if isinstance(v, str) and v.startswith("YnBsaXN0"):  # base64 of "bplist"
        try:
            inner = base64.b64decode(v, validate=True)
        except ValueError:
            return v
        if inner.startswith(b"bplist"):
            return _unwrap_nested(unarchive(inner))
    if isinstance(v, dict):
        return {k: _unwrap_nested(x) for k, x in v.items()}
    if isinstance(v, list):
        return [_unwrap_nested(x) for x in v]
    return v


def convert_plist(data: bytes) -> tuple[bytes, str]:
    """Return (XML plist, kind). Axmol only parses XML plists."""
    if not data.startswith(b"bplist"):
        return data, "plist"
    value = plistlib.loads(data)
    kind = "plist-binary"
    if isinstance(value, dict) and value.get("$archiver") == "NSKeyedArchiver":
        value = _unwrap_nested(unarchive(data))
        # The game's *_SYSTEM files are {"CORE": {"root": <data>}}; keep only <data>.
        if isinstance(value, dict) and set(value) == {"CORE"}:
            value = value["CORE"]
        if isinstance(value, dict) and set(value) == {"root"}:
            value = value["root"]
        kind = "plist-keyedarchive"
    return plistlib.dumps(value, fmt=plistlib.FMT_XML), kind


_TMX_SRC_RE = re.compile(rb'(<image\b[^>]*?\bsource=")([^"]+)(")')


def convert_tmx(data: bytes) -> bytes:
    """Point tileset images at flat file names (the IPA keeps every asset in one folder)."""
    return _TMX_SRC_RE.sub(lambda m: m.group(1) + posixpath.basename(m.group(2).replace(b"\\", b"/")) + m.group(3), data)


def convert_wav_to_ogg(data: bytes, out: Path) -> None:
    # Pipe the WAV through stdin: an open temp file can't be reopened by ffmpeg on Windows.
    cmd = ["ffmpeg", "-v", "error", "-y", "-f", "wav", "-i", "-", "-c:a", "libvorbis", "-q:a", "5", str(out)]
    p = subprocess.run(cmd, input=data, capture_output=True)
    if p.returncode != 0:
        raise RuntimeError(f"ffmpeg failed on {out.name}: {p.stderr.decode(errors='replace')[:400]}")


# --------------------------------------------------------------------------
# Extraction
# --------------------------------------------------------------------------
def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def safe_rel(name: str) -> str | None:
    """Path of an entry relative to the .app folder, or None if unsafe/outside."""
    m = APP_DIR_RE.match(name)
    if not m or name.endswith("/"):
        return None
    rel = name[m.end():]
    parts = rel.split("/")
    if any(p in ("", ".", "..") for p in parts) or rel.startswith("_CodeSignature/"):
        return None
    return rel


HD_REF_RE = re.compile(rb"([^\s\"'<>/=]+?)-hd(\.(?:png|plist|fnt|tmx|pvr|ccz))", re.I)


def strip_hd_name(rel: str) -> str:
    """X-hd.png -> X.png. The port only ships Retina assets, so it loads them
    under the plain names the original code asks for (cocos2d-iphone added the
    -hd suffix itself; Axmol has no such lookup)."""
    d, base = posixpath.split(rel)
    stem, ext = posixpath.splitext(base)
    if stem.endswith("-hd"):
        base = stem[:-3] + ext
    return posixpath.join(d, base)


def strip_hd_refs(data: bytes) -> bytes:
    """Rewrite references to -hd files inside text assets (TMX, FNT, XML plists)."""
    return HD_REF_RE.sub(rb"\1\2", data)


def select_assets(names: list[str]) -> dict[str, str]:
    """Map relative output path -> zip entry name, preferring -hd over SD duplicates."""
    picked: dict[str, str] = {}
    for name in names:
        rel = safe_rel(name)
        if rel is None:
            continue
        base = posixpath.basename(rel)
        stem, ext = posixpath.splitext(base)
        if ext.lower() not in ASSET_EXTS or base in SKIP_NAMES:
            continue
        picked[rel] = name
    # Drop SD files that have an -hd counterpart: the port always loads -hd.
    for rel in list(picked):
        d, base = posixpath.split(rel)
        stem, ext = posixpath.splitext(base)
        if not stem.endswith("-hd") and posixpath.join(d, f"{stem}-hd{ext}") in picked:
            del picked[rel]
    # Output names drop the -hd suffix (see strip_hd_name).
    return {strip_hd_name(rel): entry for rel, entry in picked.items()}


def _job(ipa: str, entry: str, rel: str, out_dir: str, ogg: bool) -> tuple[str, str, str]:
    """Convert one asset. Returns (rel_in, rel_out, kind)."""
    with zipfile.ZipFile(ipa) as z:
        data = z.read(entry)
    out = Path(out_dir, rel)
    out.parent.mkdir(parents=True, exist_ok=True)
    ext = out.suffix.lower()
    if ext == ".png":
        if is_cgbi(data):
            convert_cgbi(data, out)
            return rel, rel, "png-cgbi"
        if is_grey_png(data):
            convert_grey_png(data, out)
            return rel, rel, "png-grey"
        out.write_bytes(data)
        return rel, rel, "png"
    if ext == ".plist":
        xml, kind = convert_plist(data)
        out.write_bytes(strip_hd_refs(xml))
        return rel, rel, kind
    if ext == ".tmx":
        out.write_bytes(strip_hd_refs(convert_tmx(data)))
        return rel, rel, "tmx"
    if ext == ".fnt":
        out.write_bytes(strip_hd_refs(data))
        return rel, rel, "fnt"
    if ext == ".wav" and ogg:
        new = out.with_suffix(".ogg")
        convert_wav_to_ogg(data, new)
        return rel, str(Path(rel).with_suffix(".ogg")), "wav->ogg"
    out.write_bytes(data)
    return rel, rel, ext.lstrip(".")


def extract(ipa: Path, out_dir: Path, jobs: int, ogg: bool) -> dict:
    if not ipa.is_file():
        die(f"{ipa} not found")
    if shutil.which("ffmpeg") is None:
        die("ffmpeg is required (it repairs Apple-crushed PNGs). Install it and retry.")
    log(f"Checking {ipa.name} ...")
    digest = sha256_file(ipa)
    known = KNOWN_IPA_SHA256.get(digest)
    if known:
        log(f"  recognised: {known}")
    else:
        log(f"  warning: unknown IPA (sha256 {digest[:16]}...). Continuing, but only Micromon 1.3 and 1.5.1 are known.")
    try:
        z = zipfile.ZipFile(ipa)
    except zipfile.BadZipFile:
        die(f"{ipa} is not a valid .ipa (zip) file")
    with z:
        names = z.namelist()
        apps = {APP_DIR_RE.match(n).group(0) for n in names if APP_DIR_RE.match(n)}
        if len(apps) != 1:
            die("expected exactly one Payload/<name>.app folder in the IPA")
        app = apps.pop()
        if app + "EventActionsData.plist" not in names:
            die("this IPA does not look like Micromon (EventActionsData.plist missing)")
        sizes = {i.filename: i.file_size for i in z.infolist()}
    picked = select_assets(names)
    if out_dir.exists() and any(out_dir.iterdir()):
        die(f"{out_dir} is not empty; choose an empty or new folder")
    out_dir.mkdir(parents=True, exist_ok=True)
    log(f"Converting {len(picked)} assets with {jobs} workers ...")

    renamed: dict[str, str] = {}
    counts: dict[str, int] = {}
    # Biggest files first so the long PNG conversions don't end up last.
    order = sorted(picked.items(), key=lambda kv: -sizes[kv[1]])
    done = 0
    with cf.ProcessPoolExecutor(max_workers=jobs) as pool:
        futs = [pool.submit(_job, str(ipa), entry, rel, str(out_dir), ogg) for rel, entry in order]
        failures: list[str] = []
        for fut, (rel, _) in zip(futs, order):
            try:
                rel_in, rel_out, kind = fut.result()
            except Exception as e:  # report every bad file, not just the first
                failures.append(f"{rel}: {e}")
                continue
            counts[kind] = counts.get(kind, 0) + 1
            if rel_in != rel_out:
                renamed[rel_in] = rel_out
            done += 1
            if done % 250 == 0 or done == len(futs):
                log(f"  {done}/{len(futs)}")
    if failures:
        die(f"{len(failures)} file(s) failed to convert:\n  " + "\n  ".join(failures[:50]))

    manifest = {
        "format": 2,
        "hd_suffix_stripped": True,
        "source_sha256": digest,
        "source_version": known,
        "files": len(picked),
        "renamed": dict(sorted(renamed.items())),
    }
    (out_dir / MANIFEST_NAME).write_text(json.dumps(manifest, indent=1))
    size = sum(p.stat().st_size for p in out_dir.rglob("*") if p.is_file())
    log("Done: " + ", ".join(f"{v} {k}" for k, v in sorted(counts.items())))
    log(f"Output: {out_dir} ({size / 1e6:.0f} MB)")
    return manifest


# --------------------------------------------------------------------------
# APK packing
# --------------------------------------------------------------------------
def find_build_tool(name: str, override: str | None) -> str:
    if override:
        p = Path(override, name)
        if p.is_file():
            return str(p)
        die(f"{name} not found in {override}")
    found = shutil.which(name)
    if found:
        return found
    for env in ("ANDROID_HOME", "ANDROID_SDK_ROOT"):
        root = os.environ.get(env)
        if root and Path(root, "build-tools").is_dir():
            versions = sorted(Path(root, "build-tools").iterdir(), key=lambda p: [int(x) if x.isdigit() else 0 for x in re.split(r"[.-]", p.name)])
            for v in reversed(versions):
                if Path(v, name).is_file():
                    return str(Path(v, name))
    die(f"{name} not found: put Android build-tools on PATH, set ANDROID_HOME, or pass --build-tools")


def ensure_keystore(path: Path, alias: str, password: str) -> None:
    if path.is_file():
        return
    keytool = shutil.which("keytool") or die("keytool not found (it comes with a JDK)")
    path.parent.mkdir(parents=True, exist_ok=True)
    log(f"Creating local signing key {path} ...")
    subprocess.run([keytool, "-genkeypair", "-keystore", str(path), "-alias", alias,
                    "-keyalg", "RSA", "-keysize", "2048", "-validity", "10000",
                    "-storepass", password, "-keypass", password,
                    "-dname", "CN=Micromon local build"], check=True, capture_output=True)


ICON_RE = re.compile(r"^res/mipmap-[a-z]+(?:-v\d+)?/ic_launcher(?:_round)?\.png$")


def read_game_icon(ipa: Path) -> bytes | None:
    """The game's own App Store icon (iTunesArtwork at the IPA root: a PNG in 1.3, a JPEG in 1.5.1)."""
    with zipfile.ZipFile(ipa) as z:
        for name in ("iTunesArtwork", "iTunesArtwork@2x"):
            if name in z.namelist():
                data = z.read(name)
                if data[:8] == PNG_SIG or data[:3] == JPEG_SIG:
                    return data
    return None


def scaled_icon(icon: bytes, size: int) -> bytes:
    """Scale the icon (PNG or JPEG) to size x size and return it as a PNG."""
    fmt = "png_pipe" if icon[:8] == PNG_SIG else "jpeg_pipe"
    p = subprocess.run(["ffmpeg", "-v", "error", "-f", fmt, "-i", "-", "-vf",
                        f"scale={size}:{size}:flags=lanczos", "-frames:v", "1", "-f", "image2pipe",
                        "-vcodec", "png", "-"], input=icon, capture_output=True)
    if p.returncode != 0:
        raise RuntimeError(f"ffmpeg icon scaling failed: {p.stderr.decode(errors='replace')[:300]}")
    return p.stdout


def pack_apk(shell: Path, assets: Path, out: Path, args) -> None:
    if not shell.is_file():
        die(f"shell APK {shell} not found")
    zipalign = find_build_tool("zipalign", args.build_tools)
    apksigner = find_build_tool("apksigner", args.build_tools)
    unaligned = out.with_suffix(".unaligned.apk")
    aligned = out.with_suffix(".aligned.apk")
    icon = read_game_icon(args.ipa)
    if icon is None:
        log("  warning: no iTunesArtwork in the IPA; the launcher icon stays blank")
    log("Packing assets into the APK ...")
    with zipfile.ZipFile(shell) as src, zipfile.ZipFile(unaligned, "w") as dst:
        for info in src.infolist():
            n = info.filename
            if n.startswith(ASSET_ROOT_IN_APK) or n.startswith("META-INF/"):
                continue  # old assets / old signature
            data = src.read(n)
            if icon is not None and ICON_RE.match(n) and data[:8] == PNG_SIG:
                # Shell icons are blank placeholders: use the game's own icon at the same size.
                w = struct.unpack(">I", data[16:20])[0]
                data = scaled_icon(icon, w)
            dst.writestr(info, data)
        for p in sorted(assets.rglob("*")):
            if not p.is_file():
                continue
            arc = ASSET_ROOT_IN_APK + p.relative_to(assets).as_posix()
            method = zipfile.ZIP_STORED if p.suffix.lower() in STORE_EXTS else zipfile.ZIP_DEFLATED
            dst.write(p, arc, compress_type=method)
    log("Aligning ...")
    subprocess.run([zipalign, "-f", "-P", "16", "4", str(unaligned), str(aligned)], check=True)
    unaligned.unlink()
    ensure_keystore(Path(args.keystore), args.key_alias, args.ks_pass)
    log("Signing ...")
    subprocess.run([apksigner, "sign", "--ks", args.keystore, "--ks-key-alias", args.key_alias,
                    "--ks-pass", f"pass:{args.ks_pass}", "--key-pass", f"pass:{args.ks_pass}",
                    "--out", str(out), str(aligned)], check=True)
    aligned.unlink()
    Path(str(out) + ".idsig").unlink(missing_ok=True)
    log(f"Built {out} ({out.stat().st_size / 1e6:.0f} MB)")
    log(f"Install with:  adb install -r {out}")


# --------------------------------------------------------------------------
def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)

    def common(p):
        p.add_argument("ipa", type=Path, help="your Micromon .ipa")
        p.add_argument("-j", "--jobs", type=int, default=os.cpu_count() or 4, help="parallel workers")
        p.add_argument("--no-ogg", action="store_true", help="keep WAV audio instead of encoding OGG")

    pe = sub.add_parser("extract", help="convert assets into a folder")
    common(pe)
    pe.add_argument("-o", "--out", type=Path, required=True, help="output folder (empty or new)")

    pb = sub.add_parser("build", help="convert assets and build a signed APK")
    common(pb)
    pb.add_argument("--shell", type=Path, required=True, help="the port's shell APK (no assets)")
    pb.add_argument("-o", "--out", type=Path, default=Path("Micromon.apk"))
    pb.add_argument("--build-tools", help="folder containing zipalign and apksigner")
    default_ks = Path.home() / ".config" / "micromon" / "micromon-local.keystore"
    pb.add_argument("--keystore", default=str(default_ks), help=f"signing keystore (created if missing; default {default_ks})")
    pb.add_argument("--key-alias", default="micromon")
    pb.add_argument("--ks-pass", default="micromon-local", help="keystore password (local key only)")

    args = ap.parse_args()
    if args.cmd == "extract":
        extract(args.ipa, args.out, args.jobs, not args.no_ogg)
    else:
        with tempfile.TemporaryDirectory(prefix="micromon-assets-") as tmp:
            extract(args.ipa, Path(tmp, "a"), args.jobs, not args.no_ogg)
            pack_apk(args.shell, Path(tmp, "a"), args.out, args)


if __name__ == "__main__":
    main()
