#include "game/PROBattlePostScreen.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// The save data's party. In single player the battle works on these very dictionaries, so experience, levels
// and evolutions written here are what the save keeps.
ax::ValueVector& party()
{
    ax::Value& list = GameData::sharedData()->playerData()["PlayerMobimon"];
    if (list.getType() != ax::Value::Type::VECTOR)
        list = ax::Value(ax::ValueVector());
    return list.asValueVector();
}

ax::ValueMap& partyEntry(size_t index)
{
    return party()[index].asValueMap();
}

// A monster's "Stats" table as a writable map.
ax::ValueMap& statsOf(ax::ValueMap& monster)
{
    ax::Value& stats = monster["Stats"];
    if (stats.getType() != ax::Value::Type::MAP)
        stats = ax::Value(ax::ValueMap());
    return stats.asValueMap();
}

int statOf(const ax::ValueMap& monster, const char* key)
{
    return objc::intValue(at(asMap(at(monster, "Stats")), key));
}

// One of the save's name lists (CapturedMicromon, SeenMicromon); null when the save has none.
ax::ValueVector* playerList(const char* key)
{
    auto& data = GameData::sharedData()->playerData();
    auto it    = data.find(key);
    if (it == data.end() || it->second.getType() != ax::Value::Type::VECTOR)
        return nullptr;
    return &it->second.asValueVector();
}

bool listContains(const ax::ValueVector* list, const std::string& name)
{
    return list && objc::containsObject(*list, ax::Value(name));
}

void setAlphaFormat(int n)
{
    switch (n)
    {
    case 1:
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
        break;
    case 6:
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA4);
        break;
    case 7:
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
        break;
    }
}

// The "PlatformPosition" of a monster's core data ("x,y" in iPhone points), scaled for the iPad.
bool platformPosition(PROBattleMonster* monster, bool ipad, float& x, float& y)
{
    const ax::Value& value = at(monster->getCoreData(), "PlatformPosition");
    if (value.getType() == ax::Value::Type::NONE)
        return false;
    const std::vector<std::string> parts = split(objc::str(value), ",");
    const float scale                    = ipad ? 2.0f : 1.0f;
    x                                    = (parts.size() > 0 ? objc::floatValue(parts[0]) : 0.0f) * scale;
    y                                    = (parts.size() > 1 ? objc::floatValue(parts[1]) : 0.0f) * scale;
    return true;
}

// Where the caught monster stands relative to its platform spot in the capture scene.
Vec2 captureOffset(bool iphone5, bool ipad)
{
    if (iphone5)
        return Vec2(180.0f, 35.0f);
    return ipad ? Vec2(330.0f, 70.0f) : Vec2(145.0f, 35.0f);
}

// Paints the letters of every word of `text` that equals `word`. The letters of the label are
// indexed by their position in the text.
void colorizeWord(ax::Label* label, const std::string& text, const std::string& word, const ax::Color3B& color)
{
    const int length = static_cast<int>(word.size());
    int offset       = 0;
    for (const std::string& piece : split(text, " "))
    {
        if (piece == word && length > 0)
        {
            for (int i = 0; i < length; ++i)
            {
                if (auto* letter = label->getLetter(offset + i))
                    letter->setColor(color);
            }
        }
        offset += static_cast<int>(piece.size()) + 1;
    }
}

std::string percentDecode(const std::string& s)
{
    std::string out;
    for (size_t i = 0; i < s.size(); ++i)
    {
        if (s[i] == '%' && i + 2 < s.size() + 0 && std::isxdigit(static_cast<unsigned char>(s[i + 1])) &&
            std::isxdigit(static_cast<unsigned char>(s[i + 2])))
        {
            out += static_cast<char>(std::stoi(s.substr(i + 1, 2), nullptr, 16));
            i += 2;
        }
        else
            out += s[i];
    }
    return out;
}

PROBattleScene* sceneOf(ax::Node* node)
{
    return dynamic_cast<PROBattleScene*>(node->getParent());
}
}  // namespace

// PORT: -[PROBattlePostScreen dealloc]  @ 0x0015eb48
PROBattlePostScreen::~PROBattlePostScreen()
{
    GameData::sharedData()->setProBarPlaySound(false);
    GameData::sharedData()->setProBarDoEcho(false);
    AX_SAFE_RELEASE_NULL(_captureMonster);
    _itemSlots.clear();
}

// PORT: -[PROBattlePostScreen initWithMode:]  @ 0x00154778
bool PROBattlePostScreen::initWithMode(const std::string& mode0)
{
    if (!ax::Layer::init())
        return false;
    // setIsTouchEnabled:YES
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    GameData* gd = GameData::sharedData();
    gd->setProBarPlaySound(true);
    gd->setProBarDoEcho(true);
    _theContinueButtonWasPressed = false;
    _allowSkipSkill              = false;
    _nicknameChosen              = false;
    setMode(mode0);
    setAnimationMode("");
    _usingIPad = gd->ipad();
    _statLevelUpLabels.clear();
    _statLevelUpTargets.clear();
    _pictureURLForSharing = "";
    _preevolutionName     = "";
    _capturedLevel        = 0;
    return true;
}

// PORT: -[PROBattlePostScreen onEnter]  @ 0x00154924
void PROBattlePostScreen::onEnter()
{
    ax::Layer::onEnter();
    checkMode();
}

// PORT: -[PROBattlePostScreen spawnEvolutionBalls]  @ 0x00154968
void PROBattlePostScreen::spawnEvolutionBalls()
{
    // Six balls fly in from a random spot and shrink to a point near the middle of the screen.
    const uint32_t scale = _usingIPad ? 2 : 1;
    for (int n = 0; n < 6; ++n)
    {
        auto* ball    = Sprite::create("EvolutionBall.png");
        const Size ws = winSize();
        const float fromX =
            ws.width * 0.5f - (_usingIPad ? 300.0f : 150.0f) + static_cast<float>(randomUniform(300) * scale);
        const float fromY =
            ws.height * 0.5f - (_usingIPad ? 280.0f : 140.0f) + static_cast<float>(randomUniform(280) * scale);
        ball->setPosition(Vec2(fromX, fromY));
        addChild(ball, 2000);

        const float duration = static_cast<float>(static_cast<double>(randomUniform(12)) * 0.01 + 0.04);
        const float toX =
            ws.width * 0.5f - (_usingIPad ? 40.0f : 20.0f) + static_cast<float>(randomUniform(40) * scale);
        const float toY =
            ws.height * 0.5f - (_usingIPad ? 40.0f : 20.0f) + static_cast<float>(randomUniform(40) * scale);
        ball->runAction(Sequence::create(MoveTo::create(duration, Vec2(toX, toY)), nullptr));
        ball->runAction(Sequence::create(FadeOut::create(duration),
                                         CallFuncN::create([this](ax::Node* n) { killSprite(n); }), nullptr));
        ball->runAction(ScaleTo::create(duration, 0.01f));
    }
}

// PORT: -[PROBattlePostScreen loadBlackScreen]  @ 0x00154d88
void PROBattlePostScreen::loadBlackScreen()
{
    const Size ws = winSize();
    auto* black   = Sprite::create("BlackScreen.png");
    black->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    black->setOpacity(40);
    addChild(black, 0);
    Director::getInstance()->getTextureCache()->removeTextureForKey("BlackScreen.png");
}

// PORT: -[PROBattlePostScreen checkMode]  @ 0x00154ec0
void PROBattlePostScreen::checkMode()
{
    if (lowercase(mode()) == "normal")
    {
        PROBattleScene* scene = sceneOf(this);
        if (scene && scene->tutorial())
        {
            // The tutorial battle goes straight to the evolution of the starter.
            loadEvolutionBackground();
            evolveMicromon(0);
            Audio::shared().playBackgroundMusic("EvolveSceneBGM.mp3", true);
            return;
        }
        loadBlackScreen();
        beginNormalMode();
        return;
    }
    if (lowercase(mode()) == "captured")
        beginCapturedMode();
}

// PORT: -[PROBattlePostScreen beginNormalMode]  @ 0x00155000
void PROBattlePostScreen::beginNormalMode()
{
    setAnimationMode("experience");
    checkForSkillsUnlocked();
    loadMicromonSlots();
}

// PORT: -[PROBattlePostScreen skipPressed]  @ 0x0015504c
void PROBattlePostScreen::skipPressed()
{
    if (_skipPressedFlag)
        return;
    if (_skipMenu)
        _skipMenu->setVisible(false);
    _skipPressedFlag = true;
    if (_pixel)
    {
        _pixel->removeFromParentAndCleanup(true);
        _pixel = nullptr;
    }
    if (_stream)
    {
        _stream->removeFromParentAndCleanup(true);
        _stream = nullptr;
    }
    GameData* gd = GameData::sharedData();
    if (_captureMonster)
    {
        // Jump to the end of the animation: the caught monster standing on its platform.
        _captureMonster->sprite()->stopAllActions();
        _captureMonster->stopAllActions();
        _captureMonster->playIdleAnimation();
        _captureMonster->sprite()->setOpacity(255);
        _captureMonster->sprite()->setColor(Color3B(255, 255, 255));
        _captureMonster->sprite()->setVisible(true);
        _captureMonster->setVisible(true);
        _captureMonster->reposition();
        _captureMonster->setPosition(Vec2::ZERO);
        _captureMonster->sprite()->setPosition(Vec2::ZERO);
        float px, py;
        if (platformPosition(_captureMonster, _usingIPad, px, py))
            _captureMonster->setPosition(Vec2(px, py));
        const Vec2 own    = _captureMonster->getPosition();
        const Vec2 offset = captureOffset(gd->iphone5(), _usingIPad);
        _captureMonster->setPosition(Vec2(own.x + offset.x, own.y + offset.y));

        _captureMonster->sprite()->runAction(RepeatForever::create(
            Sequence::create(ScaleTo::create(0.5f, 1.0f, 1.03f), ScaleTo::create(0.8f, 1.0f, 1.0f), nullptr)));
        const float bob = _usingIPad ? 4.0f : 2.0f;
        _captureMonster->sprite()->runAction(RepeatForever::create(
            Sequence::create(MoveBy::create(0.5f, Vec2(0.0f, bob)), MoveBy::create(0.8f, Vec2(0.0f, -bob)), nullptr)));
    }
    if (_platform)
    {
        _platform->stopAllActions();
        _platform->setPosition(Vec2(_platform->getPositionX(), _usingIPad ? 180.0f : 90.0f));
    }
    unschedule("finishCaptureMode");
    unschedule("playSound");
    unschedule("startPlayingSound");
    unschedule("spawnCyanLine");
    finishCaptureMode();
}

// PORT: -[PROBattlePostScreen beginCapturedMode]  @ 0x001556e4
void PROBattlePostScreen::beginCapturedMode()
{
    setAnimationMode("captured");
    GameData* gd  = GameData::sharedData();
    const Size ws = winSize();

    auto* skip = MenuItemImage::create("StorySkip1.png", "StorySkip2.png", [this](ax::Object*) { skipPressed(); });
    _skipMenu  = Menu::create(skip, nullptr);
    _skipMenu->setPosition(Vec2::ZERO);
    addChild(_skipMenu, 1000);
    skip->setAnchorPoint(Vec2(1.0f, 0.0f));
    const float inset = _usingIPad ? 20.0f : 10.0f;
    skip->setPosition(Vec2(ws.width - inset, inset));
    _skipPressedFlag = false;

    PROBattleScene* scene = sceneOf(this);
    ax::ValueMap& caught  = scene->frontMonster()->getInstanceData();
    _capturedLevel        = statOf(caught, "LEVEL");
    loadCaptureBackground();
    loadCaptureBackIcons();
    _pictureURLForSharing = objc::str(at(caught, "Name"));

    // The monster is kept in an ivar and also parented, so both hold it.
    _captureMonster =
        mm::create<PROBattleMonster>([&](PROBattleMonster* o) { return o->initWithDataAndDirection(caught, "Front"); });
    AX_SAFE_RETAIN(_captureMonster);
    _platform = Sprite::create("MicroWheelEggPlatform.png");
    _platform->setPosition(Vec2(ws.width * 0.5f, -ws.height));
    addChild(_platform, 1000);
    _captureMonster->setPosition(Vec2::ZERO);
    _captureMonster->sprite()->setPosition(Vec2::ZERO);
    float px, py;
    if (platformPosition(_captureMonster, _usingIPad, px, py))
        _captureMonster->setPosition(Vec2(px, py));
    _captureMonster->playIdleAnimation();
    const Vec2 own    = _captureMonster->getPosition();
    const Vec2 offset = captureOffset(gd->iphone5(), _usingIPad);
    _captureMonster->setPosition(Vec2(own.x + offset.x, own.y + offset.y));
    addChild(_captureMonster, 3000);

    // The platform rises into view while the monster is still hidden.
    _platform->runAction(MoveTo::create(4.2f, Vec2(_platform->getPositionX(), _usingIPad ? 180.0f : 90.0f)));
    _captureMonster->sprite()->setOpacity(255);
    _captureMonster->sprite()->setColor(Color3B(0, 0, 0));
    _captureMonster->sprite()->setOpacity(0);

    // The ray of light that beams the monster in.
    const float rayScaleY = _usingIPad ? 1.25f : 1.0f;
    _pixel                = Sprite::create("CaptureRay.png");
    _pixel->setAnchorPoint(Vec2(0.5f, 1.0f));
    _pixel->setScale(0.005f);
    _pixel->setPosition(Vec2(ws.width * 0.5f, ws.height));
    _pixel->setOpacity(0);
    addChild(_pixel, 2000);
    _pixel->runAction(Sequence::create(DelayTime::create(4.0f), FadeIn::create(0.001f),
                                       ScaleTo::create(0.15f, 0.005f, rayScaleY), DelayTime::create(1.5f),
                                       ScaleTo::create(2.1f, 1.0f, rayScaleY), DelayTime::create(1.0f), nullptr));
    _pixel->setOpacity(255);

    _stream = Sprite::create("StreamSprite.png");
    _stream->setAnchorPoint(Vec2(0.5f, 1.0f));
    _stream->setPosition(Vec2(ws.width * 0.5f, ws.height));
    addChild(_stream, 5000);
    _stream->setScaleX(0.01f);
    _stream->runAction(Sequence::create(DelayTime::create(5.65f), ScaleTo::create(2.1f, 1.0f, 1.0f), nullptr));
    _stream->setOpacity(0);

    runAction(Sequence::create(DelayTime::create(4.0f), CallFunc::create([this] { startPlayingSound(); }), nullptr));

    // The monster flickers in, turns white to colour, then hops three times.
    _captureMonster->sprite()->runAction(Sequence::create(
        DelayTime::create(7.75f), DelayTime::create(0.5f),
        Repeat::create(Sequence::create(FadeTo::create(0.001f, 0), DelayTime::create(0.035f),
                                        FadeTo::create(0.001f, 255), DelayTime::create(0.035f), nullptr),
                       45),
        nullptr));
    const float hop = _usingIPad ? 80.0f : 40.0f;
    _captureMonster->sprite()->runAction(
        Sequence::create(DelayTime::create(9.05f), TintTo::create(2.2f, 255, 255, 255), DelayTime::create(2.0f),
                         CallFunc::create([this] { jumpSound(); }), JumpBy::create(0.4f, Vec2::ZERO, hop, 1),
                         CallFunc::create([this] { jumpSound(); }), JumpBy::create(0.4f, Vec2::ZERO, hop, 1),
                         CallFunc::create([this] { jumpSound(); }), JumpBy::create(0.4f, Vec2::ZERO, hop, 1), nullptr));
    _pixel->runAction(Sequence::create(DelayTime::create(11.55f), FadeOut::create(1.0f),
                                       CallFunc::create([this] { stopCyanLines(); }),
                                       CallFuncN::create([this](ax::Node*) { killPixel(); }), nullptr));
    schedule([this](float) { spawnCyanLine(); }, 0.006f, "spawnCyanLine");
    schedule([this](float) { finishCaptureMode(); }, 17.5f, "finishCaptureMode");
}

// PORT: -[PROBattlePostScreen loadShareButton]  @ 0x00156684
void PROBattlePostScreen::loadShareButton()
{
    unschedule("loadShareButton");
    _captureShareButton = MenuItemImage::create("PROBattlePostScreenShare1.png", "PROBattlePostScreenShare2.png",
                                                [this](ax::Object*) { sharePressed(); });
    _captureShareButton->setAnchorPoint(Vec2::ZERO);
    const float inset = _usingIPad ? 20.0f : 10.0f;
    _captureShareButton->setPosition(Vec2(inset, inset));
    auto* menu = Menu::create(_captureShareButton, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 10000);
    // Sharing is not available: the button stays hidden, as it is in the original.
    _captureShareButton->setOpacity(0);
    _captureShareButton->runAction(FadeIn::create(0.2f));
    _captureShareButton->setVisible(false);

    _tapScreen = Sprite::create("GameTitleTapScreen.png");
    _tapScreen->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 120.0f : 60.0f));
    addChild(_tapScreen, 1000);
    _tapScreen->setScale(0.85f);
    _tapScreen->runAction(
        RepeatForever::create(Sequence::create(FadeTo::create(0.4f, 150), FadeTo::create(0.4f, 255), nullptr)));
}

// PORT: -[PROBattlePostScreen sharePressed]  @ 0x00156988
void PROBattlePostScreen::sharePressed() {}

// PORT: -[PROBattlePostScreen parseURLParams:]  @ 0x0015698c
ax::ValueMap PROBattlePostScreen::parseURLParams(const std::string& params0)
{
    // "a=b&c=d" into a table; values are percent-decoded.
    ax::ValueMap result;
    for (const std::string& pair : split(params0, "&"))
    {
        const std::vector<std::string> keyValue = split(pair, "=");
        if (keyValue.size() < 2)
            continue;
        result[keyValue[0]] = ax::Value(percentDecode(keyValue[1]));
    }
    return result;
}

// PORT: -[PROBattlePostScreen spawnCyanLine]  @ 0x00156ae4
void PROBattlePostScreen::spawnCyanLine()
{
    // One streak of the beam, born at the top of the stream and sliding down it.
    auto* line = Sprite::create("CyanLine.png");
    line->setAnchorPoint(Vec2(0.5f, 0.0f));
    const uint32_t scale = _usingIPad ? 2 : 1;
    line->setPosition(Vec2(static_cast<float>(randomUniform(155) * scale), static_cast<float>(scale * 220)));
    if (_stream)
        _stream->addChild(line, 0);
    line->runAction(Sequence::create(MoveBy::create(0.2f, Vec2(0.0f, _usingIPad ? -440.0f : -220.0f)),
                                     CallFuncN::create([this](ax::Node* n) { killNode(n); }), nullptr));
    line->setOpacity(200);
}

// PORT: -[PROBattlePostScreen startPlayingSound]  @ 0x00156c64
void PROBattlePostScreen::startPlayingSound()
{
    schedule([this](float) { playSound(); }, 0.8f, "playSound");
}

// PORT: -[PROBattlePostScreen playSound]  @ 0x00156c88
void PROBattlePostScreen::playSound()
{
    if (!_skipPressedFlag)
    {
        Audio::shared().playEffect("Recover1.wav");
        return;
    }
    unschedule("playSound");
}

// PORT: -[PROBattlePostScreen jumpSound]  @ 0x00156cf8
void PROBattlePostScreen::jumpSound()
{
    Audio::shared().playEffect("JumpSound.wav");
}

// PORT: -[PROBattlePostScreen stopCyanLines]  @ 0x00156d38
void PROBattlePostScreen::stopCyanLines()
{
    unschedule("spawnCyanLine");
    unschedule("playSound");
}

// PORT: -[PROBattlePostScreen doTiles:]  @ 0x00156d78
void PROBattlePostScreen::doTiles(ax::Object* tiles0)
{
    if (auto* tiles = dynamic_cast<TiledSprite*>(tiles0))
        tiles->randomShowTiles();
}

// PORT: -[PROBattlePostScreen loadMicromonSlots]  @ 0x00156d90
void PROBattlePostScreen::loadMicromonSlots()
{
    GameData* gd = GameData::sharedData();
    _slots.clear();
    const int sc  = _usingIPad ? 2 : 1;
    const float f = static_cast<float>(sc);

    const size_t count = party().size();
    // Two rows of three panels, one per party member.
    for (size_t n = 0; n < 6 && n < count; ++n)
    {
        const int row         = static_cast<int>(n / 3);
        const int col         = static_cast<int>(n % 3);
        ax::ValueMap& monster = partyEntry(n);
        ax::ValueMap& stats   = statsOf(monster);

        auto* slot      = Sprite::create("PROBattlePostScreenMonsterSlot.png");
        const Size size = slot->getContentSize();
        float x, y;
        if (gd->iphone5())
        {
            x = (_usingIPad ? 236.0f : 118.0f) + static_cast<float>(col) * (size.width + 35.0f * f);
            y = 223.0f * f - static_cast<float>(row) * (size.height + (_usingIPad ? 10.0f : 5.0f));
        }
        else if (!_usingIPad)
        {
            x = static_cast<float>(col) * (size.width + 15.0f) + 93.0f;
            y = 223.0f - static_cast<float>(row) * (size.height + 5.0f);
        }
        else
        {
            x = static_cast<float>(col) * (size.width + 45.0f) + 215.0f;
            y = 540.0f - static_cast<float>(row) * (size.height + 25.0f);
        }
        slot->setPosition(Vec2(x, y));
        addChild(slot, 1);
        _slots.pushBack(slot);

        auto* nickname = Label::createWithBMFont("KarnivoreBlack22.fnt", objc::str(at(monster, "Nickname")));
        nickname->setAnchorPoint(Vec2::ZERO);
        nickname->setPosition(Vec2(5.0f * f, 107.0f * f));
        nickname->setScale(0.8f);
        slot->addChild(nickname, 0);

        const int maxHp     = objc::intValue(at(stats, "MAXHP"));
        const int hp        = objc::intValue(at(stats, "HP"));
        const int maxEp     = objc::intValue(at(stats, "MAXEP"));
        const int ep        = objc::intValue(at(stats, "EP"));
        const float nextExp = objc::floatValue(at(stats, "NEXTEXP"));
        const float exp     = objc::floatValue(at(stats, "EXP"));
        const float expPercent =
            std::floor(static_cast<float>(static_cast<double>(exp) * (100.0 / static_cast<double>(nextExp))));

        auto* hpText      = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d / %d", hp, maxHp));
        auto* epText      = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d / %d", ep, maxEp));
        auto* percentText = Label::createWithBMFont("Karnivore24.fnt", nsformat("%.0f%%", expPercent));
        percentText->setScale(0.7f);
        epText->setScale(0.7f);
        hpText->setScale(0.7f);
        percentText->setAnchorPoint(Vec2::ZERO);
        epText->setAnchorPoint(Vec2::ZERO);
        hpText->setAnchorPoint(Vec2::ZERO);
        percentText->setAnchorPoint(Vec2(1.0f, 0.05f));
        hpText->setPosition(Vec2(28.0f * f, 48.0f * f));
        epText->setPosition(Vec2(28.0f * f, 30.0f * f));
        percentText->setPosition(Vec2(115.0f * f, 11.0f * f));
        slot->addChild(hpText, 0);
        slot->addChild(epText, 0);
        slot->addChild(percentText, 0);

        auto* hpBar  = mm::create<PROBar>([&](PROBar* o) {
            return o->initWithFileAndMaxAndCurrent("PROBattlePostScreenMonsterSlotHPBar.png", static_cast<float>(maxHp),
                                                    static_cast<float>(hp));
        });
        auto* epBar  = mm::create<PROBar>([&](PROBar* o) {
            return o->initWithFileAndMaxAndCurrent("PROBattlePostScreenMonsterSlotEPBar.png", static_cast<float>(maxEp),
                                                    static_cast<float>(ep));
        });
        auto* expBar = mm::create<PROBar>([&](PROBar* o) {
            return o->initWithFileAndMaxAndCurrent("PROBattlePostScreenMonsterSlotEXPBar.png", nextExp, exp);
        });
        // The bar starts where the experience stood before this battle's gain.
        const int tempExp = objc::intValue(at(stats, "TEMPEXP"));
        expBar->setCurrent(std::max(0.0f, exp - static_cast<float>(tempExp)));
        // Red below 30%, yellow below 60%, green above. A NaN (no max HP) lands on green like the original.
        const double hpPercent = static_cast<double>(hp) * (100.0 / static_cast<double>(maxHp));
        if (!(hpPercent < 30.0))
            hpBar->bar()->setColor(!(hpPercent < 60.0) ? Color3B(0, 255, 0) : Color3B(255, 255, 0));
        else
            hpBar->bar()->setColor(Color3B(255, 0, 0));
        slot->addChild(hpBar, 0);
        slot->addChild(epBar, 0);
        slot->addChild(expBar, 0);
        hpBar->setPosition(Vec2(6.0f * f, 46.0f * f));
        epBar->setPosition(Vec2(6.0f * f, 28.0f * f));
        expBar->setPosition(Vec2(6.0f * f, 8.0f * f));

        // A dark frame over each bar, starting at the bar's left end.
        for (PROBar* bar : {hpBar, epBar, expBar})
        {
            auto* overlay = Sprite::create("PROBattlePostScreenMonsterSlotBarOverlay.png");
            overlay->setAnchorPoint(Vec2(0.0f, 0.5f));
            overlay->setPosition(bar->getPosition());
            slot->addChild(overlay, 1);
        }

        auto* level = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d", objc::intValue(at(stats, "LEVEL"))));
        level->setAnchorPoint(Vec2(0.5f, 0.0f));
        level->setPosition(Vec2(95.0f * f, 83.0f * f));
        slot->addChild(level, 0);

        if (tempExp > 0)
        {
            // "+n" experience rises beside the bar.
            auto* gained = Label::createWithBMFont("Karnivore26.fnt", nsformat("+%d", tempExp));
            gained->setAnchorPoint(Vec2::ZERO);
            gained->setPosition(Vec2(33.0f * f, -35.0f * f));
            gained->setColor(Color3B(255, 255, 0));
            slot->addChild(gained, 10);
            gained->setTag(10);
            gained->runAction(MoveBy::create(2.2f, Vec2(0.0f, _usingIPad ? 88.0f : 44.0f)));
        }
        schedule([this](float) { finishExperienceMode(); }, 2.2f, "finishExperienceMode");
        stats["TEMPEXP"] = ax::Value(0);

        const std::string name = objc::str(at(monster, "Name"));
        auto* atb              = Sprite::create(nsformat("%@_ATB.png", name));
        atb->setPosition(Vec2(27.0f * f, 82.0f * f));
        slot->addChild(atb, 10);
        atb->setScale(0.87f);
        const std::string element = objc::str(at(asMap(at(gd->mobimon(), name)), "Element"));
        auto* icon                = Sprite::create(nsformat("%@_ElementIcon.png", element));
        icon->setScale(0.35f);
        icon->setPosition(Vec2(94.0f * f, 68.0f * f));
        slot->addChild(icon, 10);
    }

    if (gd->lowQualityMode() && !gd->ultraLowQualityMode())
        setAlphaFormat(1);
    _reportTopBar = Sprite::create("PROBattlePostScreenReportTopBar.png");
    _reportTopBar->setAnchorPoint(Vec2(0.0f, 1.0f));
    _reportTopBar->setPosition(Vec2(0.0f, winSize().height));
    addChild(_reportTopBar, 1000);
    if (gd->lowQualityMode())
        setAlphaFormat(7);
    Director::getInstance()->getTextureCache()->removeTextureForKey("PROBattlePostScreenMonsterSlot.png");
}

// PORT: -[PROBattlePostScreen finishExperienceMode]  @ 0x00157ecc
void PROBattlePostScreen::finishExperienceMode()
{
    unschedule("finishExperienceMode");
    setAnimationMode("experience_done");
}

// PORT: -[PROBattlePostScreen startLevelUpMode]  @ 0x00157f10
void PROBattlePostScreen::startLevelUpMode()
{
    unschedule("startLevelUpMode");
    setAnimationMode("levels");
    const float f = _usingIPad ? 2.0f : 1.0f;

    for (size_t i = 0; i < party().size(); ++i)
    {
        ax::ValueMap& monster = partyEntry(i);
        if (statOf(monster, "QUEUEDLEVELS") <= 0)
            continue;
        Audio::shared().playEffect("LevelUpSound.mp3");
        statsOf(monster)["QUEUEDLEVELS"] = ax::Value(0);
        if (i >= _slots.size())
            continue;
        Sprite* slot = _slots.at(i);

        // The level-up sheet laid over the panel: old values on the left, new on the right.
        auto* sheet = Sprite::create("PROBattlePostScreenMonsterSlotLevelUp.png");
        sheet->setPosition(Vec2(slot->getContentSize().width * 0.5f, slot->getContentSize().height * 0.5f));
        slot->addChild(sheet, 100);
        sheet->setTag(0x14);
        const ax::Color3B white(255, 255, 255);
        sheet->addChild(labelWithTextAtAndSizeAndColorAndAnchor(nsformat("%d", statOf(monster, "LEVEL")),
                                                                Vec2(98.0f * f, 106.0f * f), 12.0f, white, Vec2::ZERO));

        auto* flash = Sprite::create("PROBattlePostScreenMonsterSlotLevelUp.png");
        flash->setPosition(slot->getPosition());
        addChild(flash, 1000);
        flash->runAction(
            Sequence::create(FadeOut::create(0.75f), CallFuncN::create([this](ax::Node* n) { killNode(n); }), nullptr));
        flash->runAction(ScaleTo::create(0.75f, 1.35f));

        // Without a table of increases (the monster did not level this battle) every gain reads 0.
        auto increasesIt             = monster.find("TEMP_STATS_INCREASED");
        const ax::ValueMap increases = increasesIt != monster.end() ? asMap(increasesIt->second) : ax::ValueMap();
        const char* keys[4]          = {"MAXHP", "ATK", "DEF", "AGI"};
        const float rowY[4]          = {77.0f, 56.0f, 34.0f, 14.0f};
        for (int k = 0; k < 4; ++k)
        {
            const int now = statOf(monster, keys[k]);
            const int old = now - objc::intValue(at(increases, keys[k]));
            sheet->addChild(labelWithTextAtAndSizeAndColorAndAnchor(nsformat("%d", old), Vec2(30.0f * f, rowY[k] * f),
                                                                    8.0f, white, Vec2::ZERO));
        }
        for (int k = 0; k < 4; ++k)
            sheet->addChild(labelWithTextAtAndSizeAndColorAndAnchor(
                nsformat("%d", statOf(monster, keys[k])), Vec2(90.0f * f, rowY[k] * f), 8.0f, white, Vec2::ZERO));

        // The gains float up from beside the arrows.
        for (int k = 0; k < 4; ++k)
        {
            auto* gain = labelWithTextAtAndSizeAndColorAndAnchor(
                nsformat("+%d", objc::intValue(at(increases, keys[k]))),
                Vec2(65.0f * f, static_cast<float>((0x43 - k * 0x16)) * f), 8.0f, Color3B(255, 255, 0), Vec2::ZERO);
            gain->setTag(0x14);
            gain->setScale(0.65f);
            sheet->addChild(gain, 1000);
            gain->runAction(MoveBy::create(2.0f, Vec2(0.0f, _usingIPad ? 40.0f : 20.0f)));
            _statLevelUpLabels.pushBack(gain);
            _statLevelUpTargets.push_back(static_cast<int>(gain->getPositionY() + (_usingIPad ? 40.0f : 20.0f)));
        }

        // The increases are shown once; clear them for the next level-up.
        if (increasesIt != monster.end() && increasesIt->second.getType() == ax::Value::Type::MAP)
        {
            for (auto& entry : increasesIt->second.asValueMap())
                entry.second = ax::Value(0);
        }
    }
    schedule([this](float) { finishLevelUpMode(); }, 2.0f, "finishLevelUpMode");
}

// PORT: -[PROBattlePostScreen finishLevelUpMode]  @ 0x00158c90
void PROBattlePostScreen::finishLevelUpMode()
{
    unschedule("finishLevelUpMode");
    setAnimationMode("levels_done");
    _statLevelUpLabels.clear();
    _statLevelUpTargets.clear();
}

// PORT: -[PROBattlePostScreen startSkillsMode]  @ 0x00158cf4
void PROBattlePostScreen::startSkillsMode()
{
    setAnimationMode("skills");
    for (Sprite* slot : _slots)
    {
        if (slot->getChildByTag(0x14))
            slot->getChildByTag(0x14)->removeFromParentAndCleanup(true);
    }
    displaySkillDialogs();
}

// PORT: -[PROBattlePostScreen displaySkillDialogs]  @ 0x00158e08
void PROBattlePostScreen::displaySkillDialogs()
{
    GameData* gd  = GameData::sharedData();
    const float f = _usingIPad ? 2.0f : 1.0f;
    for (size_t i = 0; i < party().size(); ++i)
    {
        if (i < _skillsUnlocked.size() && !_skillsUnlocked[i].empty() && i < _slots.size())
        {
            Sprite* slot = _slots.at(i);
            if (slot->getChildByTag(0x1e))
                slot->removeChildByTag(0x1e, true);

            // A banner over the panel announces the next skill, with a flash on top of it.
            auto* banner = Sprite::create("PROBattlePostScreenMonsterSlotSkillUnlocked.png");
            banner->setPosition(Vec2(slot->getContentSize().width * 0.5f, slot->getContentSize().height * 0.5f));
            slot->addChild(banner, 10000);
            banner->setTag(0x1e);
            Audio::shared().playEffect("LevelUpSound.mp3");
            auto* flash = Sprite::create("PROBattlePostScreenMonsterSlotSkillUnlocked.png");
            flash->setPosition(slot->getPosition());
            addChild(flash, 1000);
            flash->runAction(Sequence::create(FadeOut::create(0.55f),
                                              CallFuncN::create([this](ax::Node* n) { killNode(n); }), nullptr));
            flash->runAction(ScaleTo::create(0.55f, 1.55f));

            const std::string skill        = _skillsUnlocked[i][0];
            const bool active              = isSkillOfTypeActive(skill);
            const ax::ValueMap& skillTable = active ? gd->skillsData() : gd->passiveSkillsData();
            const std::string iconFile     = objc::str(at(asMap(at(skillTable, skill)), "Icon"));
            const ax::Color3B white(255, 255, 255);

            auto* icon = Sprite::create(iconFile);
            icon->setPosition(Vec2(53.0f * f, 59.0f * f));
            icon->setScale(1.0f);
            banner->addChild(icon, 1000);
            banner->addChild(labelWithTextAtAndSizeAndColorAndAnchor(
                skill, Vec2(banner->getContentSize().width * 0.5f, _usingIPad ? 42.0f : 21.0f), 13.0f, white,
                Vec2(0.5f, 0.5f)));

            auto* flashIcon = Sprite::create(iconFile);
            flashIcon->setPosition(Vec2(53.0f * f, 59.0f * f));
            flashIcon->setScale(1.0f);
            flash->addChild(flashIcon, 1000);
            auto* flashLabel = labelWithTextAtAndSizeAndColorAndAnchor(
                skill, Vec2(flash->getContentSize().width * 0.5f, _usingIPad ? 42.0f : 21.0f), 13.0f, white,
                Vec2(0.5f, 0.5f));
            flash->addChild(flashLabel);
            flashIcon->runAction(FadeOut::create(0.55f));
            flashLabel->runAction(FadeOut::create(0.55f));

            // The banner fades in; only its plain sprites are faded (the original compared exact classes, and
            // its text labels are of another class).
            banner->setOpacity(0);
            for (ax::Node* child : banner->getChildren())
            {
                if (typeid(*child) == typeid(ax::Sprite))
                {
                    static_cast<ax::Sprite*>(child)->setOpacity(0);
                    child->runAction(FadeIn::create(0.2f));
                }
            }
            banner->runAction(FadeIn::create(0.2f));

            // The skill is learnt right away if there is room: four active skills, one passive.
            ax::ValueMap& monster = partyEntry(i);
            if (!active)
            {
                if (objc::length(at(monster, "PassiveSkill")) == 0)
                    monster["PassiveSkill"] = ax::Value(skill);
            }
            else
            {
                ax::Value& skills = monster["Skills"];
                if (objc::count(skills) < 4)
                {
                    if (skills.getType() != ax::Value::Type::VECTOR)
                        skills = ax::Value(ax::ValueVector());
                    skills.asValueVector().push_back(ax::Value(skill));
                }
            }
            _skillsUnlocked[i].erase(_skillsUnlocked[i].begin());
        }
    }
    schedule([this](float) { allowSkipSkills(); }, 0.3f, "allowSkipSkills");
}

// PORT: -[PROBattlePostScreen labelWithText:at:andSize:andColor:andAnchor:]  @ 0x0015975c
ax::Label* PROBattlePostScreen::labelWithTextAtAndSizeAndColorAndAnchor(const std::string& text0,
                                                                        const ax::Vec2& at1,
                                                                        float size2,
                                                                        const ax::Color3B& color3,
                                                                        const ax::Vec2& anchor4)
{
    // The size is not used: every label is the 24-point font at 0.7.
    (void)size2;
    auto* label = Label::createWithBMFont("Karnivore24.fnt", text0);
    label->setScale(0.7f);
    label->setAnchorPoint(anchor4);
    label->setPosition(at1);
    label->setColor(color3);
    return label;
}

// PORT: -[PROBattlePostScreen someoneLevelledUp]  @ 0x001597ec
bool PROBattlePostScreen::someoneLevelledUp()
{
    for (const ax::Value& entry : party())
    {
        if (statOf(asMap(entry), "QUEUEDLEVELS") != 0)
            return true;
    }
    return false;
}

// PORT: -[PROBattlePostScreen checkForSkillsUnlocked]  @ 0x00159918
void PROBattlePostScreen::checkForSkillsUnlocked()
{
    GameData* gd = GameData::sharedData();
    _skillsUnlocked.clear();
    for (size_t i = 0; i < party().size(); ++i)
    {
        const ax::ValueMap& monster = partyEntry(i);
        _skillsUnlocked.emplace_back();
        std::vector<std::string>& unlocked = _skillsUnlocked.back();
        const int queued                   = statOf(monster, "QUEUEDLEVELS");
        const int level                    = statOf(monster, "LEVEL");
        const ax::ValueMap& core           = asMap(at(gd->mobimon(), objc::str(at(monster, "Name"))));
        // Each queued level is one that was just gained; the first of them is the old level plus one.
        for (int j = 1; j <= queued; ++j)
        {
            const std::string key    = nsformat("%d", level - queued + j);
            const ax::ValueMap& tree = asMap(at(core, "SkillTree"));
            if (tree.find(key) != tree.end())
            {
                for (const std::string& skill : split(objc::str(at(tree, key)), ","))
                    unlocked.push_back(skill);
            }
            const ax::ValueMap& passiveTree = asMap(at(core, "PassiveSkillTree"));
            if (passiveTree.find(key) != passiveTree.end())
            {
                for (const std::string& skill : split(objc::str(at(passiveTree, key)), ","))
                    unlocked.push_back(skill);
            }
        }
    }
}

// PORT: -[PROBattlePostScreen skillsUnlocked]  @ 0x00159d8c
bool PROBattlePostScreen::skillsUnlocked()
{
    for (const auto& list : _skillsUnlocked)
    {
        if (!list.empty())
            return true;
    }
    return false;
}

// PORT: -[PROBattlePostScreen isSkillOfTypeActive:]  @ 0x00159e68
bool PROBattlePostScreen::isSkillOfTypeActive(const std::string& active0)
{
    const ax::ValueMap& skills = GameData::sharedData()->skillsData();
    return skills.find(active0) != skills.end();
}

// PORT: -[PROBattlePostScreen allowSkipSkills]  @ 0x00159ec0
void PROBattlePostScreen::allowSkipSkills()
{
    unschedule("allowSkipSkills");
    _allowSkipSkill = true;
}

// PORT: -[PROBattlePostScreen goToMap]  @ 0x00159ef8
void PROBattlePostScreen::goToMap()
{
    popScene();
}

// PORT: -[PROBattlePostScreen nextToEvolve]  @ 0x00159f08
int PROBattlePostScreen::nextToEvolve()
{
    GameData* gd = GameData::sharedData();
    for (size_t i = 0; i < party().size(); ++i)
    {
        const ax::ValueMap& monster = partyEntry(i);
        const ax::Value& evolution  = at(asMap(at(gd->mobimon(), objc::str(at(monster, "Name")))), "Evolution");
        if (objc::length(evolution) == 0)
            continue;
        // "Name,level": evolves once the monster reaches that level.
        const std::vector<std::string> parts = split(objc::str(evolution), ",");
        const int evolutionLevel             = parts.size() > 1 ? objc::intValue(parts[1]) : 0;
        if (evolutionLevel <= statOf(monster, "LEVEL"))
            return static_cast<int>(i);
    }
    return -1;
}

// PORT: -[PROBattlePostScreen evolveMicromon:]  @ 0x0015a0e4
void PROBattlePostScreen::evolveMicromon(int micromon0)
{
    if (micromon0 < 0 || static_cast<size_t>(micromon0) >= party().size())
        return;
    GameData* gd = GameData::sharedData();
    if (_dialogBox)
    {
        _dialogBox->removeFromParentAndCleanup(true);
        _dialogBox = nullptr;
    }
    if (_captureShareButton)
    {
        _captureShareButton->removeFromParentAndCleanup(true);
        _captureShareButton = nullptr;
        if (_tapScreen)
        {
            _tapScreen->removeFromParentAndCleanup(true);
            _tapScreen = nullptr;
        }
    }
    startPlayingSound();
    schedule([this](float) { spawnEvolutionBalls(); }, 0.04f, "spawnEvolutionBalls");
    setAnimationMode("evolving");

    // Both monsters stand on the platform, slightly left of the middle of the screen.
    const float half = winSize().width * 0.5f;
    const float sc   = _usingIPad ? 2.0f : 1.0f;
    auto place       = [&](PROBattleMonster* monster) {
        float px, py;
        if (!platformPosition(monster, _usingIPad, px, py))
            return;
        if (!_usingIPad && !gd->iphone5())
            monster->setPosition(Vec2(px + half + -50.0f, py + 36.0f));
        else
            monster->setPosition(Vec2(px + half - 110.0f * sc, py + 36.0f * sc));
    };

    ax::ValueMap& entry = partyEntry(static_cast<size_t>(micromon0));
    _oldMonster =
        mm::create<PROBattleMonster>([&](PROBattleMonster* o) { return o->initWithDataAndDirection(entry, "Front"); });
    _oldMonster->sprite()->setPosition(Vec2::ZERO);
    _oldMonster->setPosition(Vec2::ZERO);
    place(_oldMonster);
    _oldMonster->playIdleAnimation();
    _evolutionBackground->addChild(_oldMonster, 25);
    _tempOldName = objc::str(at(_oldMonster->getInstanceData(), "Name"));

    // The evolved form is a copy of the party entry under its new name; the party entry itself changes last.
    _evolvedData = evolutionMonsterDataForMonster(entry);
    _newMonster  = mm::create<PROBattleMonster>(
        [&](PROBattleMonster* o) { return o->initWithDataAndDirection(_evolvedData, "Front"); });
    _pictureURLForSharing = objc::str(at(_evolvedData, "Name"));
    _newMonster->sprite()->setPosition(Vec2::ZERO);
    _newMonster->setPosition(Vec2::ZERO);
    _preevolutionName     = objc::str(at(_oldMonster->getInstanceData(), "Name"));
    _pictureURLForSharing = objc::str(at(_newMonster->getInstanceData(), "Name"));
    place(_newMonster);
    _newMonster->playIdleAnimation();
    _evolutionBackground->addChild(_newMonster, 25);
    if (_usingIPad)
    {
        _oldMonster->setPosition(Vec2(_oldMonster->getPositionX() + 70.0f, _oldMonster->getPositionY()));
        _newMonster->setPosition(Vec2(_newMonster->getPositionX() + 70.0f, _newMonster->getPositionY()));
    }
    _tempNewName = objc::str(at(_newMonster->getInstanceData(), "Name"));

    // The new form joins the album (the tutorial does not touch the save's lists).
    const std::string newName = _tempNewName;
    PROBattleScene* scene     = sceneOf(this);
    if (gd->boolForSwitch("CanLeaveResearch") && !(scene && scene->tutorial()))
    {
        ax::ValueVector* captured = playerList("CapturedMicromon");
        if (captured && !listContains(captured, newName))
            captured->push_back(ax::Value(newName));
    }
    ax::ValueVector* seen = playerList("SeenMicromon");
    if (!listContains(seen, newName))
    {
        gd->setCapturedIsInParty(true);
        if (seen)
            seen->push_back(ax::Value(newName));
    }
    else
        gd->setCapturedIsInParty(false);

    // The old form fades into the new one while both pulse.
    _newMonster->sprite()->setOpacity(0);
    _oldMonster->sprite()->runAction(Sequence::create(DelayTime::create(1.0f), FadeOut::create(7.0f), nullptr));
    _newMonster->sprite()->runAction(Sequence::create(DelayTime::create(1.0f), FadeIn::create(7.0f), nullptr));
    _someoneIsEvolving = true;
    _oldMonster->setAnchorPoint(Vec2(0.5f, 0.0f));
    _newMonster->setAnchorPoint(Vec2(0.5f, 0.0f));
    _oldMonster->runAction(
        RepeatForever::create(Sequence::create(ScaleTo::create(0.55f, 1.0f), ScaleTo::create(0.55f, 0.85f), nullptr)));
    _newMonster->runAction(
        RepeatForever::create(Sequence::create(ScaleTo::create(0.55f, 0.85f), ScaleTo::create(0.55f, 1.0f), nullptr)));
    flash();
    schedule([this](float) { flash(); }, 3.5f, "flash");
    schedule([this](float) { finishOneEvolution(); }, 7.5f, "finishOneEvolution");

    // The party entry becomes the evolved monster; its nickname is reset to the new name.
    entry["Name"]     = ax::Value(objc::str(at(evolutionMonsterDataForMonster(entry), "Name")));
    entry["Nickname"] = entry["Name"];
    if (gd->boolForSwitch("CanLeaveResearch"))
    {
        ax::ValueVector* captured = playerList("CapturedMicromon");
        const std::string name    = objc::str(at(entry, "Name"));
        if (captured && !listContains(captured, name))
            captured->push_back(ax::Value(name));
    }
}

// PORT: -[PROBattlePostScreen finishOneEvolution]  @ 0x0015b1fc
void PROBattlePostScreen::finishOneEvolution()
{
    unschedule("finishOneEvolution");
    unschedule("spawnEvolutionBalls");
    _someoneIsEvolving = false;
    Audio::shared().playEffect("ItemSound.mp3");
    dialogBoxWithTextWithColorizedStringsTo(
        nsformat("Congratulations! Your %@ evolved into a %@ !", _tempOldName, _tempNewName),
        ax::ValueVector{ax::Value(_tempOldName), ax::Value(_tempNewName)}, Color3B(0, 255, 255));
    _evolved = true;
    unschedule("playSound");
    PROBattleScene* scene = sceneOf(this);
    if (!(scene && scene->tutorial()))
        loadShareButton();
    flash();
    if (_oldMonster)
        _oldMonster->stopAllActions();
    if (_newMonster)
    {
        _newMonster->stopAllActions();
        _newMonster->doRecallAnimationForEvolution();
        _newMonster->setScale(1.0f);
    }
}

// PORT: -[PROBattlePostScreen removeSlots]  @ 0x0015b400
void PROBattlePostScreen::removeSlots()
{
    for (Sprite* slot : _slots)
        slot->removeFromParentAndCleanup(true);
    _slots.clear();
}

// PORT: -[PROBattlePostScreen loadEvolutionBackground]  @ 0x0015b4dc
void PROBattlePostScreen::loadEvolutionBackground()
{
    GameData* gd = GameData::sharedData();
    // The battle background is named "<prefix>_<Terrain>.png"; the platform is "Platform_<Terrain>.png".
    const std::string battleBG           = objc::str(at(asMap(at(gd->mapPropertyData(), gd->mapName())), "BattleBG"));
    const std::vector<std::string> parts = split(battleBG, "_");
    const std::string terrain            = parts.size() > 1 ? parts[1] : std::string();
    std::string file                     = nsformat("Platform_%@", terrain);
    if (terrain == "Digital.png" || terrain == "DigitalRed.png" || terrain == "Pixarahi.png")
        file = "Platform_Dungeon.png";
    _evolutionBackground = Sprite::create(file);
    const Size ws        = winSize();
    _evolutionBackground->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    addChild(_evolutionBackground, 1000);
    if (_usingIPad)
        _evolutionBackground->setScale(1.2f);
    _evolutionBackground->setOpacity(0);
    _evolutionBackground->runAction(FadeIn::create(0.2f));
}

// PORT: -[PROBattlePostScreen evolutionMonsterDataForMonster:]  @ 0x0015b780
ax::ValueMap PROBattlePostScreen::evolutionMonsterDataForMonster(const ax::ValueMap& monster0)
{
    // A deep copy of the monster under the name its species evolves into (the first part of "Evolution").
    const std::string name      = objc::str(at(monster0, "Name"));
    const std::string evolution = objc::str(at(asMap(at(GameData::sharedData()->mobimon(), name)), "Evolution"));
    const std::vector<std::string> parts = split(evolution, ",");
    ax::ValueMap copy                    = monster0;
    copy["Name"]                         = ax::Value(parts.empty() ? std::string() : parts[0]);
    return copy;
}

// PORT: -[PROBattlePostScreen showLoot]  @ 0x0015b850
void PROBattlePostScreen::showLoot()
{
    setAnimationMode("loot");
    for (Sprite* slot : _slots)
        slot->removeFromParentAndCleanup(true);
    if (_dialogBox)
    {
        _dialogBox->removeFromParentAndCleanup(true);
        _dialogBox = nullptr;
    }
    Audio::shared().playEffect("UI Cursor.wav");
    schedule([this](float) { popScene(); }, 0.9f, "popScene");
}

// PORT: -[PROBattlePostScreen loadContinueButton]  @ 0x0015b9b8
void PROBattlePostScreen::loadContinueButton()
{
    auto* button = MenuItemImage::create("PROBattlePostScreenContinue1.png", "PROBattlePostScreenContinue2.png",
                                         [this](ax::Object*) { continueButtonPressed(); });
    button->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 80.0f : 40.0f));
    auto* menu = Menu::create(button, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 100000);
}

// PORT: -[PROBattlePostScreen continueButtonPressed]  @ 0x0015bae4
void PROBattlePostScreen::continueButtonPressed()
{
    pause();
    _theContinueButtonWasPressed = true;
    popScene();
}

// PORT: -[PROBattlePostScreen itemSlotForItem:withAmount:]  @ 0x0015bb24
ax::Sprite* PROBattlePostScreen::itemSlotForItemWithAmount(const std::string& item0, int amount1)
{
    const float f              = _usingIPad ? 2.0f : 1.0f;
    auto* slot                 = Sprite::create("PROBattlePostScreenLootSlot.png");
    const std::string iconFile = objc::str(at(asMap(at(GameData::sharedData()->itemsData(), item0)), "Icon"));
    auto* icon                 = Sprite::create(iconFile);
    icon->setAnchorPoint(Vec2(0.5f, 0.0f));
    icon->setPosition(Vec2(30.0f * f, 14.0f * f));
    slot->addChild(icon, 0);

    auto* name = Label::createWithBMFont("KarnivoreBlack22.fnt", item0);
    name->setAnchorPoint(Vec2::ZERO);
    name->setPosition(Vec2(71.0f * f, 20.0f * f));
    name->setColor(Color3B(255, 255, 255));
    name->setScale(0.8f);
    slot->addChild(name, 0);

    auto* amount = Label::createWithBMFont("Karnivore24.fnt", nsformat("%d", amount1));
    amount->setAnchorPoint(Vec2::ZERO);
    amount->setPosition(Vec2(206.0f * f, 19.0f * f));
    amount->setColor(Color3B(255, 255, 255));
    slot->addChild(amount, 0);
    return slot;
}

// PORT: -[PROBattlePostScreen loadScroller]  @ 0x0015bdb8
void PROBattlePostScreen::loadScroller()
{
    if (_scroller)
    {
        _scroller->removeFromParentAndCleanup(true);
        _scroller = nullptr;
    }
    _scroller = mm::create<PROVerticalScroller>();
    _scroller->loadGraphicsWithBarAndButtonAndCursor("General_ScrollerBG.png", "General_ScrollerArrowUp",
                                                     "General_ScrollerCursor.png");
    _scroller->loadDataWithHeightAndElementsAndIndex(_usingIPad ? 216.0f : 108.0f, numberOfScrollerSteps(), 0);
    if (_lootBox)
    {
        _lootBox->addChild(_scroller, 10);
        const Size box = _lootBox->getContentSize();
        _scroller->setPosition(Vec2(box.width - (_usingIPad ? 70.0f : 35.0f), box.height * 0.5f));
    }
    _scroller->setScale(1.0f);
}

// PORT: -[PROBattlePostScreen numberOfScrollerSteps]  @ 0x0015bfa0
int PROBattlePostScreen::numberOfScrollerSteps()
{
    // Four slots are visible at once; each further slot is one more step.
    if (_amountOfLoot < 4)
        return 1;
    return _amountOfLoot - 2;
}

// PORT: -[PROBattlePostScreen upButton]  @ 0x0015bfc8
void PROBattlePostScreen::upButton()
{
    for (Sprite* slot : _itemSlots)
    {
        const Vec2 p = slot->getPosition();
        slot->setPosition(Vec2(p.x, p.y - slot->getContentSize().height - (_usingIPad ? 8.0f : 4.0f)));
    }
    refresLootSlots();
}

// PORT: -[PROBattlePostScreen downButton]  @ 0x0015c1b4
void PROBattlePostScreen::downButton()
{
    for (Sprite* slot : _itemSlots)
    {
        const Vec2 p = slot->getPosition();
        slot->setPosition(Vec2(p.x, p.y + slot->getContentSize().height + (_usingIPad ? 8.0f : 4.0f)));
    }
    refresLootSlots();
}

// PORT: -[PROBattlePostScreen refresLootSlots]  @ 0x0015c3a0
void PROBattlePostScreen::refresLootSlots()
{
    const int index = _scroller ? _scroller->index() : 0;
    int slotIndex   = 0;
    for (Sprite* slot : _itemSlots)
    {
        slot->setVisible(!(slotIndex < index) && slotIndex < index + _amountOfLoot - 1);
        ++slotIndex;
    }
    if (_upArrow)
        _upArrow->setVisible(index >= 1);
    if (_downArrow)
        _downArrow->setVisible(index < _amountOfLoot - 3);
}

// PORT: -[PROBattlePostScreen ccTouchesEnded:withEvent:]  @ 0x0015c570
void PROBattlePostScreen::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    (void)ended0;
    (void)event1;
    if (_theContinueButtonWasPressed)
        return;
    if (lowercase(animationMode()) == "loot")
        return;
    PROBattleScene* scene = sceneOf(this);
    GameData* gd          = GameData::sharedData();
    const bool tutorial   = scene && scene->tutorial();

    // The tutorial battle ends by handing the screen back to the scene.
    auto leaveToTutorial = [&] {
        scene->showInterface();
        scene->loadBGM();
    };

    // After the levels and skills: the next evolution, or the loot.
    auto evolveOrLoot = [&] {
        if (nextToEvolve() != -1)
        {
            removeSlots();
            loadEvolutionBackground();
            evolveMicromon(nextToEvolve());
            Audio::shared().playBackgroundMusic("EvolveSceneBGM.mp3", true);
        }
        else
            showLoot();
    };

    // Starts the next evolution once the current one is dismissed.
    auto nextEvolution = [&] {
        setAnimationMode("evolving");
        if (_oldMonster)
            _oldMonster->removeFromParentAndCleanup(true);
        if (_newMonster)
            _newMonster->removeFromParentAndCleanup(true);
        _oldMonster = nullptr;
        _newMonster = nullptr;
        Audio::shared().playBackgroundMusic("EvolveSceneBGM.mp3", true);
        evolveMicromon(nextToEvolve());
    };

    // The screen removes itself; keep it alive until this handler is done.
    auto removeSelf = [this] {
        retain();
        removeFromParentAndCleanup(true);
        autorelease();
    };

    if (lowercase(mode()) != "normal")
    {
        // Capture: "Congratulations!" is up; each tap moves on to the next message.
        const std::string am = lowercase(animationMode());
        if (am == "capture_displayed1")
        {
            const std::string name = objc::str(at(scene->frontMonster()->getInstanceData(), "Name"));
            dialogBoxWithTextWithColorizedString(nsformat("You caught %@ !", name), name);
            setAnimationMode("capture_displayed2");
            Audio::shared().playEffect("UI Cursor.wav");
            return;
        }
        if (am == "capture_displayed2")
        {
            const std::string name = objc::str(at(scene->frontMonster()->getInstanceData(), "Name"));
            Audio::shared().playEffect("UI Cursor.wav");
            // Without room in the party, the monster goes to the storage ("denn"); the tutorial always has room.
            const bool toStorage = !gd->capturedIsInParty() && !tutorial;
            dialogBoxWithTextWithColorizedString(
                nsformat(toStorage ? "%@ was sent to your denn!" : "%@ joined your party!", name), name);
            setAnimationMode("capture_done");
            return;
        }
        if (am != "capture_done")
            return;
        Audio::shared().playEffect("UI Cursor.wav");
        if (_dialogBox)
        {
            _dialogBox->removeFromParentAndCleanup(true);
            _dialogBox = nullptr;
        }
        if (tutorial)
        {
            scene->summonMonsterWithDataAndDirection(partyEntry(0), "Back");
            scene->tutorial()->setStep(0x17);
            scene->tutorial()->nextStep();
            leaveToTutorial();
            scene->executeTurn();
            removeSelf();
            return;
        }
        // Rescheduling a scheduled selector only updated its interval in cocos2d 1.x; Axmol restarts the timer,
        // so taps less than a second apart would keep the screen up forever.
        if (!isScheduled("popScene"))
            schedule([this](float) { popScene(); }, 1.0f, "popScene");
        return;
    }

    // Normal battle end. The report goes experience -> levels -> skills -> evolutions -> loot.
    if (animationMode() == "experience")
    {
        // Skip the rising "+n" labels to their final place.
        for (Sprite* slot : _slots)
        {
            if (ax::Node* gained = slot->getChildByTag(10))
            {
                gained->stopAllActions();
                gained->setPosition(Vec2(gained->getPositionX(), _usingIPad ? 20.0f : 10.0f));
            }
        }
        finishExperienceMode();
        return;
    }
    const std::string am = lowercase(animationMode());
    if (am == "experience_done")
    {
        if (someoneLevelledUp())
            startLevelUpMode();
        else
            showLoot();
        return;
    }
    if (am == "levels")
    {
        for (size_t i = 0; i < _statLevelUpLabels.size() && i < _statLevelUpTargets.size(); ++i)
        {
            ax::Node* label = _statLevelUpLabels.at(i);
            label->stopAllActions();
            label->setPosition(Vec2(label->getPositionX(), static_cast<float>(_statLevelUpTargets[i])));
        }
        finishLevelUpMode();
        return;
    }
    if (am == "levels_done")
    {
        Audio::shared().playEffect("UI Cursor.wav");
        if (!skillsUnlocked())
            evolveOrLoot();
        else
            startSkillsMode();
        return;
    }
    if (am == "skills")
    {
        if (!_allowSkipSkill)
            return;
        if (!skillsUnlocked())
            evolveOrLoot();
        else
            displaySkillDialogs();
        return;
    }
    if (am == "evolving")
    {
        if (_someoneIsEvolving)
            return;
        if (!gd->capturedIsInParty())
        {
            if (nextToEvolve() == -1)
            {
                Audio::shared().playEffect("UI Cursor.wav");
                if (!tutorial)
                {
                    Audio::shared().playEffect("UI Cursor.wav");
                    showLoot();
                    return;
                }
                scene->tutorial()->scheduleNextStep(1.5f);
                leaveToTutorial();
                scene->summonMonsterWithDataAndDirection(partyEntry(0), "Back");
                removeSelf();
                return;
            }
            nextEvolution();
            return;
        }
        // A species new to the album: one more message before moving on.
        Audio::shared().playEffect("UI Cursor.wav");
        dialogBoxWithTextWithColorizedStringsTo("Micromon database has been updated!",
                                                ax::ValueVector{ax::Value("database")}, Color3B(255, 255, 0));
        setAnimationMode("evolvingsecondmessage");
        return;
    }
    if (am == "evolvingsecondmessage")
    {
        Audio::shared().playEffect("UI Cursor.wav");
        if (_someoneIsEvolving)
            return;
        if (nextToEvolve() == -1)
        {
            if (!tutorial)
            {
                showLoot();
                return;
            }
            scene->tutorial()->scheduleNextStep(1.5f);
            leaveToTutorial();
            scene->summonMonsterWithDataAndDirection(partyEntry(0), "Back");
            removeSelf();
            return;
        }
        nextEvolution();
    }
}

// PORT: -[PROBattlePostScreen finishCaptureMode]  @ 0x0015d6ac
void PROBattlePostScreen::finishCaptureMode()
{
    unschedule("finishCaptureMode");
    if (_skipMenu)
        _skipMenu->setVisible(false);
    dialogBoxWithTextWithColorizedString("Congratulations!", "");
    Audio::shared().playEffect("ItemSound.mp3");
    setAnimationMode("capture_displayed1");
    PROBattleScene* scene = sceneOf(this);
    if (!(scene && scene->tutorial()))
        loadShareButton();
}

// PORT: -[PROBattlePostScreen loadNameSelector]  @ 0x0015d7a0
void PROBattlePostScreen::loadNameSelector()
{
    if (getChildByTag(0x7b))
        removeChildByTag(0x7b, true);
    _nameSelector = mm::create<NameSelection>();
    _nameSelector->setPosition(Vec2::ZERO);
    addChild(_nameSelector, 100);
    // Confirming without typing keeps the species name.
    if (PROBattleScene* scene = sceneOf(this))
        _nameSelector->textField()->setText(objc::str(at(scene->frontMonster()->getInstanceData(), "Name")));
}

// PORT: -[PROBattlePostScreen nameChosen:]  @ 0x0015d8b0
void PROBattlePostScreen::nameChosen(const std::string& chosen0)
{
    PROBattleScene* scene = sceneOf(this);
    if (scene)
    {
        if (ax::ValueMap* captured = scene->getCapturedMonsterData())
            (*captured)["Nickname"] = ax::Value(chosen0);
    }
    if (_nameSelector)
    {
        _nameSelector->removeFromParentAndCleanup(true);
        _nameSelector = nullptr;
    }
    _nicknameChosen = true;
    schedule([this](float) { popScene(); }, 1.0f, "popScene");
}

// PORT: -[PROBattlePostScreen popScene]  @ 0x0015d970
void PROBattlePostScreen::popScene()
{
    unschedule("popScene");
    // The original also released the battle scene's extra retains (a cocos2d 1.x workaround) and faded
    // out over 0.6 s; Axmol's popScene has no transition.
    Director::getInstance()->popScene();
}

// PORT: -[PROBattlePostScreen flash]  @ 0x0015da58
void PROBattlePostScreen::flash()
{
    Audio::shared().playEffect("FlashReverb.wav");
    auto* white = Sprite::create("WhiteBackground.png");
    white->setAnchorPoint(Vec2::ZERO);
    white->setPosition(Vec2::ZERO);
    addChild(white, 100000);
    if (_usingIPad)
        white->setScale(1.2f);
    white->runAction(
        Sequence::create(FadeTo::create(2.5f, 0), CallFuncN::create([this](ax::Node* n) { killSprite(n); }), nullptr));
    unschedule("flash");
}

// PORT: -[PROBattlePostScreen killSprite:]  @ 0x0015dbf0
void PROBattlePostScreen::killSprite(ax::Node* sprite0)
{
    sprite0->removeFromParentAndCleanup(true);
}

// PORT: -[PROBattlePostScreen loadCaptureBackground]  @ 0x0015dc04
void PROBattlePostScreen::loadCaptureBackground()
{
    auto* background = Sprite::create("MicroWheelGoldBG.png");
    const Size ws    = winSize();
    background->setPosition(Vec2(ws.width * 0.5f, ws.height * 0.5f));
    addChild(background, 0);
    if (_usingIPad)
        background->setScale(1.2f);
    background->setOpacity(0);
    background->runAction(FadeIn::create(1.5f));
}

// PORT: -[PROBattlePostScreen loadCaptureBackIcons]  @ 0x0015dd64
void PROBattlePostScreen::loadCaptureBackIcons()
{
    // A huge tiled copy of the texture that scrolls diagonally behind the capture.
    _scrollingTexture = Sprite::create("MicroWheelScrollTexture.png", Rect(0.0f, 0.0f, 20480.0f, 20480.0f));
    _scrollingTexture->getTexture()->setTexParameters(
        Texture2D::TexParams(backend::SamplerFilter::NEAREST, backend::SamplerFilter::NEAREST,
                             backend::SamplerAddressMode::REPEAT, backend::SamplerAddressMode::REPEAT));
    _scrollingTexture->setAnchorPoint(Vec2::ZERO);
    _scrollingTexture->setPosition(Vec2::ZERO);
    addChild(_scrollingTexture, 1);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
    _scrollingTexture->setOpacity(0);
    _scrollingTexture->runAction(FadeIn::create(1.5f));
}

// PORT: -[PROBattlePostScreen repositionScrollingTexture]  @ 0x0015df0c
void PROBattlePostScreen::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[PROBattlePostScreen dialogBoxWithText:withColorizedString:]  @ 0x0015dfe8
void PROBattlePostScreen::dialogBoxWithTextWithColorizedString(const std::string& text0, const std::string& string1)
{
    if (_dialogBox)
    {
        _dialogBox->removeFromParentAndCleanup(true);
        _dialogBox = nullptr;
    }
    _dialogBox = Sprite::create("SimpleDialogBox.png");
    _dialogBox->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 520.0f : 260.0f));
    addChild(_dialogBox, 1000000);
    auto* label = Label::createWithBMFont("KarnivoreBlack17WhiteOutline.fnt", text0);
    label->setPosition(Vec2(_dialogBox->getContentSize().width * 0.5f, _dialogBox->getContentSize().height * 0.5f));
    _dialogBox->addChild(label, 0);
    // The colourized word is cyan.
    if (!string1.empty())
        colorizeWord(label, text0, string1, Color3B(0, 255, 255));
}

// PORT: -[PROBattlePostScreen dialogBoxWithText:withColorizedStrings:to:]  @ 0x0015e2b0
void PROBattlePostScreen::dialogBoxWithTextWithColorizedStringsTo(const std::string& text0,
                                                                  const ax::ValueVector& strings1,
                                                                  const ax::Color3B& to2)
{
    if (_dialogBox)
    {
        _dialogBox->removeFromParentAndCleanup(true);
        _dialogBox = nullptr;
    }
    _dialogBox = Sprite::create("SimpleDialogBox.png");
    _dialogBox->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 620.0f : 260.0f));
    addChild(_dialogBox, 1000000);
    auto* label = Label::createWithBMFont("KarnivoreBlack17WhiteOutline.fnt", text0);
    label->setPosition(Vec2(_dialogBox->getContentSize().width * 0.5f, _dialogBox->getContentSize().height * 0.5f));
    _dialogBox->addChild(label, 0);
    for (const ax::Value& word : strings1)
        colorizeWord(label, text0, objc::str(word), to2);
}

// PORT: -[PROBattlePostScreen startFireworks]  @ 0x0015e63c
void PROBattlePostScreen::startFireworks()
{
    SpriteFrameCache::getInstance()->addSpriteFramesWithFile("Fireworks.plist");
    _fireworksBatch = SpriteBatchNode::create("Fireworks.png");
    _fireworksBatch->setPosition(Vec2::ZERO);
    addChild(_fireworksBatch, 3);
    schedule([this](float) { spawnFirework(); }, 0.4f, "spawnFirework");
}

// PORT: -[PROBattlePostScreen spawnFirework]  @ 0x0015e710
void PROBattlePostScreen::spawnFirework()
{
    // One or two rockets per call, from random spots along the bottom edge.
    const int rockets = (randomUniform(2) != 0) ? 2 : 1;
    const int sc      = _usingIPad ? 2 : 1;
    for (int n = 0; n < rockets; ++n)
    {
        const int x = (_usingIPad ? 140 : 70) - sc * 140 +
                      static_cast<int>(randomUniform(static_cast<uint32_t>(winSize().width)));
        const int y  = static_cast<int>(randomUniform(_usingIPad ? 360 : 180)) - sc * 120;
        auto* rocket = spriteWithFrameName("FireworkBase.png");
        rocket->setPosition(Vec2(static_cast<float>(x), static_cast<float>(y)));
        _fireworksBatch->addChild(rocket, 0);
        rocket->runAction(Sequence::create(MoveBy::create(0.3f, Vec2(0.0f, _usingIPad ? 500.0f : 250.0f)),
                                           CallFuncN::create([this](ax::Node* n) { fireWorkExplosionFor(n); }),
                                           CallFuncN::create([this](ax::Node* n) { killNode(n); }), nullptr));
    }
}

// PORT: -[PROBattlePostScreen fireWorkExplosionFor:]  @ 0x0015e958
void PROBattlePostScreen::fireWorkExplosionFor(ax::Node* for0)
{
    for0->setOpacity(0);
    auto* burst = ParticleSystemQuad::create("FireworkExplosion.plist");
    burst->setPosition(for0->getPosition());
    addChild(burst, 1000);
    burst->runAction(
        Sequence::create(DelayTime::create(2.0f), CallFuncN::create([this](ax::Node* n) { killNode(n); }), nullptr));
}

// PORT: -[PROBattlePostScreen stopFireworks]  @ 0x0015ea80
void PROBattlePostScreen::stopFireworks()
{
    unschedule("spawnFirework");
    SpriteFrameCache::getInstance()->removeSpriteFramesFromFile("Fireworks.plist");
}

// PORT: -[PROBattlePostScreen killNode:]  @ 0x0015eadc
void PROBattlePostScreen::killNode(ax::Node* node0)
{
    node0->removeFromParentAndCleanup(true);
}

// PORT: -[PROBattlePostScreen killPixel]  @ 0x0015eaf0
void PROBattlePostScreen::killPixel()
{
    if (_pixel)
        _pixel->removeFromParentAndCleanup(true);
    _pixel = nullptr;
}

// PORT: -[PROBattlePostScreen killStream]  @ 0x0015eb1c
void PROBattlePostScreen::killStream()
{
    if (_stream)
        _stream->removeFromParentAndCleanup(true);
    _stream = nullptr;
}
}  // namespace mm
