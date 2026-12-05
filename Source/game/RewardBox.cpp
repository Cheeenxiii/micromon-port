#include "game/RewardBox.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// Battle points needed to claim each reward, by reward id.
constexpr int kLimits[] = {30,    150,   300,   450,   750,   1500,  2250,  3000,  3750,  4500,  5250,
                           6000,  7500,  9000,  10500, 12000, 13500, 15000, 18000, 21000, 24000, 27000,
                           30000, 33000, 36000, 39000, 42000, 45000, 48000, 51000, 54000, 57000, 60000};
}  // namespace

// PORT: -[RewardBox initWithRewardID:]  @ 0x000396f8
bool RewardBox::initWithRewardID(int id0)
{
    if (!ax::Node::init())
        return false;
    _rewardID  = id0;
    _usingIPad = GameData::sharedData()->ipad();
    load();
    return true;
}

// PORT: -[RewardBox load]  @ 0x00039788
void RewardBox::load()
{
    _slot = Sprite::create("RewardBox.png");
    _slot->setPosition(Vec2::ZERO);
    addChild(_slot, 0);

    const ValueMap& reward = asMap(at(asList(at(GameData::sharedData()->supportData(), "Rewards")), _rewardID));

    auto* title = Label::createWithBMFont("KarnivoreBlack15.fnt", at(reward, "Title").asString());
    title->setAnchorPoint(Vec2(0.0f, 0.5f));
    const Size slotSize = _slot->getContentSize();
    title->setPosition(Vec2(_usingIPad ? 14.0f : 7.0f, slotSize.height - (_usingIPad ? 22.0f : 11.0f)));
    _slot->addChild(title, 0);

    // Diamonds, gold, golden eggs and silver eggs, laid out in two columns and two rows.
    const int amounts[4] = {at(reward, "Diamonds").asInt(), at(reward, "Gold").asInt(),
                            at(reward, "GoldenEggs").asInt(), at(reward, "SilverEggs").asInt()};
    const int scale      = _usingIPad ? 2 : 1;
    int column           = 0;
    int row              = 0;
    for (int i = 0; i < 4; ++i)
    {
        auto* label = Label::createWithBMFont("KarnivoreNumbers.fnt", nsformat("%d", amounts[i]));
        label->setAnchorPoint(Vec2(0.5f, 0.5f));
        const int x = column * scale * 55 + (_usingIPad ? 82 : 41);
        const int y = (_usingIPad ? 96 : 48) + row * scale * -29;
        label->setPosition(Vec2(static_cast<float>(x), static_cast<float>(y)));
        _slot->addChild(label, 0);
        if (column > 0)
        {
            ++row;
            column = 0;
        }
        else
        {
            ++column;
        }
    }

    bool claimed = false;
    {
        auto it = GameData::sharedData()->playerData().find("ClaimedRewards");
        if (it != GameData::sharedData()->playerData().end())
            claimed = objc::containsObject(it->second, Value(_rewardID));
    }
    if (!canClaim())
        _buttonType = 2;
    else if (!claimed)
        _buttonType = 0;
    else
        _buttonType = 1;

    const char* prefix = "";
    if (_buttonType == 2)
        prefix = "RewardBoxError";
    else if (_buttonType == 1)
        prefix = "RewardBoxClaimed";
    else if (_buttonType == 0)
        prefix = "RewardBoxClaim";
    _button = ax::MenuItemImage::create(nsformat("%@1.png", prefix), nsformat("%@2.png", prefix),
                                        [this](ax::Object*) { buttonPressed(); });
    _button->setAnchorPoint(Vec2(1.0f, 0.0f));
    _button->setPosition(Vec2(slotSize.width - (_usingIPad ? 12.0f : 6.0f), _usingIPad ? 34.0f : 17.0f));

    auto* menu = Menu::create(_button, nullptr);
    menu->setPosition(Vec2::ZERO);
    _slot->addChild(menu, 0);
}

// PORT: -[RewardBox canClaim]  @ 0x00039df4
bool RewardBox::canClaim()
{
    // The score comes from the online profile, so offline it stays 0 and nothing can be claimed.
    int score                 = 0;
    const std::string profile = GameData::sharedData()->latestPlayerProfileData();
    if (!profile.empty())
        score = MicroBoards::parseProfileForScore(profile);
    return kLimits[_rewardID] <= score;
}

// PORT: -[RewardBox buttonPressed]  @ 0x00039e9c
void RewardBox::buttonPressed()
{
    if (_buttonType == 2 || _buttonType == 1)
    {
        Audio::shared().playEffect("UI Error.wav");
        return;
    }
    if (_buttonType != 0)
        return;

    auto* gd               = GameData::sharedData();
    const ValueMap& reward = asMap(at(asList(at(gd->supportData(), "Rewards")), _rewardID));
    const int diamonds     = at(reward, "Diamonds").asInt();
    const int gold         = at(reward, "Gold").asInt();
    const int goldenEggs   = at(reward, "GoldenEggs").asInt();
    const int silverEggs   = at(reward, "SilverEggs").asInt();

    gd->setDiamonds(gd->diamonds() + diamonds);
    gd->setGold(gd->gold() + gold);
    gd->setGoldenEggs(gd->goldenEggs() + goldenEggs);
    gd->setSilverEggs(gd->silverEggs() + silverEggs);
    Guardian::sharedGuardian()->addGold(gold);
    Audio::shared().playEffect("Chiching SFX.wav");

    _button->setNormalImage(Sprite::create("RewardBoxClaimed1.png"));
    _button->setSelectedImage(Sprite::create("RewardBoxClaimed2.png"));
    _buttonType = 1;

    auto it = gd->playerData().find("ClaimedRewards");
    if (it != gd->playerData().end() && it->second.getType() == Value::Type::VECTOR)
        it->second.asValueVector().push_back(Value(_rewardID));
}

// PORT: -[RewardBox enable]  @ 0x0003a22c
void RewardBox::enable()
{
    _button->setEnabled(true);
}

// PORT: -[RewardBox disable]  @ 0x0003a24c
void RewardBox::disable()
{
    _button->setEnabled(false);
}

}  // namespace mm
