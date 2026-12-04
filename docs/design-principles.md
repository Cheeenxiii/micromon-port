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

- Online features (online arena, MLinker, leaderboards, Game Center, cocoslive) are not implemented. Each has only the stub needed for the game to boot and for its menus not to crash. Battles against the AI may come later.
- Real-money purchases in the shop succeed for free and grant what they normally would. The in-game currency works as in the original. There is no store SDK.
- Analytics, ads and crash reporters (Flurry, AppsFlyer, TestFlight, `CPAd`) are dropped.

## Platforms

Android is the target. The Linux desktop build is used for development, and desktop platforms may become targets later. To keep the code portable:

- Game code never calls Android or JNI directly.
- Asset access and save paths go through one interface.
- The layout is the original's iPhone layout: 480×320 design resolution, fixed height, the `-hd` assets at scale 2. On wider screens the sides are filled with black, and full-screen pictures are centred in the visible area.
- Battles use the 4-inch iPhone layout (568 pt wide) on wider screens, centred, with black bands on both sides. Their backgrounds, zoom shots and panels were made for that width at most.
