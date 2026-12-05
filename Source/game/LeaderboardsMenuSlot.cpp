#include "game/LeaderboardsMenuSlot.h"

#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[LeaderboardsMenuSlot initWithLeaderboardPosition:andProfile:]  @ 0x0019ca7c
bool LeaderboardsMenuSlot::initWithLeaderboardPositionAndProfile(int position0, const ax::ValueMap& profile1)
{
    if (!ax::Layer::init())
        return false;
    _usingIPad           = GameData::sharedData()->ipad();
    _leaderboardPosition = position0;
    _profile             = profile1;
    // Own entry, top three, then everyone else.
    static const char* const files[] = {"LeaderboardsSelf.png", "LeaderboardsFirst.png", "LeaderboardsSecond.png",
                                        "LeaderboardsThird.png", "LeaderboardsOther.png"};
    const int fileIndex              = _leaderboardPosition >= 4 ? 4 : _leaderboardPosition;
    _sprite                          = Sprite::create(files[fileIndex]);
    _sprite->setAnchorPoint(Vec2(0.5f, 1.0f));
    _sprite->setPosition(Vec2::ZERO);
    addChild(_sprite, 0);
    loadFields();
    return true;
}

// PORT: -[LeaderboardsMenuSlot loadFields]  @ 0x0019cbc0
void LeaderboardsMenuSlot::loadFields()
{
    const bool ipad    = _usingIPad;
    const float scale  = ipad ? 2.0f : 1.0f;
    const Size size    = _sprite->getContentSize();
    const int position = _leaderboardPosition;

    auto* bar = Sprite::create("LeaderboardsSlotBar.png");
    _sprite->addChild(bar, 0);
    bar->setOpacity(35);

    // Every field sits on the same line. The first place is drawn two points lower.
    const float lineY = size.height * 0.5f - scale * 6.0f - scale * (position == 1 ? 2.0f : 0.0f);
    // A field the profile lacks reads "(null)" where the original formats it with %@.
    auto text = [this](const char* key) { return nsformat("%@", at(_profile, key)); };
    // PORT: the original uses CCLabelTTF "HiraKakuProN-W6" (system font); only the game's KKK.ttf is available.
    auto field = [&](const std::string& string, float fontSize, const Vec2& anchor, float x) {
        auto* label = Label::createWithTTF(string, "KKK.ttf", fontSize);
        label->setAnchorPoint(anchor);
        label->setPosition(Vec2(x, lineY));
        _sprite->addChild(label, 2);
        return label;
    };
    // The player's own row is a little narrower on the left.
    const bool own = position == 0;

    // Rank.
    auto* positionLabel =
        field(nsformat("%d", _leaderboardPosition), ipad ? 20.0f : 10.0f, Vec2(0.5f, 0.5f), scale * (own ? 35 : 32));
    if (_profile.find("Position") != _profile.end())
    {
        positionLabel->setString(at(_profile, "Position").asString());
        // Four digits fit; anything beyond is shrunk.
        if (at(_profile, "Position").asInt() > 9999)
            positionLabel->setScale(0.5f);
    }

    const float fontSize = ipad ? 18.0f : 9.0f;
    field(at(_profile, "Alias").asString(), fontSize, Vec2(0.0f, 0.5f), scale * (own ? 77 : 75));
    field(text("Score"), fontSize, Vec2(0.5f, 0.5f), scale * (own ? 192 : 189));
    field(text("Victories"), fontSize, Vec2(0.5f, 0.5f), ipad ? 488.0f : 244.0f);
    field(text("Defeats"), fontSize, Vec2(0.5f, 0.5f), ipad ? 566.0f : 283.0f);

    // League badge.
    int score = 0;
    if (!at(_profile, "Score").isNull())
        score = at(_profile, "Score").asInt();
    auto* league = Sprite::create(at(GameData::sharedData()->leagueForScore(score), "Graphic").asString());
    _sprite->addChild(league, 2);
    // The bar behind the row, and the badge's place, depend on the medal.
    const float barX = size.width * 0.5f;
    if (position != 0 && position < 4)
    {
        league->setPosition(Vec2(size.width - (ipad ? 74.0f : 37.0f), size.height * 0.5f - (ipad ? 14.0f : 7.0f)));
        float badgeScale;
        if (position == 3)
        {
            bar->setPosition(Vec2(barX, size.height * 0.5f - (ipad ? 10.0f : 5.0f)));
            badgeScale = 0.55f;
        }
        else if (position == 2)
        {
            bar->setPosition(Vec2(barX, size.height * 0.5f - (ipad ? 10.0f : 5.0f)));
            badgeScale = 0.75f;
        }
        else
        {
            bar->setPosition(Vec2(barX, size.height * 0.5f - (ipad ? 14.0f : 7.0f)));
            badgeScale = 0.85f;
        }
        league->setScale(badgeScale);
        return;
    }
    league->setScale(0.5f);
    league->setPosition(Vec2(size.width - (ipad ? 74.0f : 37.0f), size.height * 0.5f - (ipad ? 12.0f : 6.0f)));
    bar->setPosition(Vec2(barX, size.height * 0.5f - (ipad ? 10.0f : 5.0f)));
}

// PORT: -[LeaderboardsMenuSlot getSprite]  @ 0x0019db98
ax::Sprite* LeaderboardsMenuSlot::getSprite()
{
    return _sprite;
}

}  // namespace mm
