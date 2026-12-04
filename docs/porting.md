# Porting

How the game's classes are recovered from the binary and translated to C++.

## 1. Pipeline

```
Ghidra headless ──► classes.json + per-method lifted code   (tools/re/)
classes.json    ──► C++ headers and .cpp stubs, 1:1 with ObjC (tools/codegen/)
stubs           ──► translated class by class from the lifted code
```

- `tools/re/`: Ghidra headless scripts. They export each ObjC class (superclass, ivars with types, methods) to `classes.json` and decompile every method. `lift.py` then resolves `objc_msgSend` selectors, ivar offsets and string constants, so each method reads close to the original ObjC ("lifted" code). Run with `tools/re/run_re.sh`.
- `tools/codegen/headers.py`: generates the C++ skeleton from `classes.json`. Every game method becomes a stub marked `// PORT: -[Class selector]  @ address` with a `TODO_PORT()` call, which logs the method's name when a run reaches it.
- `tools/codegen/transpile.py`: translates simple methods mechanically. Its output is marked `// PORT-AUTO` until reviewed.
- `tools/progress.py`: counts translated and stubbed methods, per class and overall.

The reverse-engineering output goes to `work/` (ignored by git):

| What | Where |
|---|---|
| Class metadata (ivars, methods, types) | `work/re/classes.json` |
| Lifted code, one file per class | `work/re/lifted/<Class>.m` |
| Converted assets, to check file names and plist keys | `work/assets_out/` |
| The game binary | `work/bin/Mobimon` |

Useful commands:

```bash
python3 tools/re/method.py work/re/lifted "-[Class selector:]"   # one method, without declaration noise
python3 tools/check_compile.py Source/game/Foo.cpp               # syntax check (needs compile_commands.json)
python3 tools/progress.py work/re/classes.json --class Foo        # progress of one class
python3 tools/codegen/split_class.py Source/game/X.cpp X Group=word,word   # move stubs into themed files
```

Read numeric constants from the binary when the lifted code shows a data address (`&DAT_0008db6c`):

```bash
python3 -c "import sys,struct;sys.path.insert(0,'tools/re');from objc_dump import MachO32;m=MachO32(open('work/bin/Mobimon','rb').read());v=m.u32(0x8db6c);print(struct.unpack('<f',struct.pack('<I',v))[0])"
```

When the decompiled code looks wrong (a key written back to itself, a lost argument, a value that comes from nowhere), check the method's ARM code before deciding what it does. `disasm.py` resolves the strings, selectors and float literals each instruction loads (needs `llvm-objdump`):

```bash
python3 tools/re/disasm.py work/bin/Mobimon "-[PROBattleAI healParty]"
```

A strange behaviour that the ARM code confirms is the original's: keep it.

After translating a class, compare the strings each method loads in the original with the literals of the port. A key, file name or category that only one side has usually means a dropped branch, a list cut short by the decompiler, or an invented key:

```bash
python3 tools/re/cmpstrings.py work/bin/Mobimon Source/game/PROBattleAI.cpp
```

`cmpnums.py` does the same for numbers (factors, thresholds and their comparison, durations, tags); `--help` lists what it reads and what it ignores:

```bash
python3 tools/re/cmpnums.py work/bin/Mobimon Source/game/PROBattleAI.cpp
```

## 2. Rules

1. **Faithful translation.** Same logic, same constants, same order of operations, same strings and file names. Don't simplify, "improve", rebalance or invent behaviour. If the original has a quirk or bug, keep it, with a comment.
2. **No original art, fonts or sounds.** Use only the game's own assets, by the names the original code uses (the converter stripped `-hd`, so `@"Foo.png"` loads `Foo.png`).
3. **Public signatures are a contract.** Other classes call them. Change one only when the generated type is clearly wrong (the generator guesses object types from selector words), and update its callers. Private members (`_ivars`) can be retyped, renamed or added as needed.
4. **Keep the `// PORT: -[Class sel]` line** above each method. Delete `TODO_PORT();` only when the method is completely translated. If something is left out (e.g. it depends on an unported system), keep `TODO_PORT();` and add a comment saying exactly what's missing.
5. **Online features are not implemented** (Game Center, online arena and the MLinker Arena screen, leaderboards, IAP servers). Calls into `Source/stubs/` classes are fine (they do nothing). Real-money shop purchases succeed for free; in-game currency works as in the original.
6. **Drop** analytics (Flurry, AppsFlyer, TestFlight), ads (`CP*`), crash handlers, `TFLog`/`NSLog` (or turn useful ones into `AXLOGD`).

## 3. Reading the lifted code

The lifted code is Ghidra's decompiler output with the ObjC runtime resolved. Its usual artifacts:

- `self`, `_cmd`: the method's receiver and selector. `param_3`, `param_4`... are the arguments in order.
- `[recv sel:arg]` is a message send. `/*?*/` means the argument was set outside the visible code; recover it from context (often it's the method's own parameter, e.g. `param_3`).
- Variadic messages show their whole list: `[CCSequence actions:a, b, c, nil]`, `[NSString stringWithFormat:@"%d/%d", x, y]`. `SetVarArgs.java` marks the variadic methods (`actions:`, `menuWithItems:`, `_TFLog`...) as varargs, `SetVarArgCalls.java` gives each format call one argument per conversion and counts the lists the decompiler cut short from the ARM code, and `lift.py` ends each list at its nil. `/*? no nil*/` means the end of the list is still unknown, usually because the compiler merged the calls of several branches (a `switch` whose cases jump to one call): read each branch in the ARM code. `/*? N missing*/` means a format call has fewer arguments than conversions.
- `self->ivar` is an ivar; `*(ID *)(self + iVar5)` is the same ivar through a variable set earlier as `iVar5 = Class::ivar`.
- Floats: values returned by `floatValue`, `position`, etc. are often typed `ID`/`int` by mistake. `FloatVectorMult(a, b, 2, 0x20)` / `FloatVectorAdd` are 2-lane float multiply/add (CGPoint math); `0x4200000042000000` is the float pair (32.0, 32.0). `CONCAT44(hi, lo)` packs two 32-bit values. `(int)uVar` on such a value usually reinterprets float bits rather than converting. Hex constants with a `/*12.5f*/` comment are floats.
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
| `[CCSprite spriteWithSpriteFrameName:@"f.png"]` | `mm::spriteWithFrameName("f.png")` (an empty sprite when the frame is missing, as in cocos2d 1.x) |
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
| `menuItem.opacity = 0` (an item with children) | `mm::setItemImagesOpacity(item, 0)`: Axmol cascades a menu item's opacity to its children, cocos2d 1.x did not |
| `[CCParticleSystemQuad particleWithFile:@"p.plist"]` | `ax::ParticleSystemQuad::create("p.plist")` |
| `self.isTouchEnabled = YES` + `ccTouchesBegan:withEvent:` | an `ax::EventListenerTouchAllAtOnce` registered in `init`/`onEnter`, whose callbacks call your translated `ccTouchesBegan(...)` etc. |
| `[self convertTouchToNodeSpace:touch]` | `convertToNodeSpace(touch->getLocation())` |
| `[CCTextField textFieldWithFieldSize:s fontName:f andFontSize:z]` | `mm::TextField::create(s, f, z)` (`core/TextField.h`: `setMaxLength`, `setText`, `text`, `resign`) |
| `UIAlertView`, `UIView` overlays | build the same thing from the game's sprites in a cocos layer (no system UI) |

Always write `ax::Event` and `ax::Touch` in full: the game has its own class named `Event`.

`[CCTexture2D setDefaultAlphaPixelFormat:n]` uses the cocos2d 1.x enum: 0 = Automatic, 1 = RGBA8888, 6 = RGBA4444, 7 = RGB5A1 (the original's low-quality default). In Axmol: `ax::Texture2D::setDefaultAlphaPixelFormat(ax::backend::PixelFormat::RGBA8 / RGBA4 / RGB5A1)`.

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

## 7. Conventions and pitfalls

- **Layout:** design resolution 568x320 (4-inch iPhone), shown whole with black bars, content scale 2; iPhone layout only.
- **TMX in Axmol:** `getTileSize()` is in pixels, so use `OMap::tileSizeInPoints`. Object coordinates are already points with a bottom-left origin, so drop the original's `*0.5`.
- **Data encodings:** rects in ValueVectors and ValueMaps are `ValueMap{x, y, width, height}`; points are `{x, y}`. Collisions live in `Game::_collisions` (`Source/world/Collisions.h`).
- **Shared dictionaries (battle monsters):** in the original, one dictionary per monster is shared by reference: `PROBattleScene`'s player party is the save data's own `PlayerMobimon` array (a deep copy only in multiplayer), `-[PROBattleAI getParty]` returns the AI's own dictionaries, `PROBattleMonster` keeps the dictionary it was given, and `PROBattleBuffers` keys its table by the dictionary's address (`%p`). Battle damage, stamina and status therefore land directly in the save data. In the port the owning `ValueVector`/`ValueMap` stays where the original kept it (GameData's player data, the AI's local data), and everything else holds an `ax::ValueMap*` to the entry (`std::vector<ax::ValueMap*>` for a party). Axmol keeps a nested map on the heap and moves only its pointer, so these pointers survive the owning vector growing or shrinking, but not a copy of it: never copy a party vector during a battle. `PROBattleBuffers` keys by the same address.
- **Node lists:** use `ax::Vector<T*>` and `ax::Map`. A ValueVector can't hold nodes, so when a generated type is wrong, fix the type.
- **nil messages:** ObjC messages to nil were harmless, so add null guards where the original relied on that (e.g. `CurrencyView`).
- **Parent access:** several classes reach Game through `dynamic_cast<Game*>(getParent())`, so those nodes must stay direct children of Game.
- **Engine hooks:** overrides of `onEnter` and the like must chain to the base class.
- **Scheduler keys** must match between `schedule` and `unschedule` calls.
- **Rescheduling.** In cocos2d 1.x, scheduling a selector that is already scheduled only changes its interval. Axmol restarts the timer. Where the original can reschedule a running timer (for example from a touch handler), guard the call with `if (!isScheduled("m"))`.
- **Decompiler pitfalls:** Ghidra loses values held in reused registers. Variadic calls are rebuilt by the pipeline (see §3); a list marked `/*? no nil*/` or `/*? N missing*/` still needs the ARM code. Constants shown as `DAT_...` are read from the binary (see section 1).
- **Quirks:** a "quirk kept" comment deserves suspicion when the behaviour is visibly wrong; the camera clamp was one.
