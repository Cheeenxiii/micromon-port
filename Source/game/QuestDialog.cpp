#include "game/QuestDialog.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[QuestDialog initWithQuest:]  @ 0x0013a548
bool QuestDialog::initWithQuest(const ax::ValueMap& quest0)
{
    if (!ax::Layer::init())
        return false;
    _questData = quest0;
    _usingIPad = GameData::sharedData()->ipad();
    loadDialog();
    loadTitle();
    loadDescription();
    loadStars();
    loadRewards();
    loadStatus();
    loadQuestGiverName();
    loadQuestGiverSprite();
    return true;
}

// PORT: -[QuestDialog loadDialog]  @ 0x0013a668
void QuestDialog::loadDialog()
{
    const float k = _usingIPad ? 2.0f : 1.0f;
    _dialog       = Sprite::create("QuestDialogBG.png");
    _dialog->setPosition(Vec2(winSize().width - k * 150.0f, k * 138.0f));
    addChild(_dialog, 1);
}

// PORT: -[QuestDialog loadTitle]  @ 0x0013a754
void QuestDialog::loadTitle()
{
    const float k = _usingIPad ? 2.0f : 1.0f;
    auto* title   = Label::createWithBMFont("KarnivoreBlack22.fnt", objc::str(at(_questData, "ShortDescription")));
    title->setScale(0.65f);
    title->setAnchorPoint(Vec2::ZERO);
    title->setPosition(Vec2(k * 12.0f, k * 248.0f));
    _dialog->addChild(title, 0);
}

// PORT: -[QuestDialog loadDescription]  @ 0x0013a850
// The description is a string or a list of strings (joined with spaces). It is broken into lines of at most 36
// characters, and each line starts with a space.
void QuestDialog::loadDescription()
{
    std::string text;
    const Value& description = at(_questData, "Description");
    if (description.getType() == Value::Type::VECTOR)
    {
        const ValueVector& parts = asList(description);
        if (!parts.empty())
            text = objc::str(at(parts, 0));
        for (size_t i = 1; i < parts.size(); ++i)
            text = nsformat("%@ %@", text, objc::str(at(parts, i)));
    }
    else if (description.getType() == Value::Type::STRING)
    {
        text = description.asString();
    }

    std::vector<std::string> lines(1);
    for (const auto& word : split(text, " "))
    {
        if (lines.back().size() + word.size() > 0x24)
            lines.emplace_back();
        lines.back() += " " + word;
    }

    const float k = _usingIPad ? 2.0f : 1.0f;
    int y         = 0xaa;
    for (const auto& line : lines)
    {
        auto* label = Label::createWithBMFont("KarnivoreBlack22.fnt", line);
        label->setAnchorPoint(Vec2::ZERO);
        label->setPosition(Vec2(k * 12.0f, k * static_cast<float>(y)));
        _dialog->addChild(label, 0);
        label->setScale(0.5f);
        y -= 10;
    }
}

// PORT: -[QuestDialog loadStars]  @ 0x0013ac90
void QuestDialog::loadStars()
{
    const float k    = _usingIPad ? 2.0f : 1.0f;
    const float base = _usingIPad ? 230.0f : 115.0f;
    int stars        = objc::intValue(at(_questData, "Stars"));
    for (int i = 0; i < stars; ++i)
    {
        auto* star = Sprite::create("QuestViewSlotStar.png");
        float x    = base + static_cast<float>(i) * (star->getContentSize().width + k * 5.0f);
        star->setPosition(Vec2(x, k * 218.0f));
        _dialog->addChild(star, 0);
    }
}

// PORT: -[QuestDialog loadRewards]  @ 0x0013ae28
void QuestDialog::loadRewards()
{
    const float k              = _usingIPad ? 2.0f : 1.0f;
    const ValueVector& rewards = asList(at(_questData, "Rewards"));
    if (rewards.empty())
    {
        auto* none = Sprite::create("QuestDialogNoReward.png");
        none->setPosition(Vec2(k * 24.0f, k * 75.0f));
        _dialog->addChild(none, 0);
        return;
    }

    const float base = _usingIPad ? 48.0f : 24.0f;
    for (size_t i = 0; i < rewards.size(); ++i)
    {
        const ValueMap& reward = asMap(at(rewards, i));
        auto* slot             = Sprite::create("QuestDialogRewardSlot.png");
        const Size slotSize    = slot->getContentSize();
        slot->setPosition(Vec2(base + static_cast<float>(i) * (slotSize.width + k * 5.0f), k * 75.0f));
        _dialog->addChild(slot, 0);

        std::string name   = objc::str(at(reward, "Name"));
        bool gold          = (name == "Gold");
        bool diamonds      = (name == "Diamonds");
        std::string amount = nsformat("%d", objc::intValue(at(reward, "Amount")));

        if (!gold && !diamonds)
        {
            // An item: its own icon, with the amount in the corner box.
            const ValueMap& item = asMap(at(GameData::sharedData()->itemsData(), name));
            auto* icon           = Sprite::create(objc::str(at(item, "Icon")));
            icon->setPosition(Vec2(slotSize.width * 0.5f, slotSize.height * 0.5f));
            slot->addChild(icon, 0);
            icon->setScale(0.5f);

            auto* box = Sprite::create("QuestDialogRewardSlotAmountBox.png");
            box->setAnchorPoint(Vec2(1.0f, 0.0f));
            float corner = _usingIPad ? 4.0f : 2.0f;
            box->setPosition(Vec2(slotSize.width - corner, corner));
            slot->addChild(box, 1);

            auto* label = Label::createWithBMFont("Karnivore24.fnt", amount);
            label->setAnchorPoint(Vec2(1.0f, 0.0f));
            label->setScale(0.7f);
            label->setPosition(Vec2(slotSize.width - k * 3.0f, k));
            slot->addChild(label, 2);
        }
        else
        {
            auto* box = Sprite::create("QuestDialogRewardSlotAmountBox.png");
            box->setAnchorPoint(Vec2(1.0f, 0.0f));
            float corner = _usingIPad ? 4.0f : 2.0f;
            box->setPosition(Vec2(slotSize.width - corner, corner));
            slot->addChild(box, 1);

            auto* icon = Sprite::create(gold ? "General_Gold.png" : "General_Diamond.png");
            icon->setPosition(Vec2(slotSize.width * 0.5f, slotSize.height * 0.5f));
            slot->addChild(icon, 0);
            icon->setScale(0.65f);

            auto* label = Label::createWithBMFont("Karnivore24.fnt", amount);
            label->setScale(0.62f);
            label->setPosition(Vec2(slotSize.width - k * 10.0f, k * 7.0f));
            slot->addChild(label, 2);
        }
    }
}

// PORT: -[QuestDialog loadStatus]  @ 0x0013b6c4
void QuestDialog::loadStatus()
{
    const float k = _usingIPad ? 2.0f : 1.0f;
    bool done     = objc::intValue(at(_questData, "Status")) == 1;
    auto* label   = Label::createWithBMFont("KarnivoreBlack22.fnt", done ? "Completed!" : "Ongoing!");
    label->setAnchorPoint(Vec2(0.0f, 0.5f));
    label->setPosition(Vec2(k * 12.0f, k * 218.0f));
    label->setScale(0.65f);
    _dialog->addChild(label, 0);
}

// PORT: -[QuestDialog loadQuestGiverName]  @ 0x0013b7e8
void QuestDialog::loadQuestGiverName()
{
    const float k = _usingIPad ? 2.0f : 1.0f;
    auto* label =
        Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("%@", objc::str(at(_questData, "GiverName"))));
    label->setAnchorPoint(Vec2::ZERO);
    label->setScale(0.55f);
    label->setPosition(Vec2(k * 15.0f, k * 22.0f));
    _dialog->addChild(label, 0);
}

// PORT: -[QuestDialog loadQuestGiverSprite]  @ 0x0013b90c
void QuestDialog::loadQuestGiverSprite()
{
    const float k = _usingIPad ? 2.0f : 1.0f;
    auto* giver   = mm::create<SpriteCharacter>([&](SpriteCharacter* o) {
        return o->initWithFileAndHorizontalMirrorAndDirectionWithAnimationSuffix(
            objc::str(at(_questData, "GiverFile")), false, objc::str(at(_questData, "GiverDirection")),
            objc::str(at(_questData, "GiverSuffix")));
    });
    giver->setPosition(Vec2(k * 150.0f, k * 40.0f));
    _dialog->addChild(giver, 100);

    // Some quest givers are drawn offset from the usual spot.
    const Value& move = at(_questData, "MoveSprite");
    if (move.getType() != Value::Type::NONE)
    {
        auto parts = split(move.asString(), ",");
        int dx     = parts.size() > 0 ? ax::Value(parts[0]).asInt() : 0;
        int dy     = parts.size() > 1 ? ax::Value(parts[1]).asInt() : 0;
        giver->setPosition(
            Vec2(static_cast<float>(dx) + giver->getPositionX(), static_cast<float>(dy) + giver->getPositionY()));
    }
}

}  // namespace mm
