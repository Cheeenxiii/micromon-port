#include "game/PROBattleLoot.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattleLoot init]  @ 0x00124d74
bool PROBattleLoot::init()
{
    if (!ax::Node::init())
        return false;
    Audio::shared().playBackgroundMusic("NewVictoryBGM.mp3", true);
    _timesUsedGreed = 0;
    _extraLoot      = 0;
    return true;
}

// PORT: -[PROBattleLoot onEnter]  @ 0x00124dfc
void PROBattleLoot::onEnter()
{
    ax::Node::onEnter();
    loadBackground();
    loadBox();
}

// PORT: -[PROBattleLoot reportTimesUsedGreed:]  @ 0x00124e50
void PROBattleLoot::reportTimesUsedGreed(int greed0)
{
    _timesUsedGreed = greed0;
    _extraLoot      = std::min(greed0 * 3, 10);
}

// PORT: -[PROBattleLoot loadBackground]  @ 0x00124e78
void PROBattleLoot::loadBackground()
{
    const Size ws = winSize();
    auto* black   = fullScreenSprite("BlackScreen.png");
    black->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    addChild(black, 0);
    black->setOpacity(0);
    black->runAction(FadeTo::create(0.3f, 150));
}

// PORT: -[PROBattleLoot loadBox]  @ 0x00124f2c
void PROBattleLoot::loadBox()
{
    _box = Sprite::create("PROBattleLootBox.png");
    _box->setPosition(Vec2(720.0f, 160.0f));
    addChild(_box, 1);
    _box->runAction(MoveBy::create(0.2f, Vec2(-480.0f, 0.0f)));
}

// PORT: -[PROBattleLoot loadItems:]  @ 0x00124fe8
void PROBattleLoot::loadItems(const ax::ValueVector& items0)
{
    // Slots are laid out four to a row, each offset by the previous slot's size plus 5 points.
    int column = 0;
    int row    = 0;
    for (const auto& entry : items0)
    {
        Sprite* slot = lootSlotForItem(entry.asValueVector());
        if (slot)
        {
            const Size size = slot->getContentSize();
            slot->setPosition(Vec2(85.0f + static_cast<float>(column) * (size.width + 5.0f),
                                   170.0f - static_cast<float>(row) * (size.height + 5.0f)));
            _box->addChild(slot, 0);
        }
        if (column > 2)
        {
            row += 1;
            column = 0;
        }
        else
        {
            column += 1;
        }
    }
    giveItemsToPlayer(items0);
}

// PORT: -[PROBattleLoot lootSlotForItem:]  @ 0x00125204
ax::Sprite* PROBattleLoot::lootSlotForItem(const ax::ValueVector& item0)
{
    const std::string name = objc::str(at(item0, 0));
    const int amount       = objc::intValue(at(item0, 1));
    const std::string icon = objc::str(at(asMap(at(GameData::sharedData()->itemsData(), name)), "Icon"));

    auto* slot = Sprite::create("PROBattleLootSlot.png");
    slot->setPosition(Vec2::ZERO);
    auto* iconSprite = Sprite::create(icon);
    const Size size  = slot->getContentSize();
    iconSprite->setPosition(Vec2(size.width * 0.5f, size.height * 0.5f));
    slot->addChild(iconSprite, 0);

    auto* nameLabel = Label::createWithSystemFont(name, "Arial", 12.0f);
    nameLabel->setAnchorPoint(Vec2(0.0f, 0.5f));
    nameLabel->setPosition(Vec2(5.0f, size.height - 8.0f));
    slot->addChild(nameLabel, 0);

    auto* amountLabel = Label::createWithSystemFont(nsformat("x%d", amount), "Arial", 16.0f);
    amountLabel->setAnchorPoint(Vec2(0.0f, 0.5f));
    amountLabel->setPosition(Vec2(45.0f, 9.0f));
    slot->addChild(amountLabel, 0);
    return slot;
}

// PORT: -[PROBattleLoot giveItemsToPlayer:]  @ 0x0012549c
void PROBattleLoot::giveItemsToPlayer(const ax::ValueVector& player0)
{
    auto& itemsData = GameData::sharedData()->itemsData();
    for (const auto& entry : player0)
    {
        const auto& item       = entry.asValueVector();
        const std::string name = objc::str(at(item, 0));
        const int amount       = objc::intValue(at(item, 1));
        auto it                = itemsData.find(name);
        // An unknown item name changes nothing (messaging nil in the original).
        if (it != itemsData.end() && it->second.getType() == ax::Value::Type::MAP)
        {
            ax::ValueMap& data = it->second.asValueMap();
            data["Amount"]     = ax::Value(objc::intValue(at(data, "Amount")) + amount);
        }
    }
}

}  // namespace mm
