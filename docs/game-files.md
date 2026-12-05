# Game files

## Supported IPAs

| File | Version | SHA-256 |
|---|---|---|
| `com.mogainteractive.micromon_1.3_ios-6.1_micromon_c2a3988f.ipa` | 1.3 | `1c945d3e739b5fb7df054912ecbad4deea9fc95427c5c738747e385132663fd8` |
| `com.mogainteractive.micromon_1.5.1_ios-6.1_micromon_a87387e9.ipa` | 1.5.1 | `9df55e949622dbeb4a7e2ad00e36a73adfd92e144393cc1a77421b61ce1991c4` |

The port is translated from the 1.3 binary. Both IPAs convert with `tools/ipa2apk.py`, which checks the hash and warns on any other file. The port follows 1.5.1 where its code changes still matter off iOS: the save version, the arena exit and the sign-in box (below).

Check a file with `sha256sum <file>` (or `Get-FileHash <file>` in PowerShell).

### Differences between 1.3 and 1.5.1

Of 4,474 files, 4,466 are byte-identical. The rest:

- **Version:** `CFBundleShortVersionString` is `1.5` and `CFBundleVersion` is `1.5.1`. Built with Xcode 6.1 and the iOS 8.1 SDK (1.3: Xcode 6.0, iOS 8.0 SDK).
- **Map data:** `town_aera_1-hd.tmx` has different `RECTCOLLISIONS` (105 rectangles become 104). They close gaps where the player could walk into scenery or off the map: the west and east edges, north of the centre, and next to the two doors. No other map, plist, image or sound changed. The port reads the map from the IPA, so only a build from the 1.5.1 IPA has the fix.
- **Icon:** `iTunesArtwork` is a JPEG instead of a PNG.
- **Binary:** same 540 classes, ivars and method signatures, and no game string or plist key changed. What changed:
  - Party backup: `-[GameData createPartyBackup]` and `restorePartyBackup` keep the party mutable and skip an empty backup. In 1.3 a restored party was immutable, so changing it later could crash. The port's party is a value copy and already behaves like 1.5.1.
  - Save version: `-[GameData loadGame]` writes `GameVersion` 5 instead of 4. Nothing reads the difference. The port writes 5.
  - Arena exit: `-[OnlineArena onExit]` no longer restores the party backup. It ran when the arena pushed the battle scene. The port follows 1.5.1.
  - Sign-in box: `-[AuthenticationBox dealloc]` cancels its profile request before releasing it. The port does the same.
  - iOS 8 display: `-[AppDelegate applicationDidFinishLaunching:]` also keeps Retina off for an iPad in landscape, and `-[RootViewController willRotateToInterfaceOrientation:duration:]` (a width/height swap on rotation) was removed. Not relevant to the port.
  - Logs only: `-[GameTitle init]` logs "32-BIT"; `-[OnlineBattleManager recoverPartyFor:]` logs the party.
  - No effect: `+[MicroBoards parse*]` check for a nil line, and `WebRequest` returns early on a nil connection or delegate.
- **Packaging:** `ResourceRules.plist` is gone; the code signature and `iTunesMetadata.plist` differ.

## What the IPA contains

Findings from 1.3.

| Item | Finding |
|---|---|
| Bundle | `com.mogainteractive.micromon`, min iOS 6.1, landscape only, iPhone and iPad. |
| Binary | `Mobimon`, Mach-O armv7, Objective-C, about 4.6 MB, not encrypted (`cryptid=0`). 540 classes: 165 game classes to port, plus cocos2d (234), third-party SDKs and debug code (87), online features (36) and helpers replaced by Axmol (16). |
| Engine | cocos2d-iphone 1.x (OpenGL ES 1), CocosDenshion `SimpleAudioEngine`, SneakyJoystick. |
| Data | Mostly plists: `EventActionsData` (event scripts), `Mobimon`, `SkillsData`, `Items`, `QuestData2`, `TrainerData`, `MobsData`, `MapPropertyData`, `Switches`... The real data are the `*_SYSTEM.plist` files: `NSKeyedArchiver` archives wrapping a base64 nested archive. |
| Assets | 3,337 PNG (3,254 `-hd`), 788 plists (sprite sheets, particles, data), 117 TMX maps, 59 BMFonts, 84 WAV and 56 MP3, 1 TTF. |
| Third-party | Flurry, AppsFlyer, TestFlight, ads (`CPAd`), Game Center, StoreKit, cocoslive, an online arena (`OnlineArena`, `MLinkerArena`). |

Known gaps in the original data:

- `route_5.tmx` is listed in `MapPropertyData_SYSTEM.plist` but isn't in the IPA.
- `TestArea-hd.tmx`, a debug map, uses a tileset image that isn't in the IPA.

## Converting the assets

`tools/ipa2apk.py extract` writes the converted assets to a folder; `tools/ipa2apk.py build` also packs them into the shell APK and signs it (see [building.md](building.md)).

- **Images:** 2,899 PNGs are Apple "CgBI" PNGs (BGRA, premultiplied alpha, raw deflate) that Android can't decode. They are rebuilt as standard PNGs.
- **Greyscale images:** 43 PNGs are greyscale (41 with alpha), among them the walking smoke, clouds, fog, some attack effects and bitmap fonts. iOS expanded them to RGBA on load. Axmol 2.11 expands them wrongly (grey with alpha comes out green, plain grey turns see-through), so they are re-encoded as RGB(A) with the same pixels.
- **Data:** `NSKeyedArchiver` archives and binary plists become XML plists, which is what Axmol reads.
- **Maps:** TMX tilesets point to `../../Official_Tilesets/...`; the paths are rewritten to flat file names.
- **Audio:** WAV becomes OGG Vorbis (optional). Renamed files are listed in `micromon_assets.json`.
- **Duplicates:** SD files that have an `-hd` version are dropped, and the `-hd` suffix is removed. The port always loads the `-hd` art.
