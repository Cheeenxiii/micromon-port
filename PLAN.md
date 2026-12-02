# Micromon → Android port plan

## 1. What the IPA contains (findings, `31240-Micromon-v1-3.ipa`)

| Item | Finding | Consequence |
|---|---|---|
| Bundle | `com.mogainteractive.micromon` v1.3, min iOS 6.1, landscape only, iPhone + iPad | Target landscape, 480×320 design resolution |
| Binary | `Mobimon`, Mach-O **armv7 only**, Objective-C, ~4.6 MB, **already decrypted** (`cryptid=0`) | It can't run on Android as is, but Ghidra can read it to recover the logic |
| Engine | **cocos2d-iphone 1.x** (`CCDirectorIOS`, `EAGLView`, `ES1Renderer`, OpenGL ES 1), CocosDenshion `SimpleAudioEngine`, SneakyJoystick | Maps almost 1:1 onto cocos2d-x / **Axmol** |
| Game code | ~300 game classes (`PROBattle*`, `Game`, `Player`, `OMap`, `Hatchery*`, `MicroWheel*`, `Agora*`, `MLinker*`, `Online*`, `Quest*`…) | Battle, overworld, menus and meta systems have to be reimplemented |
| Game data | Mostly **data-driven** plists: `EventActionsData(_SYSTEM)` (event scripts, e.g. `Dialog`, `PlayerDirection`, `Bubblex`), `Mobimon`, `SkillsData`, `Items`, `QuestData2`, `TrainerData`, `MobsData`, `MapPropertyData`, `Switches`… | A script interpreter plus loaders covers much of the content |
| Assets | 3,337 PNG (3,254 `-hd`), 788 plist (sprite sheets, particles, data), 117 TMX maps, 59 BMFont `.fnt`, 84 WAV + 56 MP3, 1 TTF | All formats are standard cocos2d formats |
| ⚠ PNG | **2,899 PNGs are Apple "CgBI" crushed PNGs** (BGRA, premultiplied, raw deflate) | The converter has to rebuild them as standard PNGs, because Android can't decode CgBI |
| ⚠ TMX | Tilesets point to `../../Official_Tilesets/...` | The converter rewrites these paths to flat file names |
| Third-party / online | Flurry, AppsFlyer, TestFlight, ads (`CPAd`), Game Center, StoreKit IAP, cocoslive, `micromongame.com`, online arena (`MLinker`) | These services are dead or unwanted, so they get dropped or stubbed (see decisions) |

SHA-256 of the reference IPA: `1c945d3e739b5fb7df054912ecbad4deea9fc95427c5c738747e385132663fd8`

## 2. Approach

**Clean-room-style reimplementation, assets supplied by the user.**

- This repo holds only original code. It never contains or ships copyrighted game assets.
- The game is written in C++ on **Axmol** (the maintained successor of cocos2d-x). Axmol supports cocos2d sprite-frame plists, particle plists, TMX maps, BMFonts, actions/animations and audio natively, so each original class (`CCSprite`, `CCTMXTiledMap`, `CCParticleSystemQuad`, `CCLabelBMFont`, `CCMenu`…) has a direct counterpart.
- Logic is recovered from three sources: the data plists (most of the content), Ghidra disassembly of the decrypted binary (formulas, AI, event-command semantics, save format), and observing the original game.
- Build output is a **"shell" APK** with the engine and game code but no assets. The `ipa2apk` tool fills it with assets from the user's IPA.

### Porting pipeline (script-driven)

Everything that can be generated is generated. The rest is translated method by method from cleaned-up disassembly, never written from memory.

```
Ghidra headless ──► classes.json + per-method lifted code   (tools/re/)
classes.json    ──► C++ headers + .cpp stubs, 1:1 with ObjC (tools/codegen/)
plists          ──► data structs + loaders                  (tools/codegen/)
event Types     ──► interpreter handler stubs + examples    (tools/codegen/)
stubs           ──► filled in class by class from the lifted code
```

- `tools/re/`: Ghidra headless scripts. They export each ObjC class (superclass, ivars with types, methods) to `classes.json`, decompile every method, and resolve `objc_msgSend` selectors, ivar offsets and string constants, so each method reads close to the original ObjC.
- `tools/codegen/`: generators that turn `classes.json` into the C++ skeleton, turn the inferred plist schemas into structs and loaders, and turn the event-action catalogue into handler stubs.
- Manual step: translate each stub from its lifted code. Retain/release is dropped, UIKit/GameKit calls are replaced, and cocos2d 1.x calls are mapped to Axmol.
- `tools/progress.py` counts the methods still stubbed, per class and overall.

Status (2026-12-02): `ipa2apk.py extract` and `tools/re/run_re.sh` work end to end. The binary has 540 classes; 155 game classes (3,169 methods) are to be ported, and 10 more need review. The rest is cocos2d (234), dropped SDKs and debug code (87), online (36) and replaced helpers (16).

Data findings:
- The game's real data are the `*_SYSTEM.plist` files: `NSKeyedArchiver` archives wrapping a base64 nested archive. The converter decodes them.
- `route_5.tmx` is referenced but missing from the IPA.
- Caveat: close translation makes the C++ a derivative of the original code. That's fine for a personal port, but publishing the code would be a legal grey area.

Two alternatives were considered and rejected:
- **Emulating the iOS binary** (e.g. touchHLE): not a clean port, and touchHLE has poor coverage of iOS 6 era APIs (GameKit, StoreKit…).
- **libGDX**: viable, but it would need custom loaders for cocos2d particle and sprite-sheet plists and a cocos2d-style scene graph. Axmol already provides these.

## 3. Deliverable A: `tools/ipa2apk.py` (CLI, Python 3 stdlib + Android build-tools)

```
python3 ipa2apk.py Micromon.ipa -o Micromon.apk [--shell micromon-shell.apk] [--keystore …] [--no-ogg]
```

Steps:
1. Check the IPA: it must be a zip with `Payload/Mobimon.app` inside. Warn on a SHA-256 mismatch, because other versions may still work.
2. Extract the asset files only: png, plist, tmx, fnt, ttf, wav, mp3. The binary, `_CodeSignature` and SDK docs are skipped.
3. Convert:
   - CgBI PNG → standard PNG: drop the CgBI chunk, inflate the raw deflate, swap BGRA→RGBA, un-premultiply, write a new PNG. Uses multiprocessing.
   - Binary plists → XML plists, because Axmol only reads XML plists.
   - TMX tileset `source` paths → flat file names.
   - WAV → OGG with `ffmpeg`, optional (the 8 MB BGM WAVs get much smaller).
   - Keep the `-hd` variants and fall back to SD files when no `-hd` file exists.
4. Write the converted assets into the shell APK's `assets/` folder (stored uncompressed for audio and PNG), then run `zipalign` and `apksigner`. A local debug keystore is generated on first run.
5. Print a summary: number of files converted, final APK size, and how to install with `adb install`.

The shell APK is checked in as a release artifact, or built by `./gradlew assembleRelease`, so end users only need Python and the build-tools.

## 4. Deliverable B: the port (`android/` + `src/` in Axmol)

| Phase | Content |
|---|---|
| **P0 Reverse-engineering groundwork** | Ghidra project for `Mobimon` (armv7 + ObjC metadata). Dump classes and methods. Catalogue **every** event action `Type` and its parameters, all plist schemas, and the save format. Output: `docs/` specs. |
| **P1 Engine skeleton** | Axmol Android project (arm64-v8a, plus x86_64 for the emulator). Landscape. 480×320 design resolution with `-hd` assets at 2×, letterboxed or extended for 18:9–21:9 screens. Asset manager and scene stack. |
| **P2 Loaders** | Sprite frames and animations, BMFonts, TMX, particle plists, audio (BGM + SFX), data plists → C++ structs. |
| **P3 Overworld** | Map rendering, layers and weather (`WeatherLayer`, `CloudLayer`, `FogTerrain`), player movement with a virtual joystick, collisions, NPCs, warps, **event script interpreter** (largest piece), dialogs and message boxes, switches and variables. |
| **P4 Battle** (`PROBattle*`) | Turn manager, skills and elements, damage and accuracy formulas from the binary, AI, capture, XP and level-up, loot, party switch, items, battle UI. |
| **P5 Menus and meta** | Title, profile creation, starter selection, party, backpack, Agora shop, hatchery, quests, album/dex, fast travel, MicroWheel, settings, save/load (with autosave on `onPause`). |
| **P6 Online and third-party** | Remove Flurry, AppsFlyer, TestFlight and ads. Disable Game Center, cocoslive and online arena/MLinker, or keep them local only. Handle IAP according to the decision in section 6. |
| **P7 Android polish and QA** | Back button, lifecycle and audio focus, immersive mode, notch-safe layout, performance on low-end devices. Full playthrough checklist per area and map. |

The repo starts with P0+P1 and `ipa2apk` together, because the tool is needed to get assets onto a device at all. The phases after that run in order.

## 5. What's missing on this machine

| Needed | Status | Purpose |
|---|---|---|
| JDK 17+ | ✅ OpenJDK 21 | Gradle / AGP |
| Python 3, ffmpeg, cmake, ninja, clang, git, adb, keytool | ✅ present | Tooling |
| **Android SDK cmdline-tools** (`sdkmanager`) | ❌ | Installs everything below |
| **Android build-tools 35** (`aapt2`, `zipalign`, `apksigner`) | ❌ | Building and signing APKs, and `ipa2apk` |
| **Android platform 35** + platform-tools | ❌ (adb exists only from the distro) | Compile SDK |
| **Android NDK** (the version Axmol pins, r23c–r27) | ❌ | C++ build |
| **Axmol** source (git clone) | ❌ | Engine |
| **PowerShell 7 (`pwsh`)** | ❌ | Axmol's `setup.ps1` / `axmol build` scripts. Plain CMake + Gradle can be used instead. |
| **Ghidra 12.2** + **JDK 25** (Temurin, in `~/tools`, used only by Ghidra) | ✅ installed | Disassembling the armv7 binary |
| Disk | 54 GB free (88% used) | Enough: SDK+NDK+Axmol ≈ 10–15 GB, extracted assets ≈ 2 GB |
| **Android test device** (arm64, USB debugging) or emulator image | ? | Running the port |
| **A way to run the original as reference**: 32-bit iOS device (iOS ≤ 10), recordings, or touchHLE | ? | Checking that behaviour matches |

## 6. Decisions (2026-12-02)

1. **IAP / premium currency.** The currency system stays as in the original. Every item that was a real-money purchase in the shop costs nothing: the purchase succeeds immediately and grants what it normally would. No store SDK.
2. **Online features** (online arena, MLinker, leaderboards, Game Center, cocoslive). They are not implemented. Each one gets only the stub needed for the game to boot and for menus not to crash (hidden or "unavailable" entry). vs-AI modes may come later, once the main game is complete.
3. **Engine.** Axmol (C++).
4. **Platforms.** Android is the only target for now. PC (Linux/Windows) may come later; Switch is dropped. The code has to stay portable:
   - All platform-specific code lives in `src/platform/`. Game code never calls Android/JNI directly.
   - Input goes through an abstract action layer (`Move`, `Confirm`, `Cancel`, `Menu`…), fed by touch now and by gamepad and keyboard later. No game logic reads raw touches.
   - Asset access and save paths go through one interface, so they can be swapped per platform.
   - PC comes almost for free: Axmol builds for Linux and Windows natively, and a Linux desktop build will already exist as the dev loop.
6. **No original art.** Every visual and audio element comes from the game's own assets, extracted from the user's IPA. We don't draw, generate or add art, fonts or sounds. Engine template assets are removed. App icons are generated at build time from the game's own icon (`iTunesArtwork`). Debug overlays (collision boxes) are plain lines, off by default.
5. **Android NDK.** r27d (27.3.13750724). Axmol's default r23d is only on Google's CI and no longer downloadable, and r27+ also covers the 16 KB page-size requirement of Android 15+.

## 7. Status and next steps (2026-12-03)

Done:
- Tooling: converter, reverse-engineering pipeline, generated skeleton (all classes compile), transpiler (289 methods), porting guide.
- Translated: GameData (complete), the event system (interpreter framework plus all 101 action handlers), Event, the dialog and message boxes, bubbles and emotions, overworld movement and collisions.
- In game (desktop build): the start map, NPCs and B002's opening cutscene with dialogs, effects and animations.
- Progress: 1177/3184 game methods (37%). The event handlers count as parts of one original method (-[Game interpretEvent:]).

Open integration items:
- Game container ivars hold nodes in the original: retype `_grasses` to `ax::Vector<Grass*>`, `_agujas` to `ax::Vector<Aguja*>`, `_particles` to a node vector and `_bubblexes` to `ax::Map<std::string, Bubblex*>` (EventActions keeps bubblexes in side storage for now).
- Getters that return ax::Object* but should be typed: `Sunburst::getBase` (Node*), `SpawnAnimation::getBody` (Sprite*), `Bubble::getSprite` (Sprite*), `MicroWheel::sceneWithEggType` (Scene*), `Game::eventCollidesWith`/`eventOverlapsWith` (Event*), `EagleView::getEvents` (mutable container).
- `Treasure` (gold/diamond storage) and `Guardian` are stubs: gold and diamonds read as 0.
- A screenshot-to-texture helper for Hatchery/Shop (`AWScreenshot takeAsTexture`).
- `perfectCamera` and the camera, `checkJoystick:` (corner push, stamina, grass), `Player::getFrontRect` and the title screen (`GameTitle`, which also does the new-game flow) are not translated yet.

Next steps:
1. The rest of Game: the themed files GameGrass, GameVisuals, GameMap, GamePuzzles, GameInterface and Game.cpp (one file at a time).
2. The battle system (PROBattle*, split PROBattleScene like Game), plus AnimationEngine.
3. Menus and meta screens (title, backpack, album, hatchery, quests, shop, MicroWheel).
4. Review pass over PORT-AUTO methods; run the transpiler again after the type fixes.
