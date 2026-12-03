# Micromon port

An Android port of Micromon (iOS, 2013), written in C++ on [Axmol](https://github.com/axmolengine/axmol).

This repository contains code only. The game's assets come from your own copy of the iOS game (`.ipa`) and are never committed here.

See [PLAN.md](PLAN.md) for the plan, findings and decisions.

## Supported game files

| File | Version | SHA-256 | Status |
|---|---|---|---|
| `com.mogainteractive.micromon_1.3_ios-6.1_micromon_c2a3988f.ipa` | 1.3 | `1c945d3e739b5fb7df054912ecbad4deea9fc95427c5c738747e385132663fd8` | **Reference.** The port is translated from this binary and tested with these assets. |
| `com.mogainteractive.micromon_1.5.1_ios-6.1_micromon_a87387e9.ipa` | 1.5.1 | `9df55e949622dbeb4a7e2ad00e36a73adfd92e144393cc1a77421b61ce1991c4` | **Supported.** `ipa2apk.py` recognises it and converts it. The port's code still follows the 1.3 binary, so the 1.5.1 code changes below are not ported. |

Check a file with `sha256sum <file>` (or `Get-FileHash <file>` in PowerShell). `ipa2apk.py` also checks the hash and warns on any other IPA.

### Differences between 1.3 and 1.5.1

Both IPAs are `Payload/Mobimon.app`, armv7 only, already decrypted (`cryptid=0`), min iOS 6.1. Of 4,474 files, 4,466 are byte-identical. The rest:

- **Version:** `CFBundleShortVersionString` is `1.5` and `CFBundleVersion` is `1.5.1`. Built with Xcode 6.1 / iOS 8.1 SDK (1.3: Xcode 6.0 / iOS 8.0 SDK).
- **Map data:** `town_aera_1-hd.tmx` has different `RECTCOLLISIONS`: about 20 rectangles moved or resized, one removed and one added. No other map, plist, image or sound changed.
- **Icon:** `iTunesArtwork` is a 1024×1024 JPEG instead of a PNG. `ipa2apk.py` accepts both and writes PNG launcher icons.
- **Binary (`Mobimon`):** same 540 classes, same ivars and method signatures. `-[RootViewController willRotateToInterfaceOrientation:duration:]` was removed. The code changed in about 20 methods, mostly small:
  - `AppDelegate applicationDidFinishLaunching:` (new 32-bit / iPad Retina checks and logs), `GameTitle init`.
  - `GameData createPartyBackup` / `restorePartyBackup` / `setupMobsStats`.
  - Online code: `MicroBoards parse*`, `OnlineArena onExit`, `OnlineBattleManager recoverPartyFor:`, `WebRequest`.
- **Packaging only:** `ResourceRules.plist` is gone; `_CodeSignature`, `iTunesMetadata.plist` and the crack marker file `Widow` differ.

## Building an APK from your IPA

```bash
python3 tools/ipa2apk.py build Micromon.ipa --shell micromon-shell.apk -o Micromon.apk
```

Requirements: Python 3.9+, ffmpeg, the Android SDK build-tools (`zipalign`, `apksigner`) and `keytool` from a JDK.

To only convert the assets into a folder (for the desktop dev build, or to inspect them):

```bash
python3 tools/ipa2apk.py extract Micromon.ipa -o assets_out/
```

What the converter does:

- **Images:** rebuilds Apple "CgBI" crushed PNGs (BGRA, premultiplied alpha) as standard PNGs.
- **Data:** decodes `NSKeyedArchiver` data files (`*_SYSTEM.plist`) and binary plists into XML plists.
- **Maps:** points TMX tileset paths at flat file names.
- **Audio:** encodes WAV as OGG Vorbis. Renamed files are listed in `micromon_assets.json`.
- **Duplicates:** drops SD files that have an `-hd` version.

## Building the port

The toolchain is the Android SDK (build-tools 35, platform 35, NDK r27d), Axmol 2.11.5 (`AX_ROOT`) and PowerShell 7.

Android shell APK (code only):

```bash
axmol build -p android -a arm64 -cc clang-r27d
```

The APK appears in `proj.android/app/build/outputs/apk/release/`. Pass it to `ipa2apk.py build --shell`.

Linux desktop build (the fast dev loop):

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo && cmake --build build --target Micromon -j
```

```bash
MICROMON_ASSETS=/path/to/assets_out build/bin/Micromon/Micromon
```

Controls on desktop:
- Arrows or WASD move the player; Shift runs.
- F3 toggles the collision overlay (`MICROMON_DEBUG=1` starts with it on).

## Known gaps in the original data

- `route_5.tmx` is listed in `MapPropertyData_SYSTEM.plist` but isn't in the IPA.
- `TestArea-hd.tmx` (a debug map) uses a tileset image that isn't in the IPA.
