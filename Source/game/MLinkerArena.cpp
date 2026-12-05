#include "game/MLinkerArena.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
void setItemsEnabled(Menu* menu, bool enabled)
{
    if (!menu)
        return;
    for (auto* child : menu->getChildren())
        if (auto* item = dynamic_cast<MenuItem*>(child))
            item->setEnabled(enabled);
}
}  // namespace

// PORT: -[MLinkerArena init]  @ 0x0018f940
bool MLinkerArena::init()
{
    if (!ax::Layer::init())
        return false;
    // (TFLog "Entering MLinkerArena." dropped)
    // [self setIsTouchEnabled:YES]: a tap closes the block dialog.
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);
    _usingIPad = GameData::sharedData()->ipad();
    loadBackground();
    loadButtons();
    return true;
}

// PORT: -[MLinkerArena onEnter]  @ 0x0018fa00
void MLinkerArena::onEnter()
{
    ax::Layer::onEnter();
    if (auto* linker = dynamic_cast<MLinker*>(getParent()))
        linker->setComment("Micromon online arena.");
}

// PORT: -[MLinkerArena loadBackground]  @ 0x0018fa5c
void MLinkerArena::loadBackground()
{
    const float k = _usingIPad ? 2.0f : 1.0f;
    _background   = ax::Sprite::create("General_MLinkerDialog.png");
    _background->setAnchorPoint(Vec2(1.0f, 0.5f));
    _background->setPosition(Vec2(winSize().width, winSize().height * 0.5f - 3.0f * k));
    addChild(_background, 0);

    auto* backdrop = ax::Sprite::create("MLinkerArenaBackground.png");
    backdrop->setPosition(
        Vec2(_background->getContentSize().width * 0.5f, _background->getContentSize().height * 0.5f));
    backdrop->setOpacity(255);
    _background->addChild(backdrop, 0);

    auto* title = ax::Sprite::create("MLinkerArenaTitle.png");
    title->setAnchorPoint(Vec2(0.0f, 1.0f));
    title->setPosition(Vec2(26.0f * k, _background->getContentSize().height - 8.0f * k));
    _background->addChild(title, 1);
}

// PORT: -[MLinkerArena loadButtons]  @ 0x0018fd14
void MLinkerArena::loadButtons()
{
    const float k = _usingIPad ? 2.0f : 1.0f;
    auto* enter   = MenuItemImage::create("MLinkerArenaEnter1.png", "MLinkerArenaEnter2.png",
                                          [this](ax::Object*) { arenaButtonPressed(); });
    enter->setPosition(Vec2(138.0f * k, 120.0f * k));
    _menu = Menu::create(enter, nullptr);
    _menu->setPosition(Vec2::ZERO);
    _background->addChild(_menu, 2);
}

// PORT: -[MLinkerArena meStuck]  @ 0x0018fe2c
void MLinkerArena::meStuck()
{
    // Debug leftover that nothing calls: it logged the stuck info, sent it to TestFlight and showed it in an
    // "INFO" alert. The log, the TestFlight report and the alert are dropped.
}

// PORT: -[MLinkerArena arenaButtonPressed]  @ 0x0018ffd8
void MLinkerArena::arenaButtonPressed()
{
    Audio::shared().playEffect("UI Select Option.wav");
    enterArena();
}

// PORT: -[MLinkerArena showSave]  @ 0x0019002c
void MLinkerArena::showSave()
{
    const float k = _usingIPad ? 2.0f : 1.0f;
    _saveLabel =
        Label::createWithBMFont("KarnivoreRegular9White.fnt",
                                "To enter the arena, the game must be saved.\nAll data will be overwritten. Save now?");
    _saveLabel->setPosition(Vec2(138.0f * k, 150.0f * k));
    _background->addChild(_saveLabel, 2);

    auto* yes = MenuItemImage::create("HatcheryHatchDialogYes1.png", "HatcheryHatchDialogYes2.png",
                                      [this](ax::Object*) { saveYes(); });
    auto* no  = MenuItemImage::create("HatcheryHatchDialogNo1.png", "HatcheryHatchDialogNo2.png",
                                      [this](ax::Object*) { saveNo(); });
    yes->setPosition(Vec2(200.0f * k, 105.0f * k));
    no->setPosition(Vec2(76.0f * k, 105.0f * k));
    _saveMenu = Menu::create(yes, no, nullptr);
    _saveMenu->setPosition(Vec2::ZERO);
    _background->addChild(_saveMenu, 2);

    _partyLabel = Label::createWithBMFont("KarnivoreRegular9White.fnt",
                                          "Your current party will be used in the arena.\nIt will be fully recovered.");
    _partyLabel->setPosition(Vec2(138.0f * k, 30.0f * k));
    _partyLabel->setOpacity(120);
    _background->addChild(_partyLabel, 2);
}

// PORT: -[MLinkerArena saveYes]  @ 0x001902c4
void MLinkerArena::saveYes()
{
    Audio::shared().playEffect("UI Select Option.wav");
    GameData::sharedData()->saveGame();
    _saveMenu->setVisible(false);
    _saveLabel->setVisible(false);
    _partyLabel->setVisible(false);
    enterArena();
}

// PORT: -[MLinkerArena saveNo]  @ 0x00190390
void MLinkerArena::saveNo()
{
    Audio::shared().playEffect("UI Back.wav");
    _saveLabel->removeFromParentAndCleanup(true);
    _partyLabel->removeFromParentAndCleanup(true);
    _saveMenu->removeFromParentAndCleanup(true);
    _saveLabel  = nullptr;
    _partyLabel = nullptr;
    _saveMenu   = nullptr;
    _menu->setVisible(true);
}

// PORT: -[MLinkerArena enterArena]  @ 0x0019045c
void MLinkerArena::enterArena()
{
    GameData::sharedData()->setToOnlineArena(true);
    if (Scene* arena = OnlineArena::scene())
        Director::getInstance()->pushScene(TransitionSlideInB::create(0.25f, arena));
}

// PORT: -[MLinkerArena rankedMatch]  @ 0x00190504
void MLinkerArena::rankedMatch()
{
    return;
}

// PORT: -[MLinkerArena casualMatch]  @ 0x00190508
void MLinkerArena::casualMatch()
{
    return;
}

// PORT: -[MLinkerArena leaderboards]  @ 0x0019050c
void MLinkerArena::leaderboards()
{
    return;
}

// PORT: -[MLinkerArena showBlock]  @ 0x00190510
void MLinkerArena::showBlock()
{
    return;
}

// PORT: -[MLinkerArena closeBlock]  @ 0x00190514
void MLinkerArena::closeBlock()
{
    if (!_block)
        return;
    _block->removeFromParentAndCleanup(true);
    _block = nullptr;
    setItemsEnabled(_menu, true);
    if (auto* linker = dynamic_cast<MLinker*>(getParent()))
    {
        setItemsEnabled(linker->getMenu(), true);
        if (auto* back = linker->getBackButton())
            back->setEnabled(true);
    }
}

// PORT: -[MLinkerArena ccTouchesEnded:withEvent:]  @ 0x001906fc
void MLinkerArena::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    if (!_block)
        return;
    closeBlock();
}

}  // namespace mm
