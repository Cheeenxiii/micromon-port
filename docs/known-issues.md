# Known issues

- **Battles don't start.** `PROBattleScene::scene()` is a stub, so the first encounter (B002, in the grass west of the lab) plays the transition and "Now loading", then waits forever. The menus (Backpack, MicroDex, Hatchery, Agora, PremiumShop, MicroWheel, SkillTree, FastTravel, RewardBoard, credits) are not ported either: their `scene()` returns nullptr and callers skip them.
- **Ambiguous one-character strings.** In the decompiled code, every one-character punctuation string shares one label, so separators such as `","` and `"."` can't be told apart (83 sites in 19 classes, mostly `componentsSeparatedByString:`). The ported sites are checked against the data they parse when they matter; the rest need auditing once each string reference is resolved to its real address.
- A lone shadow without a sprite sits near the lab's exit.
- Iceberg placement (`checkForIcebergs`, `GameAmbient.cpp`) doubles positions like the original; unverified.
- Grass helpers in `GameGrass.cpp` still use local wrappers where `Game.h` signatures are loosely typed.
- `Source/core/Screenshot.cpp` is untested.
