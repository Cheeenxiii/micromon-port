# Porting guide: translating Micromon classes to C++

This guide is for anyone translating original classes. Read it fully before starting.

## 1. Where things are

| What | Where |
|---|---|
| Repo (C++ port) | `micromon-port/` |
| Generated class skeletons | `Source/game/<Class>.h/.cpp` (online stubs in `Source/stubs/`) |
| Lifted original code (pseudo-ObjC, one file per class) | `../work/re/lifted/<Class>.m` |
| One method, cleaned up | `python3 tools/re/method.py ../work/re/lifted "-[Class selector:]"` |
| Class metadata (ivars, methods, types) | `../work/re/classes.json` |
| Converted game assets (for checking file names, plist keys) | `../work/assets_out/` |
| Helpers for ObjC idioms | `Source/core/Compat.h`, `Source/core/Audio.h` |
| Compile check for your files | `python3 tools/check_compile.py Source/game/<Class>.cpp` |
| Progress report | `python3 tools/progress.py ../work/re/classes.json --class <Class>` |

Read numeric constants from the binary when the lifted code shows a data address (`&DAT_0008db6c`):

```bash
python3 -c "import sys,struct;sys.path.insert(0,'tools/re');from objc_dump import MachO32;m=MachO32(open('../work/bin/Mobimon','rb').read());v=m.u32(0x8db6c);print(struct.unpack('<f',struct.pack('<I',v))[0])"
```

## 2. Rules

1. **Faithful translation.** Same logic, same constants, same order of operations, same strings and file names. Don't simplify, "improve", rebalance or invent behaviour. If the original has a quirk or bug, keep it, with a comment.
2. **No original art, fonts or sounds.** Use only the game's own assets, by the names the original code uses (the converter stripped `-hd`, so `@"Foo.png"` loads `Foo.png`).
3. **Only edit your assigned classes' `.h` and `.cpp`.** Never edit another class, the core helpers or the generators. If you need something from another class that doesn't exist or is wrong, call what exists and list the problem in your report.
4. **Public signatures are a contract.** Other classes call them. You may change your own class's public method signatures only when the generated type is clearly wrong (the generator guessed object types from selector words). List every change in your report under "Signature changes". Private members (`_ivars`) are yours: retype, rename or add as needed.
5. **Keep the `// PORT: -[Class sel]` line** above each method. Delete `TODO_PORT();` only when the method is completely translated. If something is left out (e.g. it depends on an unported system), keep `TODO_PORT();` and add a comment saying exactly what's missing.
6. **Online features are not implemented** (Game Center, online arena, MLinker, leaderboards, IAP servers). Calls into `Source/stubs/` classes are fine (they do nothing). Real-money shop purchases succeed for free; in-game currency works as in the original.
7. **Drop** analytics (Flurry, AppsFlyer, TestFlight), ads (`CP*`), crash handlers, `TFLog`/`NSLog` (or turn useful ones into `AXLOGD`).
8. **Compile your files** with `tools/check_compile.py` until they pass. Don't run the full build.

## 3. Reading the lifted code (Ghidra artifacts)

- `self`, `_cmd`: the method's receiver and selector. `param_3`, `param_4`... are the arguments in order.
- `[recv sel:arg]` is a message send. `/*?*/` means the argument was set outside the visible code; recover it from context (often it's the method's own parameter, e.g. `param_3`).
- `self->ivar` is an ivar; `*(ID *)(self + iVar5)` is the same ivar through a variable set earlier as `iVar5 = Class::ivar`.
- Floats: values returned by `floatValue`, `position`, etc. are often typed `ID`/`int` by mistake. `FloatVectorMult(a, b, 2, 0x20)` / `FloatVectorAdd` are 2-lane float multiply/add (CGPoint math); `0x4200000042000000` is the float pair (32.0, 32.0). `CONCAT44(hi, lo)` packs two 32-bit values. `(int)uVar` on such a value usually reinterprets float bits rather than converting. Hex constants with a `/*12.5f*/` comment are floats.
- `@"text" /*one of: ...*/` marks an ambiguous string label: pick the candidate that fits the context.
- `uVar = 0` / `local_xx = 0` blocks after a nil check are just ObjC's "messaging nil returns zero".
- `countByEnumeratingWithState:objects:count:` loops are `for (x in collection)`.
- `_objc_msgSend(self, op)` with a variable selector is `performSelector:`. Find what `op` holds.
- Retain/release/autorelease: ignore, except that an object kept in an ivar must stay alive (see §5).
- `goto LAB_xxx`: restructure into normal control flow. Keep the logic identical.

## 4. Type mapping

| Objective-C | C++ |
|---|---|
| `NSString*` | `std::string` |
| `NSDictionary*` / `NSMutableDictionary*` (data) | `ax::ValueMap` |
| `NSArray*` / `NSMutableArray*` of data | `ax::ValueVector` |
| `NSArray*` of objects (sprites, events...) | `ax::Vector<T*>` (retains its elements) |
| `NSNumber*` | `ax::Value` (or `int`/`float`/`bool` when only used as such) |
| `BOOL` | `bool` |
| `CGPoint` / `CGSize` / `CGRect` | `ax::Vec2` / `ax::Size` / `ax::Rect` |
| `ccColor3B` / `ccColor4B` | `ax::Color3B` / `ax::Color4B` |
| `id` (any object) | the concrete type when known, else `ax::Object*` |
| `SEL` used as a callback | `std::function<...>` or a lambda |

## 5. Idioms

| Original | C++ |
|---|---|
| `[[[Foo alloc] initWithX:x] autorelease]` | `mm::create<Foo>([&](Foo* o) { return o->initWithX(x); })` (always write `mm::create`; inside Node subclasses a bare `create` finds `Node::create`) |
| `[Foo node]` / `[[[Foo alloc] init] autorelease]` | `mm::create<Foo>()` |
| ivar kept across frames, set from an autoreleased object | `AX_SAFE_RETAIN(obj)` when assigning and `AX_SAFE_RELEASE(old)` before replacing it (or in the destructor). Children added with `addChild` are already retained by their parent. |
| `[GameData sharedData]` | `GameData::sharedData()` |
| `[[SimpleAudioEngine sharedEngine] playEffect:@"X.wav"]` | `Audio::shared().playEffect("X.wav")` |
| `[NSString stringWithFormat:@"%@_%d", a, b]` | `nsformat("%@_%d", a, b)` |
| `[a isEqualToString:b]` | `a == b` |
| `[s lowercaseString]` | `lowercase(s)` |
| `[s componentsSeparatedByString:@","]` | `split(s, ",")` |
| `[s intValue]` / `[s floatValue]` on a string | `ax::Value(s).asInt()` / `.asFloat()` |
| `[dict objectForKey:@"K"]` (plist data) | `at(dict, "K")` (returns `Value::Null` when missing) |
| `[[dict objectForKey:@"K"] objectForKey:@"L"]` | `at(asMap(at(dict, "K")), "L")` |
| `[dict setObject:v forKey:@"K"]` | `dict["K"] = ax::Value(v)` |
| `[array objectAtIndex:i]` | `at(array, i)` |
| `[array count]` | `array.size()` |
| `[x isEqualToString:@"YES"]` on a switch value | `isYes(x)` |
| `arc4random_uniform(n)` / `arc4random() % n` | `randomUniform(n)` |
| `CCRANDOM_0_1()` | `random01()` |
| `[[CCDirector sharedDirector] winSize]` | `winSize()` |
| `ccp(x, y)` | `ax::Vec2(x, y)` |
| `CGRectContainsPoint(r, p)` / `CGRectIntersectsRect(a, b)` | `r.containsPoint(p)` / `a.intersectsRect(b)` |
| `ccpDistance(a, b)` | `a.distance(b)` |

### cocos2d-iphone 1.x to Axmol

| cocos2d 1.x | Axmol |
|---|---|
| `[CCSprite spriteWithFile:@"a.png"]` | `ax::Sprite::create("a.png")` |
| `[CCSprite spriteWithSpriteFrameName:@"f.png"]` | `ax::Sprite::createWithSpriteFrameName("f.png")` |
| `[[CCSpriteFrameCache sharedSpriteFrameCache] addSpriteFramesWithFile:@"s.plist"]` | `ax::SpriteFrameCache::getInstance()->addSpriteFramesWithFile("s.plist")` |
| `[CCLabelBMFont labelWithString:t fntFile:@"f.fnt"]` | `ax::Label::createWithBMFont("f.fnt", t)` (`setString`, `getString`) |
| `[CCLabelTTF labelWithString:t fontName:f fontSize:s]` | `ax::Label::createWithTTF(t, f + ".ttf", s)` (only the game's TTF) |
| `[CCMenuItemImage itemFromNormalImage:n selectedImage:s target:self selector:@selector(m:)]` | `ax::MenuItemImage::create(n, s, [this](ax::Object* sender) { m(sender); })` |
| `[CCMenu menuWithItems:a, b, nil]` | `ax::Menu::create(a, b, nullptr)` |
| `[CCMoveTo actionWithDuration:d position:p]` | `ax::MoveTo::create(d, p)` (likewise MoveBy, ScaleTo, RotateBy, FadeIn/Out/To, TintTo, DelayTime, JumpBy, Blink) |
| `[CCSequence actions:a, b, nil]` | `ax::Sequence::create(a, b, nullptr)` |
| `[CCSpawn actions:a, b, nil]` | `ax::Spawn::create(a, b, nullptr)` |
| `[CCCallFunc actionWithTarget:self selector:@selector(m)]` | `ax::CallFunc::create([this] { m(); })` |
| `[CCCallFuncN actionWithTarget:self selector:@selector(m:)]` | `ax::CallFuncN::create([this](ax::Node* n) { m(n); })` |
| `[CCEaseIn actionWithAction:a rate:r]` | `ax::EaseIn::create(a, r)` |
| `[CCRepeatForever actionWithAction:a]` | `ax::RepeatForever::create(a)` |
| `[CCAnimation animationWithFrames:frames delay:d]` + `[CCAnimate actionWithAnimation:anim]` | `ax::Animate::create(ax::Animation::createWithSpriteFrames(frames, d))` |
| `[self schedule:@selector(m:) interval:t]` | `schedule([this](float dt) { m(dt); }, t, "m")` |
| `[self schedule:@selector(m:)]` | `schedule([this](float dt) { m(dt); }, "m")` |
| `[self unschedule:@selector(m:)]` | `unschedule("m")` |
| `[self scheduleUpdate]` | `scheduleUpdate()` (then `update(float)` is called) |
| `[[CCDirector sharedDirector] replaceScene:s]` | `ax::Director::getInstance()->replaceScene(s)` |
| `[CCTransitionFade transitionWithDuration:d scene:s]` | `ax::TransitionFade::create(d, s)` |
| `[x removeFromParentAndCleanup:YES]` | `x->removeFromParentAndCleanup(true)` |
| `[x setZOrder:z]` / `[p reorderChild:x z:z]` | `x->setLocalZOrder(z)` / `p->reorderChild(x, z)` |
| `x.position = p`, `x.visible = NO`, `x.opacity = 125` | `x->setPosition(p)`, `x->setVisible(false)`, `x->setOpacity(125)` |
| `[CCParticleSystemQuad particleWithFile:@"p.plist"]` | `ax::ParticleSystemQuad::create("p.plist")` |
| `self.isTouchEnabled = YES` + `ccTouchesBegan:withEvent:` | an `ax::EventListenerTouchAllAtOnce` registered in `init`/`onEnter`, whose callbacks call your translated `ccTouchesBegan(...)` etc. |
| `[self convertTouchToNodeSpace:touch]` | `convertToNodeSpace(touch->getLocation())` |
| `UIAlertView`, `UIView` overlays | build the same thing from the game's sprites in a cocos layer (no system UI) |

Always write `ax::Event` and `ax::Touch` in full: the game has its own class named `Event`.

`[CCTexture2D setDefaultAlphaPixelFormat:n]` uses the cocos2d 1.x enum: 0 = Automatic, 1 = RGBA8888, 6 = RGBA4444, 7 = RGB5A1 (the original's low-quality default). In Axmol: `ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA8 / RGBA4 / RGB5A1)`.

Ambiguous strings: when a `/*one of: ...*/` comment lists candidates, check the game data to decide (e.g. map properties split on `","` even though the comment didn't list it). The candidate list is truncated, so the right value may not be in it.

## 6. Example

Original (lifted):

```objc
ID __Player_init_(ID self, SEL _cmd) {
  self = [super init];
  if (self != 0) {
    self->stamina = 0x42c80000 /*100f*/;
    self->rightFeet = 0;
    IVar2 = [CCNode node];
    self->base = IVar2;
    [IVar2 setPosition:CGPointZero];
    [self addChild:self->base z:0];
    [self loadSprite];
    ...
```

Port:

```cpp
// PORT: -[Player init]  @ 0x000d4654
bool Player::init()
{
    if (!Node::init())
        return false;
    _stamina   = 100.0f;
    _rightFeet = false;
    _base      = Node::create();
    _base->setPosition(Vec2::ZERO);
    addChild(_base, 0);
    loadSprite();
    ...
```

## 7. Report format

When done, reply with:

```
Classes: <names>
Methods: <translated>/<total> fully translated; partial: <list with what's missing>
Signature changes: <Class::method old -> new, why>  (or "none")
Needs from other classes: <Class::method expected behaviour/signature>  (or "none")
Notes: <anything surprising: quirks kept, assumptions, open questions>
```
