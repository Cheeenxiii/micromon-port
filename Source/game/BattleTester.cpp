#include "game/BattleTester.h"

#include "game/All.h"
#include "game/PROBattleScene.h"

using namespace ax;

namespace mm
{
// PORT: -[BattleTester init]  @ 0x001db670
bool BattleTester::init()
{
    if (!ax::Layer::init())
        return false;
    loadBackground();
    loadMenu();
    return true;
}

// PORT: -[BattleTester loadBackground]  @ 0x001db6c8
void BattleTester::loadBackground()
{
    _background = Sprite::create("BattleTesterBG.png");
    _background->setAnchorPoint(Vec2::ZERO);
    _background->setPosition(Vec2::ZERO);
    addChild(_background, 0);
}

// PORT: -[BattleTester loadMenu]  @ 0x001db764
void BattleTester::loadMenu()
{
    _menu = Menu::create();
    _menu->setPosition(Vec2(_background->getContentSize().width * 0.5f, _background->getContentSize().height * 0.5f));
    _background->addChild(_menu, 0);
    // Type 0 rotates through the choices, 1 raises a value and 2 lowers it.
    addButtonOfType(0, "Background", 0);
    addButtonOfType(1, "Back Level", 1);
    addButtonOfType(2, "Back Level", 2);
    addButtonOfType(1, "Front Level", 3);
    addButtonOfType(2, "Front Level", 4);
    addButtonOfType(0, "Active Skills", 5);
    addButtonOfType(0, "Passive Skills", 6);
    addButtonOfType(0, "100% Stamina", 7);
    addButtonOfType(0, "Back Monster", 8);
    addButtonOfType(0, "Front Monster", 9);
    _menu->alignItemsVerticallyWithPadding(6.0f);
}

// PORT: -[BattleTester addButtonOfType:withText:andTag:]  @ 0x001db964
void BattleTester::addButtonOfType(int type0, const std::string& text1, int tag2)
{
    const char* base = "";
    if (type0 == 2)
        base = "BattleTesterButtonDown";
    else if (type0 == 1)
        base = "BattleTesterButtonUp";
    else if (type0 == 0)
        base = "BattleTesterButtonRotate";
    auto* item  = MenuItemImage::create(nsformat("%@1.png", std::string(base)), nsformat("%@2.png", std::string(base)),
                                        [this](ax::Object* sender) { buttonPressed(sender); });
    auto* label = Label::createWithSystemFont(text1, "Arial", 15.0f);
    label->setAnchorPoint(Vec2::ZERO);
    label->setPosition(Vec2(35.0f, 3.0f));
    item->addChild(label, 0);
    item->setTag(tag2);
    _menu->addChild(item, 0);
}

// PORT: -[BattleTester buttonPressed:]  @ 0x001dbaf4
void BattleTester::buttonPressed(ax::Object* pressed0)
{
    static_cast<PROBattleScene*>(getParent())
        ->respondToBattleTesterButtonTag(static_cast<ax::Node*>(pressed0)->getTag());
}

}  // namespace mm
