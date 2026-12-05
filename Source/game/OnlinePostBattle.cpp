#include "game/OnlinePostBattle.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"
#include "game/GKNexus.h"
#include "game/MicroBoards.h"
#include "game/OnlineArena.h"

using namespace ax;

namespace mm
{
namespace
{
// A counter text: the game's score font has no zero, it draws "o" instead.
std::string scoreText(const std::string& text)
{
    return replaceAll(uppercase(text), "0", "o");
}

// Moves the shown value a fraction of the way to its target; the last step lands on it exactly.
void stepValue(float& shown, int target, double divisor, bool last)
{
    if (last)
        shown = static_cast<float>(target);
    else
        shown = static_cast<float>(static_cast<double>(target) / divisor + static_cast<double>(shown));
}
}  // namespace

// PORT: -[OnlinePostBattle initWithStatus:]  @ 0x000bccd8
bool OnlinePostBattle::initWithStatus(int status0)
{
    if (!ax::Layer::init())
        return false;
    auto* gd = GameData::sharedData();
    gd->restorePartyBackup();
    gd->setPartyBackup(ValueVector{});
    // [CCTextureCache startDisposalPoolNamed:@"onlinepostbattle"]: Axmol has no disposal pools.
    _status       = status0;
    _canLeave     = false;
    _leaving      = false;
    _usingIPad    = gd->ipad();
    _updatedTimes = 0;
    loadBackground();
    loadBars();
    loadSlots();
    loadParticularMessage();
    schedule([this](float) { allowLeave(); }, 1.0f, "allowLeave");
    return true;
}

// PORT: -[OnlinePostBattle onEnter]  @ 0x000bce70
void OnlinePostBattle::onEnter()
{
    ax::Layer::onEnter();
    playBGM();
    GameData::sharedData()->setGameState(1);
}

// PORT: -[OnlinePostBattle loadBackground]  @ 0x000bcee0
void OnlinePostBattle::loadBackground()
{
    auto* background = Sprite::create("OnlineArenaBG3.png");
    background->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    addChild(background, 0);
    if (_usingIPad)
        background->setScale(1.3f);

    auto* title = Sprite::create("OnlinePostBattleTitle.png");
    title->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 510.0f : 255.0f));
    addChild(title, 1);

    auto* tag = Sprite::create("OnlineArenaTag.png");
    tag->setAnchorPoint(Vec2(0.0f, 1.0f));
    tag->setPosition(Vec2(_usingIPad ? 10.0f : 5.0f, winSize().height - (_usingIPad ? 10.0f : 5.0f)));
    addChild(tag, 1001);
}

// PORT: -[OnlinePostBattle loadBars]  @ 0x000bd12c
void OnlinePostBattle::loadBars()
{
    _bars = mm::create<ShoppingBars>([](ShoppingBars* o) { return o->initForManual(); });
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 1000);
}

// PORT: -[OnlinePostBattle loadSlots]  @ 0x000bd1c0
void OnlinePostBattle::loadSlots()
{
    auto* nexus   = GKNexus::sharedNexus();
    auto* manager = OnlineBattleManager::sharedManager();
    _left         = static_cast<Sprite*>(slotForPlayerWithIDAndIndex(nexus->getLocalPlayer()->playerID(), 0));
    _right        = static_cast<Sprite*>(slotForPlayerWithIDAndIndex(manager->enemyPlayerID(), 1));

    const int scale = _usingIPad ? 2 : 1;
    _left->setPosition(Vec2(winSize().width * 0.5f - static_cast<float>(scale * 105), static_cast<float>(scale * 135)));
    _right->setPosition(
        Vec2(winSize().width * 0.5f + static_cast<float>(scale * 105), static_cast<float>(scale * 135)));
    addChild(_left, 100);
    addChild(_right, 100);

    _expectedSlot1[0] = manager->myBattlePoints();
    _expectedSlot2[0] = manager->enemyBattlePoints();

    auto* gd = GameData::sharedData();
    if (!gd->friendlyMatch())
    {
        manager->setMyBattles(manager->myBattles() + 1);
        nexus->reportScoreForLeaderboardID(manager->myBattles(), "micromon_online_battles_leaderboard");
        switch (_status)
        {
        case 0:
        case 2:
        {
            if (nexus->isLocalPlayerAuthenticated() && !gd->latestPlayerProfileData().empty())
            {
                const std::string& profile = gd->latestPlayerProfileData();
                std::string key            = MicroBoards::keyForKeyBaseAndPlayerIDAndTime(
                    MicroBoards::parseProfileForKeyBase(profile), nexus->getLocalPlayer()->playerID(),
                    MicroBoards::parseProfileForTime(profile));
                MicroBoards::reportPlayerVictoryAndKeyWithDelegate(nexus->getLocalPlayer()->playerID(), key, nullptr);
            }
            if (_status == 2 && !gd->latestEnemyProfileData().empty())
            {
                // The enemy left: the server counts it as a defeat for them.
                const std::string& profile = gd->latestEnemyProfileData();
                std::string enemyID        = MicroBoards::parseForPlayerID(profile);
                std::string key            = MicroBoards::keyForKeyBaseAndPlayerIDAndTime(
                    MicroBoards::parseProfileForKeyBase(profile), enemyID, MicroBoards::parseProfileForTime(profile));
                MicroBoards::reportPlayerDefeatAndKeyWithDelegate(enemyID, key, nullptr);
            }
            _expectedSlot1[1] = battlePointRewardForPlayerWithAndOtherWith(_expectedSlot1[0], _expectedSlot2[0]);
            _expectedSlot2[1] = -15;
            nexus->reportScoreForLeaderboardID(_expectedSlot1[1] + _expectedSlot1[0],
                                               "micromon_online_battle_points_leaderboard");
            manager->setMyVictories(manager->myVictories() + 1);
            nexus->reportScoreForLeaderboardID(manager->myVictories(), "micromon_online_victories_leaderboard");
            break;
        }
        case 1:
        case 3:
        {
            if (nexus->isLocalPlayerAuthenticated() && !gd->latestPlayerProfileData().empty())
            {
                const std::string& profile = gd->latestPlayerProfileData();
                std::string key            = MicroBoards::keyForKeyBaseAndPlayerIDAndTime(
                    MicroBoards::parseProfileForKeyBase(profile), nexus->getLocalPlayer()->playerID(),
                    MicroBoards::parseProfileForTime(profile));
                MicroBoards::reportPlayerDefeatAndKeyWithDelegate(nexus->getLocalPlayer()->playerID(), key, nullptr);
            }
            _expectedSlot1[1] = -15;
            _expectedSlot2[1] = battlePointRewardForPlayerWithAndOtherWith(_expectedSlot1[0], _expectedSlot2[0]);
            break;
        }
        default:
            break;
        }
    }
    // The totals never go below zero.
    _expectedSlot1[2] = std::max(_expectedSlot1[0] + _expectedSlot1[1], 0);
    _expectedSlot2[2] = std::max(_expectedSlot2[0] + _expectedSlot2[1], 0);
    schedule([this](float) { startUpdatingSlots(); }, 3.0f, "startUpdatingSlots");
}

// PORT: -[OnlinePostBattle loadParticularMessage]  @ 0x000bd994
void OnlinePostBattle::loadParticularMessage()
{
    // Only for the endings that are not a plain victory or defeat: enemy left, local left, time out.
    if (static_cast<unsigned>(_status - 2) >= 3)
        return;
    auto* background = Sprite::create("OnlinePostBattleMessageBG.png");
    background->setPosition(Vec2(winSize().width * 0.5f, winSize().height - (_usingIPad ? 120.0f : 60.0f)));
    addChild(background, 1000);
    const char* text;
    if (_status == 2)
        text = "The enemy disconnected!";
    else if (_status == 3)
        text = "You have disconnected!";
    else if (_status == 4)
        text = "Connection timed out!";
    else
        text = "";
    auto* label = Label::createWithBMFont("OnlinePostBattleNameFont.fnt", uppercase(text));
    label->setPosition(Vec2(background->getContentSize().width * 0.5f, background->getContentSize().height * 0.5f));
    background->addChild(label, 0);
    background->setScale(2.0f);
    background->runAction(ScaleTo::create(0.15f, 1.0f));
}

// PORT: -[OnlinePostBattle showWinner]  @ 0x000bdc00
void OnlinePostBattle::showWinner()
{
    auto* winner = Sprite::create("OnlineWinner.png");
    addChild(winner, 1000);
    if ((_status | 2) != 2)
    {
        winner->setPosition(_right->getPosition());
    }
    else
    {
        winner->setPosition(_left->getPosition());
        Audio::shared().playEffect("LevelUpSound.mp3");
        Audio::shared().playEffect("OnlineVictoryFanfare.mp3");
    }
    winner->setScale(3.0f);
    winner->setOpacity(0);
    winner->runAction(FadeIn::create(0.1f));
    winner->runAction(ScaleTo::create(0.1f, 1.0f));
    Audio::shared().playEffect("AchievementSound.wav");

    auto* sun = mm::create<Sunburst>();
    sun->setPosition(winner->getPosition());
    addChild(sun, 100);
    sun->setScale(0.1f);
    sun->runAction(ScaleTo::create(0.1f, 1.0f));
}

// PORT: -[OnlinePostBattle battlePointRewardForPlayerWith:andOtherWith:]  @ 0x000bdf20
int OnlinePostBattle::battlePointRewardForPlayerWithAndOtherWith(int with0, int with1)
{
    // A flat reward, whatever the two players' points.
    return 30;
}

// PORT: -[OnlinePostBattle startUpdatingSlots]  @ 0x000bdf24
void OnlinePostBattle::startUpdatingSlots()
{
    unschedule("startUpdatingSlots");
    schedule([this](float) { updateSlots(); }, 0.015f, "updateSlots");
}

// PORT: -[OnlinePostBattle updateSlots]  @ 0x000bdf78
void OnlinePostBattle::updateSlots()
{
    // One tick per 0.015 s. Ticks 0-49 count the battle points up, 71-99 the change, 121-159 the new total;
    // the screen then holds until tick 220.
    const int t = _updatedTimes;
    if (t < 50)
    {
        if (t % 6 == 0)
            Audio::shared().playEffect("UI Cursor.wav");
        const bool last = (t == 49);
        stepValue(_displayingSlot1[0], _expectedSlot1[0], 50.0, last);
        stepValue(_displayingSlot2[0], _expectedSlot2[0], 50.0, last);
        auto* label1 = static_cast<Label*>(_left->getChildByTag(10));
        auto* label2 = static_cast<Label*>(_right->getChildByTag(10));
        label1->setString(replaceAll(nsformat("%.0f", static_cast<double>(_displayingSlot1[0])), "0", "o"));
        label2->setString(replaceAll(nsformat("%.0f", static_cast<double>(_displayingSlot2[0])), "0", "o"));
    }
    else if (static_cast<unsigned>(t - 71) < 29)
    {
        if ((_expectedSlot1[1] > 0 || _expectedSlot2[1] > 0) && t % 6 == 0)
            Audio::shared().playEffect("UI Cursor.wav");
        const bool last = (t == 99);
        stepValue(_displayingSlot1[1], _expectedSlot1[1], 30.0, last);
        stepValue(_displayingSlot2[1], _expectedSlot2[1], 30.0, last);
        auto* label1   = static_cast<Label*>(_left->getChildByTag(20));
        auto* label2   = static_cast<Label*>(_right->getChildByTag(20));
        const float v1 = _displayingSlot1[1];
        const float v2 = _displayingSlot2[1];
        label1->setString(
            replaceAll(nsformat("%@%.0f", std::string(v1 >= 0.0f ? "+" : ""), static_cast<double>(v1)), "0", "o"));
        label2->setString(
            replaceAll(nsformat("%@%.0f", std::string(v2 >= 0.0f ? "+" : ""), static_cast<double>(v2)), "0", "o"));
        if (v1 < 0.0f)
            label1->setColor(Color3B(255, 0, 0));
        if (v2 < 0.0f)
            label2->setColor(Color3B(255, 0, 0));
    }
    else if (static_cast<unsigned>(t - 121) < 39)
    {
        if (t % 6 == 0)
            Audio::shared().playEffect("UI Cursor.wav");
        const bool last = (t == 159);
        stepValue(_displayingSlot1[2], _expectedSlot1[2], 40.0, last);
        stepValue(_displayingSlot2[2], _expectedSlot2[2], 40.0, last);
        auto* label1 = static_cast<Label*>(_left->getChildByTag(30));
        auto* label2 = static_cast<Label*>(_right->getChildByTag(30));
        label1->setString(replaceAll(nsformat("%.0f", static_cast<double>(_displayingSlot1[2])), "0", "o"));
        label2->setString(replaceAll(nsformat("%.0f", static_cast<double>(_displayingSlot2[2])), "0", "o"));
    }
    else if (t > 219)
    {
        unschedule("updateSlots");
        if (_status == 4)
        {
            showContinueButton();
        }
        else if (_status < 4)
        {
            showWinner();
            schedule([this](float) { showContinueButton(); }, 1.5f, "showContinueButton");
        }
    }
    ++_updatedTimes;
}

// PORT: -[OnlinePostBattle showContinueButton]  @ 0x000be798
void OnlinePostBattle::showContinueButton()
{
    unschedule("showContinueButton");
    auto* item = MenuItemImage::create("OnlinePostBattleContinue1.png", "OnlinePostBattleContinue2.png",
                                       [this](ax::Object*) { leave(); });
    // The button starts below the screen and slides up.
    item->setPosition(Vec2(winSize().width * 0.5f, -winSize().height));
    auto* menu = Menu::create(item, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 100);
    item->runAction(MoveBy::create(0.5f, Vec2(0.0f, winSize().height + (_usingIPad ? 80.0f : 40.0f))));
}

// PORT: -[OnlinePostBattle slotForPlayerWithID:andIndex:]  @ 0x000be994
Sprite* OnlinePostBattle::slotForPlayerWithIDAndIndex(const std::string& id0, int index1)
{
    // index 0 is the local player's panel (left), 1 the enemy's (right).
    auto* gd                = GameData::sharedData();
    auto* manager           = OnlineBattleManager::sharedManager();
    auto* panel             = Sprite::create(index1 == 0 ? "OnlinePostBattleLeft.png" : "OnlinePostBattleRight.png");
    const int scale         = _usingIPad ? 2 : 1;
    const Size size         = panel->getContentSize();
    const std::string alias = uppercase(index1 == 0 ? manager->myAlias() : manager->enemyAlias());
    const float nameX       = static_cast<float>(scale * (index1 == 0 ? 12 : 9));
    const float nameY       = size.height - (_usingIPad ? 96.0f : 48.0f);

    if (!gd->isNormalText(alias))
    {
        // PORT: the original uses the system font HiraKakuProN-W3 (11 pt) for aliases outside the game's own
        // character set; only the game's KKK.ttf is available.
        auto* name = Label::createWithTTF(alias, "KKK.ttf", 11.0f);
        name->setAnchorPoint(Vec2::ZERO);
        name->setPosition(Vec2(nameX, nameY));
        panel->addChild(name, 10);
    }
    else
    {
        auto* name = Label::createWithBMFont("OnlinePostBattleNameFont.fnt", alias);
        name->setAnchorPoint(Vec2::ZERO);
        name->setPosition(Vec2(nameX, nameY));
        panel->addChild(name, 10);
        name->setScale(0.95f);
    }

    std::string avatarFile;
    if (index1 == 0)
    {
        const auto& avatars = asMap(at(gd->avatarsAndPetsInfo(), "Avatars"));
        const auto& current = asMap(at(avatars, at(gd->playerData(), "CurrentAvatar").asString()));
        avatarFile          = at(current, "File").asString();
    }
    else
    {
        avatarFile = manager->enemyAvatarFile();
    }
    auto* avatar = mm::create<SpriteCharacter>(
        [&](SpriteCharacter* o) { return o->initWithFileAndHorizontalMirrorAndDirection(avatarFile, true, "Down"); });
    avatar->setPosition(Vec2(size.width - (_usingIPad ? 80.0f : 40.0f), size.height - (_usingIPad ? 70.0f : 35.0f)));
    panel->addChild(avatar, 5);

    // Battle points, change and new total, all starting at zero. The right panel's texts sit a little
    // higher than the left one's, to line up with its artwork.
    const float textX = static_cast<float>(scale * (index1 == 0 ? 110 : 107));
    const float shift = static_cast<float>((index1 != 0 ? 2 : 0) * scale);
    const float small = static_cast<float>((index1 != 0 ? 1 : 0) * scale);

    auto* points = Label::createWithBMFont("OnlinePostBattleScoreFont.fnt", scoreText(nsformat("%d", 0)));
    points->setAnchorPoint(Vec2::ZERO);
    points->setPosition(Vec2(textX, shift + (size.height - static_cast<float>(scale * 92))));
    panel->addChild(points, 10);

    auto* change = Label::createWithBMFont("OnlinePostBattleScoreFont.fnt", scoreText("+0"));
    change->setAnchorPoint(Vec2::ZERO);
    change->setPosition(Vec2(textX, small + (size.height - static_cast<float>(scale * 116))));
    change->setColor(Color3B(0, 255, 0));
    panel->addChild(change, 10);

    auto* total = Label::createWithBMFont("OnlinePostBattleScoreFont.fnt", scoreText("0"));
    total->setAnchorPoint(Vec2::ZERO);
    total->setPosition(Vec2(textX, small + (size.height - static_cast<float>(scale * 170))));
    panel->addChild(total, 10);

    points->setTag(10);
    change->setTag(20);
    total->setTag(30);
    return panel;
}

// PORT: -[OnlinePostBattle loadBanner]  @ 0x000bf1d0
void OnlinePostBattle::loadBanner()
{
    const char* file;
    switch (_status)
    {
    case 0:
    case 2:
        file = "OnlinePostBattleVictory.png";
        break;
    case 1:
    case 3:
        file = "OnlinePostBattleDefeat.png";
        break;
    default:
        file = "OnlinePostBattleTimeOut.png";
    }
    auto* banner = Sprite::create(file);
    banner->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f + (_usingIPad ? 124.0f : 62.0f)));
    addChild(banner, 0);
}

// PORT: -[OnlinePostBattle playBGM]  @ 0x000bf348
void OnlinePostBattle::playBGM()
{
    // Victory music for a win (also when the enemy left), the title music otherwise.
    const char* music = ((_status | 2) == 2) ? "NewVictoryBGM.mp3" : "GameTitleBGM.wav";
    Audio::shared().playBackgroundMusic(music, true);
    GameData::sharedData()->setTempBGMBeingPlayed(music);
}

// PORT: -[OnlinePostBattle loadHeadline]  @ 0x000bf400
void OnlinePostBattle::loadHeadline()
{
    std::string text;
    Color3B color(255, 255, 255);
    const Color3B green(40, 180, 40);
    const Color3B red(255, 40, 40);
    switch (_status)
    {
    case 0:
        text  = nsformat("You have defeated %@!", OnlineBattleManager::sharedManager()->enemyAlias());
        color = green;
        break;
    case 1:
        text  = nsformat("%@ has defeated you!", OnlineBattleManager::sharedManager()->enemyAlias());
        color = red;
        break;
    case 2:
        text  = nsformat("%@ has left the battle!", OnlineBattleManager::sharedManager()->enemyAlias());
        color = green;
        break;
    case 3:
        text  = "You have left the battle!";
        color = red;
        break;
    case 4:
        text  = "The battle connection has timed out!";
        color = red;
        break;
    default:
        break;
    }
    auto* label = Label::createWithBMFont("Karnivore28White.fnt", text);
    label->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 240.0f : 120.0f));
    label->setColor(color);
    addChild(label, 3);
}

// PORT: -[OnlinePostBattle grantReward]  @ 0x000bf680
void OnlinePostBattle::grantReward()
{
    auto* manager = OnlineBattleManager::sharedManager();
    if (manager->isEnemyAFriend() || (_status | 2) != 2)
        return;
    const int mine   = manager->myBattlePoints();
    const int theirs = manager->enemyBattlePoints();
    int reward;
    if (theirs < mine)
    {
        if (mine - theirs < 71)
            reward = (mine - theirs > 35) ? 5 : 7;
        else
            reward = 3;
    }
    else if (theirs - mine < 71)
    {
        reward = (theirs - mine > 35) ? 10 : 7;
    }
    else
    {
        reward = 13;
    }
    GKNexus::sharedNexus()->reportScoreForLeaderboardID(reward + mine, "micromon_online_battle_points_leaderboard");
}

// PORT: -[OnlinePostBattle allowLeave]  @ 0x000bf770
void OnlinePostBattle::allowLeave()
{
    unschedule("allowLeave");
    _canLeave = true;
}

// PORT: -[OnlinePostBattle ccTouchesEnded:withEvent:]  @ 0x000bf7a8
void OnlinePostBattle::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    if (!_canLeave)
        return;
    if (!_leaving)
        leave();
}

// PORT: -[OnlinePostBattle barsCloseButtonPressed]  @ 0x000bf7e0
void OnlinePostBattle::barsCloseButtonPressed()
{
    if (!_canLeave)
        return;
    if (!_leaving)
        leave();
}

// PORT: -[OnlinePostBattle leave]  @ 0x000bf818
void OnlinePostBattle::leave()
{
    _leaving = true;
    // [CCTextureCache stopDisposalPoolNamed:@"onlinepostbattle"]: Axmol has no disposal pools.
    // The original only restarts the earlier music when musicBeforeOnlineBattle is an empty string,
    // never when it holds a file name, so it effectively never restarts it.
    auto* nexus = GKNexus::sharedNexus();
    if (nexus->currentMatch())
    {
        nexus->currentMatch()->disconnect();
        nexus->setCurrentMatch(nullptr);
    }
    auto* director = Director::getInstance();
    if (!nexus->isInvitationHanderPushed())
    {
        director->replaceScene(OnlineArena::scene());
        nexus->setIsInvitationHanderPushed(false);
        return;
    }
    director->popScene();
}

// PORT: +[OnlinePostBattle sceneWithStatus:]  @ 0x000bcc58
ax::Scene* OnlinePostBattle::sceneWithStatus(int status0)
{
    auto* scene = Scene::create();
    scene->addChild(
        mm::create<OnlinePostBattle>([status0](OnlinePostBattle* o) { return o->initWithStatus(status0); }));
    return scene;
}

}  // namespace mm
