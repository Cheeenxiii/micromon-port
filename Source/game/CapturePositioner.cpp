#include "game/CapturePositioner.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[CapturePositioner init]  @ 0x001dc808
bool CapturePositioner::init()
{
    if (!Layer::init())
        return false;
    const Size ws = winSize();
    _mainLabel    = Label::createWithSystemFont("- (0,0)", "Arial", 20.0f);
    _mainLabel->setColor(Color3B(0, 0, 0));
    _mainLabel->setPosition(Vec2(ws.width * 0.5f, 285.0f));
    addChild(_mainLabel, 10);
    _monsterIndex = 0;
    _monsterNames = GameData::sharedData()->allMicromonNamesExcluding(ValueVector());

    auto* background = Sprite::create("WhiteBackground.png");
    background->setAnchorPoint(Vec2::ZERO);
    background->setPosition(Vec2::ZERO);
    addChild(background, 0);

    _dexSprite = Sprite::create("MicroWheelEggPlatform.png");
    _dexSprite->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f + -25.0f));
    addChild(_dexSprite, 1);

    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesBegan = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesBeganWithEvent(t, e); };
    touches->onTouchesMoved = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesMovedWithEvent(t, e); };
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    loadMonster();
    loadMenu();
    return true;
}

// PORT: -[CapturePositioner loadMenu]  @ 0x001dcb34
void CapturePositioner::loadMenu()
{
    auto* right = MenuItemImage::create("ItemDexViewerPageArrow1.png", "ItemDexViewerPageArrow2.png",
                                        [this](ax::Object*) { rightButtonPressed(); });
    auto* left  = MenuItemImage::create("ItemDexViewerPageArrow1.png", "ItemDexViewerPageArrow2.png",
                                        [this](ax::Object*) { leftButtonPressed(); });
    left->setRotation(180.0f);
    const Size ws = winSize();
    right->setPosition(Vec2(ws.width + -80.0f, ws.height * 0.5f));
    left->setPosition(Vec2(80.0f, ws.height * 0.5f));
    auto* menu = Menu::create(right, left, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 10);
}

// PORT: -[CapturePositioner rightButtonPressed]  @ 0x001dcd0c
void CapturePositioner::rightButtonPressed()
{
    _monsterIndex += 1;
    if (static_cast<size_t>(_monsterIndex) >= _monsterNames.size())
        _monsterIndex = 0;
    loadMonster();
}

// PORT: -[CapturePositioner leftButtonPressed]  @ 0x001dcd64
void CapturePositioner::leftButtonPressed()
{
    // Stepping back from index 1 wraps as well, so the first monster is only reached by going forward.
    _monsterIndex -= 1;
    if (_monsterIndex <= 0)
        _monsterIndex = static_cast<int>(_monsterNames.size()) - 1;
    loadMonster();
}

// PORT: -[CapturePositioner loadMonster]  @ 0x001dcdb8
void CapturePositioner::loadMonster()
{
    if (_monsterSprite)
    {
        _monsterSprite->removeFromParentAndCleanup(true);
        _monsterSprite = nullptr;
    }
    Director::getInstance()->getTextureCache()->removeAllTextures();
    SpriteFrameCache::getInstance()->removeSpriteFrames();

    // A throwaway level 1 monster supplies the sprite; the sprite outlives it.
    ax::ValueMap data = GameData::sharedData()->generateDataForMicromonWithLevelAndGrowthRate(
        objc::str(at(_monsterNames, static_cast<size_t>(_monsterIndex))), 1, 0);
    _monster = new PROBattleMonster();
    if (!_monster->initWithDataAndDirection(data, "Front"))
    {
        delete _monster;
        _monster = nullptr;
        return;
    }
    _monsterSprite = _monster->sprite();
    AX_SAFE_RETAIN(_monsterSprite);
    // Keeps the sprite sheets loaded when the monster is released.
    _monster->setUserData(reinterpret_cast<void*>(static_cast<intptr_t>(0x1c03)));
    _monsterSprite->removeFromParentAndCleanup(false);
    const std::string platformPosition = objc::str(at(_monster->getCoreData(), "PlatformPosition"));
    _monster->release();
    _monster = nullptr;
    _dexSprite->addChild(_monsterSprite);
    AX_SAFE_RELEASE(_monsterSprite);
    _monsterSprite->setPosition(Vec2::ZERO);
    if (!platformPosition.empty())
    {
        const ValueVector parts = objc::componentsSeparatedByString(platformPosition, ",");
        _monsterSprite->setPosition(Vec2(objc::floatValue(at(parts, 0)), objc::floatValue(at(parts, 1))));
    }
    updateMainLabel();
}

// PORT: -[CapturePositioner updateMainLabel]  @ 0x001dd060
void CapturePositioner::updateMainLabel()
{
    const Vec2 pos = _monsterSprite ? _monsterSprite->getPosition() : Vec2::ZERO;
    _mainLabel->setString(nsformat("%@ (%.0f,%.0f)", objc::str(at(_monsterNames, static_cast<size_t>(_monsterIndex))),
                                   static_cast<double>(pos.x), static_cast<double>(pos.y)));
}

// PORT: -[CapturePositioner ccTouchesBegan:withEvent:]  @ 0x001dd15c
void CapturePositioner::ccTouchesBeganWithEvent(const std::vector<ax::Touch*>& began0, ax::Event* event1)
{
    if (_touching || began0.empty())
        return;
    _pickPosition           = began0.front()->getLocation();
    _touching               = true;
    _spriteOriginalPosition = _monsterSprite ? _monsterSprite->getPosition() : Vec2::ZERO;
    updateMainLabel();
}

// PORT: -[CapturePositioner ccTouchesMoved:withEvent:]  @ 0x001dd278
void CapturePositioner::ccTouchesMovedWithEvent(const std::vector<ax::Touch*>& moved0, ax::Event* event1)
{
    if (!_touching || moved0.empty())
        return;
    const Vec2 location = moved0.front()->getLocation();
    if (_monsterSprite)
        _monsterSprite->setPosition(Vec2(location.x - _pickPosition.x + _spriteOriginalPosition.x,
                                         location.y - _pickPosition.y + _spriteOriginalPosition.y));
    updateMainLabel();
}

// PORT: -[CapturePositioner ccTouchesEnded:withEvent:]  @ 0x001dd3a4
void CapturePositioner::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    _touching = false;
    updateMainLabel();
}

// PORT: +[CapturePositioner scene]  @ 0x001dc7b8
ax::Scene* CapturePositioner::scene()
{
    auto* scene = Scene::create();
    scene->addChild(mm::create<CapturePositioner>());
    return scene;
}

}  // namespace mm
