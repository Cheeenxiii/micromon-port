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
