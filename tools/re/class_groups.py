"""Which original classes the port translates, replaces, stubs or drops.

  game      - game code: translated to C++ (Source/...)
  engine    - cocos2d-iphone / CocosDenshion: replaced by the Axmol equivalent
  platform  - iOS app glue: replaced by Axmol/Android glue
  online    - online / Game Center / IAP / web: stubbed (see docs/design-principles.md)
  replace   - third-party UI/helper libs: replaced by our own small code or Axmol
  drop      - analytics, ads, crash reporting, debug/test tools: not ported
  review    - not decided yet; settle after reading the decompiled code
"""
from __future__ import annotations

import re

_RULES: list[tuple[str, str]] = [
    # engine
    (r"^CC", "engine"), (r"^CD", "engine"), (r"^(EAGLView|ES1Renderer|SimpleAudioEngine)$", "engine"),
    (r"^CLScoreServer", "drop"),  # cocoslive high scores (service is dead)
    # platform
    (r"^(AppDelegate|RootViewController)$", "platform"),
    # analytics / ads / crash / beta SDKs
    (r"^(Flurry|AppsFlyer|TestFlight|TF|__TF)", "drop"),
    (r"^CP(Ad|Download|Downloader|Files|Scene|Tracker|Viewer)$", "drop"),
    # debug and test tools left in the shipping build
    (r"^(BattleTester|Testing|MemoryChecker|MemoryTest|PRODebugWindow|DetectionExample|FirstFrameExtraction)$", "drop"),
    # online, Game Center, IAP, web
    (r"^(MLinker|Online|Leaderboard)", "online"),
    (r"^(MatchMaker|GCHelper|GameKitHelper|GKNexus|FriendList|FriendSlot|AuthenticationBox|MicroBoards)$", "online"),
    (r"^(IAPHelper|IAPBuyer|MicromonIAPHelper|WebRequest|KeychainKit)$", "online"),
    # third-party helpers replaced by Axmol features or small own code
    (r"^(CJSON|CDataScanner)", "replace"),                      # JSON: use the engine's JSON lib
    (r"^(FontLabel|FontManager|ZFont|ZAttributeRun|ZAttributedString|ZMutableAttributedString)$", "replace"),  # TTF text: Axmol Label
    (r"^Sneaky", "replace"),                                    # joystick: own input layer
    (r"^(AWScreenshot|AWTextureEffect|AWTextureFilter)$", "replace"),  # screenshot/blur: Axmol RenderTexture + shader
    # unclear purpose: check the decompiled code
    (r"^(Eagle|DataScreen|SafariTimer|NotificationManager|Reboot|ErrorScene|PremiumShop|PremiumView)", "review"),
]
_COMPILED = [(re.compile(p), g) for p, g in _RULES]


def group_of(class_name: str) -> str:
    base = class_name.split("+", 1)[0]  # categories are listed as "Class+Category"
    for rx, g in _COMPILED:
        if rx.search(base):
            return g
    return "game"


if __name__ == "__main__":
    import collections
    import json
    import sys

    data = json.load(open(sys.argv[1]))
    groups: dict[str, list[str]] = collections.defaultdict(list)
    methods = collections.Counter()
    for c in data["classes"]:
        g = group_of(c["name"])
        groups[g].append(c["name"])
        methods[g] += len(c["instance_methods"]) + len(c["class_methods"])
    for g in ("game", "review", "online", "replace", "platform", "engine", "drop"):
        names = sorted(groups.get(g, []))
        print(f"{g:9} {len(names):4} classes {methods[g]:5} methods")
        if g in ("review", "online", "replace", "platform") and names:
            print("          " + " ".join(names))
