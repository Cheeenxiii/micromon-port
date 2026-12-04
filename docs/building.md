# Building

## Requirements

- Axmol 2.11.5, with `AX_ROOT` pointing at it.
- CMake, Ninja and a C++20 compiler for the desktop build.
- For Android: the Android SDK (build-tools 35, platform 35), NDK r27d and PowerShell 7 (`pwsh`, used by Axmol's build scripts).
- For the converter: Python 3.9+, ffmpeg, and `zipalign`, `apksigner` (Android build-tools) and `keytool` (JDK) to sign APKs.

The NDK is pinned to r27d (27.3.13750724) in `.axproj`. Axmol's default, r23d, is no longer downloadable, and r27 also covers the 16 KB page size required from Android 15.

## Desktop (Linux)

The desktop build is the fast development loop.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build --target Micromon -j
```

Convert the assets once, then run:

```bash
python3 tools/ipa2apk.py extract Micromon.ipa -o assets_out/
MICROMON_ASSETS=/path/to/assets_out build/bin/Micromon/Micromon
```

The source list is globbed: run the configure step again after adding or removing files.

Controls:

- Arrows or WASD move the player; Shift runs.
- F3 toggles the collision overlay.

## Android

Build the shell APK, which holds the engine and the game code but no assets:

```bash
axmol build -p android -a arm64 -cc clang-r27d
```

The APK appears in `proj.android/app/build/outputs/apk/release/`. Fill it with the assets from your IPA and sign it:

```bash
python3 tools/ipa2apk.py build Micromon.ipa --shell proj.android/app/build/outputs/apk/release/Micromon-release-unsigned.apk -o Micromon.apk
adb install -r Micromon.apk
```

A debug keystore is generated on the first run. `--build-tools` points at a specific build-tools folder; `--no-ogg` keeps the sounds as WAV.

The package is `org.micromonport.game`. Runtime log lines `TODO_PORT: <method>` name the untranslated methods a run reached (`adb logcat | grep TODO_PORT`).

## Environment variables

| Variable | Effect |
|---|---|
| `MICROMON_ASSETS` | Folder of converted assets (desktop). |
| `MICROMON_DEBUG=1` | Start with the collision overlay on. |
| `MICROMON_START=map,x,y` | Start on a map at a tile (1-based, y from the bottom). |
| `MICROMON_SWITCHES=A=YES,B=NO` | Set story switches before the first scene. |
| `MICROMON_ITEMS=A=n,B=m` | Set backpack amounts, by item name (e.g. `Golden Chip=20`). |
| `MICROMON_HURT=n` | Set the HP of every party monster to n (below its maximum), to try healing items. |
| `MICROMON_LOAD=file` | Start from a save: a copy of the `DATA` file the game writes in its data folder. |
| `MICROMON_ROUTE=step;step;...` | Play a scripted route for testing. The steps are documented in `Source/game/DebugRoute.h`. |
| `MICROMON_ROUTE_LIVE=file` | Keep reading route steps appended to this file once the route is done. |
| `MICROMON_SHOTS` | Folder for the route's screenshots. |

The debug variables have no effect when unset.
