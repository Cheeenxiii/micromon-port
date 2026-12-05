# Design principles

## A translation, not a remake

- Each class of the original game is translated into C++ from the binary: same logic, same constants, same order of operations, same strings and file names. Nothing is simplified, rebalanced or invented. Quirks and bugs of the original are kept, with a comment.
- The original is cocos2d-iphone 1.x, so Axmol (the maintained successor of cocos2d-x) has a direct counterpart for almost every engine class: sprites, sprite-frame plists, particle plists, TMX maps, BMFonts, actions and audio.
- Emulating the iOS binary (for example with touchHLE) was rejected: it isn't a port, and iOS 6 era APIs such as GameKit and StoreKit are poorly covered. libGDX was rejected too: it has no loaders for cocos2d particles and sprite sheets, and no cocos2d-style scene graph.

## Only the game's own assets

- Every image, sound and font comes from the player's IPA. The port adds no art, fonts or sounds, and the repository never contains anything taken from the game.
- The launcher icon is made at build time from the game's own `iTunesArtwork`.
- Debug overlays are plain lines, off by default.

## Online and store features

- The online code (online arena, the pause menu's Arena screen, leaderboards, friends, Game Center, the game's web services) never uses the network. The game behaves as the original does on an iPhone with no connection: the internet check answers no, web requests fail, Game Center can't sign in, and every screen shows the original's own offline messages. `Source/core/Offline.h` holds the errors iOS reports in that case, and `Source/core/GameKit.h` the Game Center classes as they behave offline (never signed in, Game Center's screens close or fail on the next frame). Where the original checks the iOS version, the port answers as iOS 7 or later.
- cocoslive high scores are dropped: the service no longer exists and the game never shows them.
- Real-money purchases in the shop succeed for free and grant what they normally would. Their price shows as $0.00. The in-game currency works as in the original. The game's own purchase helpers are translated too, over `Source/core/StoreKit.h`, which fails like StoreKit with no App Store connection; the shop doesn't go through them.
- Analytics, ads and crash reporters (Flurry, AppsFlyer, TestFlight, `CPAd`) are dropped.

## Platforms

Android is the target. The Linux desktop build is used for development, and desktop platforms may become targets later. To keep the code portable:

- Game code never calls Android or JNI directly.
- Asset access and save paths go through one interface (`mm::writablePath()` for the save).
- On Android the save is `Android/data/org.micromonport.game/files/DATA`, in the app's external files folder, so it can be copied over USB without root. A save from an older build, kept in the private folder, is moved there at the first launch.
- The screen is the original's 4-inch iPhone screen: 568×320 points, the `-hd` assets at scale 2. Other screens show it whole, scaled to fit, with black bars; nothing is stretched or widened, because the full-screen art, battle backgrounds and menus were made for that size.
