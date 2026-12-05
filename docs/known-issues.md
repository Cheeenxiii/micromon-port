# Known issues

- Some scene changes lose the original's fade: `popSceneWithTransition` has no Axmol equivalent, so the post-battle screens, PremiumShop and MicroWheelSelection return with a plain `popScene`.
- A lone shadow without a sprite sits near the lab's exit. Not checked against the original.
- Iceberg placement (`checkForIcebergs`, `GameAmbient.cpp`) doubles positions like the decompiled code does; unverified in play.
- Only the iPhone layout is used. The iPad branches are translated but never run.
- Not tested in play yet: Hatchery swap and release, egg hatching, the golden wheel, Agora, the ending and credits.
