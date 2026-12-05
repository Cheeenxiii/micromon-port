# Micromon port

A native port of Micromon (iOS, 2013) to Android, written in C++ on [Axmol](https://github.com/axmolengine/axmol).

The original game's Objective-C classes are translated one by one into C++, with cocos2d-iphone calls mapped to Axmol.

All of the original's classes are translated. The story, battles and menus play on desktop and Android; testing is still going on (see [docs/known-issues.md](docs/known-issues.md)). The online features are translated too, but there is no server: they fail the way the original does without a connection.

Requires your own copy of the game (`.ipa`). This repository contains code only: the game's assets are converted from your IPA and are never committed here. Supported files are listed in [docs/game-files.md](docs/game-files.md).

The port is AI-assisted.

## Screenshots

| | |
|:-:|:-:|
| <img src="https://github.com/user-attachments/assets/e3f5604d-b263-41cb-8a9b-49365000dbfb" width="400" alt="Title screen"> | <img src="https://github.com/user-attachments/assets/101a5125-0c60-4409-9009-a6fd63999478" width="400" alt="Overworld"> |
| Title screen | Overworld |
| <img src="https://github.com/user-attachments/assets/bb86fc04-200e-4ca8-95d3-ef327aa07a00" width="400" alt="Battle"> | <img src="https://github.com/user-attachments/assets/c092d2b1-d08e-4c51-a170-6e400690a829" width="400" alt="M-Linker main menu"> |
| Battle | M-Linker main menu |
| <img src="https://github.com/user-attachments/assets/0ead222a-e3f6-4b78-8373-d393b5f21ccc" width="400" alt="M-Linker party menu"> | <img src="https://github.com/user-attachments/assets/7e2910cc-cbf2-4828-87b9-272850884947" width="400" alt="Database"> |
| M-Linker party menu | Database |
| <img src="https://github.com/user-attachments/assets/5377fd1d-2661-4171-aa6f-8881308319b0" width="400" alt="Premium shop"> | <img src="https://github.com/user-attachments/assets/3c1db61a-32d2-4522-8379-4b9f792f8ac7" width="400" alt="Battle arena"> |
| Premium shop | Battle arena |

The port running on desktop with the original game's assets (© MOGA Interactive). The images are not part of this repository.

## Save editor

[micromon-save-editor](https://github.com/Cheeenxiii/micromon-save-editor) edits the port's saves on Windows and Linux, with a layout after PKHeX. On Android the save is `Android/data/org.micromonport.game/files/DATA`, reachable over USB file transfer; close the game before putting an edited save back.

## Documentation

- [docs/building.md](docs/building.md): build the port and make an APK from your IPA.
- [docs/game-files.md](docs/game-files.md): supported IPAs, what they contain and how the assets are converted.
- [docs/design-principles.md](docs/design-principles.md): what the port does and doesn't do, and why.
- [docs/porting.md](docs/porting.md): how classes are recovered from the binary and translated.
- [docs/known-issues.md](docs/known-issues.md): open problems.

## License

Licensed under the [GPL-3.0](LICENSE). Micromon and its assets belong to their owners and are not covered by this license.
