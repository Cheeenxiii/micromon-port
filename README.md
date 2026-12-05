# Micromon port

A native port of Micromon (iOS, 2013) to Android, written in C++ on [Axmol](https://github.com/axmolengine/axmol).

The original game's Objective-C classes are translated one by one into C++, with cocos2d-iphone calls mapped to Axmol.

All of the original's classes are translated. The story, battles and menus play on desktop and Android; testing is still going on (see [docs/known-issues.md](docs/known-issues.md)). The online features are translated too, but there is no server: they fail the way the original does without a connection.

Requires your own copy of the game (`.ipa`). This repository contains code only: the game's assets are converted from your IPA and are never committed here. Supported files are listed in [docs/game-files.md](docs/game-files.md).

The port is AI-assisted.

## Documentation

- [docs/building.md](docs/building.md): build the port and make an APK from your IPA.
- [docs/game-files.md](docs/game-files.md): supported IPAs, what they contain and how the assets are converted.
- [docs/design-principles.md](docs/design-principles.md): what the port does and doesn't do, and why.
- [docs/porting.md](docs/porting.md): how classes are recovered from the binary and translated.
- [docs/known-issues.md](docs/known-issues.md): open problems.

## License

Licensed under the [GPL-3.0](LICENSE). Micromon and its assets belong to their owners and are not covered by this license.
