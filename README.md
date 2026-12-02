# Micromon port

An Android port of Micromon (iOS, 2013), written in C++ on [Axmol](https://github.com/axmolengine/axmol).

This repository contains code only. The game's assets come from your own copy of the iOS game (`.ipa`) and are never committed here.

See [PLAN.md](PLAN.md) for the plan, findings and decisions.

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

## Known gaps in the original data

- `route_5.tmx` is listed in `MapPropertyData_SYSTEM.plist` but isn't in the IPA.
- `TestArea-hd.tmx` (a debug map) uses a tileset image that isn't in the IPA.
