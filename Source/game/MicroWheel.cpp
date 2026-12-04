#include "game/MicroWheel.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// [CCTexture2D setDefaultAlphaPixelFormat:n] with the cocos2d 1.x enum (1 = RGBA8888, 7 = RGB5A1).
void setAlphaFormat(int format)
{
    if (format == 1)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGBA8);
    else if (format == 7)
        Texture2D::setDefaultAlphaPixelFormat(backend::PixelFormat::RGB5A1);
}

// Removes a node from inside one of its own callbacks: it stays alive until the end of the frame.
template <class T>
void detach(T*& node)
{
    if (node)
    {
        node->retain();
        node->removeFromParentAndCleanup(true);
        node->autorelease();
        node = nullptr;
    }
}

const int kShoppingArrowTag = 0x20bf;
}  // namespace

// PORT: -[MicroWheel initWithEggType:]  @ 0x001bdb24
bool MicroWheel::initWithEggType(int type0)
{
    if (!Layer::init())
        return false;
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(touches, this);
    // The TestFlight checkpoint naming the egg type is dropped.
    auto* gd   = GameData::sharedData();
    _usingIPad = gd->ipad();
    if (lowercase(gd->tempBGMBeingPlayed()) != "newmicrowheelbgm.mp3")
    {
        Audio::shared().playBackgroundMusic("NewMicroWheelBGM.mp3", true);
        gd->setTempBGMBeingPlayed("NewMicroWheelBGM.mp3");
    }
    _sentToStorage = false;
    // [CCTextureCache startDisposalPoolNamed:@"microwheel"]: Axmol has no disposal pools.
    _type          = type0;
    _spinning      = false;
    _showingReward = false;
    _duplicatedSpinRewards.clear();
    _uniqueSpinRewards.clear();
    _spinnedOnce = false;
    _enteredOnce = false;
    _rewardTable = new MicroWheelRewardTable();
    _rewardTable->initWithEggType(_type);
    _levelToUse      = gd->averageLevelOfThreeStrongestMicromon();
    _growthRateToUse = gd->wheelGrowthForMicromonNamed("Pococo");
    _rotator         = mm::create<RotatingWheelText>();
    if (_rotator)
    {
        _rotator->setPosition(Vec2::ZERO);
        addChild(_rotator, 3000);
        _rotator->schedule([r = _rotator](float) { r->move(); }, 0.02f, "move");
    }
    // Only the golden wheel has a fever meter.
    if (_type == 1)
        loadFever();
    generateSpinRewards();
    loadBackground();
    loadBackIcons();
    loadHeaderAndBottom();
    loadPhone();
    loadJackpot();
    loadButton();
    loadBars();
    return true;
}

// PORT: -[MicroWheel dealloc]  @ 0x001c1c30
MicroWheel::~MicroWheel()
{
    AX_SAFE_RELEASE(_rewardTable);
}

// PORT: -[MicroWheel updateTrainerTimers]  @ 0x001bdf74
void MicroWheel::updateTrainerTimers()
{
    GameData::sharedData()->updateTrainerTimers();
    Guardian::sharedGuardian()->update();
}

// PORT: -[MicroWheel onEnter]  @ 0x001bdfd4
void MicroWheel::onEnter()
{
    Layer::onEnter();
    auto* gd = GameData::sharedData();
    if (gd->guardianActivated())
        Guardian::sharedGuardian()->analyzePartyStatsAndCorrectThem(true);
    _bars->updateData();
    if (!_enteredOnce)
    {
        // During the shopping tutorial Malk explains the wheel before it can be used.
        if (gd->shoppingTutorialStage() > 0)
        {
            _bars->disable();
            _button->setEnabled(false);
            _dialogManager = mm::create<DialogManager>();
            _dialogManager->setPosition(Vec2::ZERO);
            addChild(_dialogManager, 10000);
            showDialogForCurrentShoppingTutorialStage();
        }
        _enteredOnce = true;
    }
    schedule([this](float) { updateTrainerTimers(); }, 1.0f, "updateTrainerTimers");
}

// PORT: -[MicroWheel onExit]  @ 0x001be1b4
void MicroWheel::onExit()
{
    Layer::onExit();
    unschedule("updateTrainerTimers");
}

// PORT: -[MicroWheel loadBackground]  @ 0x001be200
void MicroWheel::loadBackground()
{
    _background = Sprite::create(_type == 0 ? "MicroWheelSilverBG.png" : "MicroWheelGoldBG.png");
    _background->setPosition(Vec2(winSize().width * 0.5f, winSize().height * 0.5f));
    if (_usingIPad)
        _background->setScale(1.2f);
    addChild(_background, 0);
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    _blackBase = Sprite::create("MicroWheelPhoneBase.png");
    _blackBase->setAnchorPoint(Vec2(0.5f, 0.0f));
    _blackBase->setPosition(Vec2(winSize().width * 0.5f, 0.0f));
    addChild(_blackBase, 2);
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[MicroWheel loadBackIcons]  @ 0x001be480
void MicroWheel::loadBackIcons()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    // A huge tiled copy of the texture that scrolls diagonally behind the screen.
    _scrollingTexture = Sprite::create("MicroWheelScrollTexture.png", Rect(0.0f, 0.0f, 20480.0f, 20480.0f));
    _scrollingTexture->getTexture()->setTexParameters(
        Texture2D::TexParams(backend::SamplerFilter::NEAREST, backend::SamplerFilter::NEAREST,
                             backend::SamplerAddressMode::REPEAT, backend::SamplerAddressMode::REPEAT));
    _scrollingTexture->setAnchorPoint(Vec2::ZERO);
    _scrollingTexture->setPosition(Vec2::ZERO);
    addChild(_scrollingTexture, 1);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[MicroWheel loadHeaderAndBottom]  @ 0x001be678
void MicroWheel::loadHeaderAndBottom()
{
    // Empty in the original: the bars draw the header and the bottom text.
}

// PORT: -[MicroWheel loadPhone]  @ 0x001be67c
void MicroWheel::loadPhone()
{
    _phone = Sprite::create("MicroWheelPhone.png");
    _phone->setAnchorPoint(Vec2(0.5f, 0.0f));
    _phone->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 80.0f : 20.0f));
    addChild(_phone, 9);
}

// PORT: -[MicroWheel loadJackpot]  @ 0x001be7a0
void MicroWheel::loadJackpot()
{
    _jackpot = mm::create<MicroWheelJackpot>([&](MicroWheelJackpot* o) {
        return o->initWithMonstersAndInitialLevelAndInitialGrowth(_rewardTable->getJackpotNames(), _levelToUse,
                                                                  _growthRateToUse);
    });
    _jackpot->setPosition(Vec2::ZERO);
    if (_usingIPad)
        _jackpot->setPosition(Vec2(0.0f, 60.0f));
    addChild(_jackpot, 8);
}

// PORT: -[MicroWheel loadFever]  @ 0x001be898
void MicroWheel::loadFever()
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    _fever = mm::create<MicroWheelFever>();
    _fever->setPosition(Vec2::ZERO);
    if (_usingIPad)
        _fever->setPosition(Vec2(-110.0f, 190.0f));
    addChild(_fever, 8);
    if (gd->lowQualityMode())
        setAlphaFormat(7);
}

// PORT: -[MicroWheel loadButton]  @ 0x001be9c8
void MicroWheel::loadButton()
{
    _button = MenuItemImage::create("MicroWheelSpinButton1.png", "MicroWheelSpinButton2.png",
                                    [this](Object*) { buttonPressed(); });
    _button->setAnchorPoint(Vec2(1.0f, 0.0f));
    if (_usingIPad)
        _button->setPosition(Vec2(winSize().width - 15.0f, 50.0f));
    else
        _button->setPosition(Vec2(winSize().width - 5.0f, 20.0f));
    auto* menu = Menu::create(_button, nullptr);
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 0x14);
}

// PORT: -[MicroWheel loadBars]  @ 0x001beb5c
void MicroWheel::loadBars()
{
    _bars = mm::create<MicroWheelBars>();
    _bars->setPosition(Vec2::ZERO);
    addChild(_bars, 1000);
    _bars->setBottomText("");
}

// PORT: -[MicroWheel showFinishDialogWithMicromon:andSentToStorage:]  @ 0x001bebe8
void MicroWheel::showFinishDialogWithMicromonAndSentToStorage(const std::string& micromon0, bool storage1)
{
    auto* gd = GameData::sharedData();
    if (gd->lowQualityMode())
        setAlphaFormat(1);
    _finishDialog = Sprite::create("MicroWheelFinishDialog.png");
    _finishDialog->setPosition(Vec2(winSize().width * 0.5f, _usingIPad ? 480.0f : 240.0f));
    addChild(_finishDialog, 0x14);
    if (gd->lowQualityMode())
        setAlphaFormat(7);
    Audio::shared().playEffect("ItemFound.wav");
    const float centre = _finishDialog->getContentSize().width * 0.5f;
    auto* label =
        Label::createWithBMFont("KarnivoreBlack22.fnt", nsformat("Congratulations! You got a %@!", micromon0));
    label->setPosition(Vec2(centre, _usingIPad ? 60.0f : 30.0f));
    _finishDialog->addChild(label, 0);
    label->setScale(0.65f);
    // A full party (six monsters) sends the new one to the hatchery's storage.
    if (storage1)
    {
        auto* sent = Label::createWithBMFont("KarnivoreBlack22.fnt",
                                             nsformat("%@ has been sent to your hatchery network!", micromon0));
        sent->setPosition(Vec2(centre, _usingIPad ? 30.0f : 15.0f));
        _finishDialog->addChild(sent, 0);
        sent->setScale(0.45f);
    }
    _finishDialog->setScale(0.1f);
    _finishDialog->runAction(ScaleTo::create(0.1f, 1.0f));
    _finishDialog->setOpacity(0xdc);
}

// PORT: -[MicroWheel buttonPressed]  @ 0x001bef70
void MicroWheel::buttonPressed()
{
    if (_showingReward)
        return;
    if (_spinning)
    {
        auto* gd = GameData::sharedData();
        if (gd->shoppingTutorialStage() == 0x1b)
        {
            gd->setShoppingTutorialStage(0x1c);
            killShoppingArrow();
        }
        Audio::shared().playEffect("UI Select Option.wav");
        stopSpin();
        return;
    }
    Audio::shared().playEffect("UI Select Option.wav");
    _button->setEnabled(false);
    _bars->disable();
    if (_spinnedOnce)
    {
        attemptToReSpin();
        return;
    }
    // The first spin uses the egg the player came in with.
    if (_type == 1)
        _fever->increaseFever();
    chargeEgg();
    _button->setNormalImage(Sprite::create("MicroWheelStopButton1.png"));
    _button->setSelectedImage(Sprite::create("MicroWheelStopButton2.png"));
    startSpin();
}

// PORT: -[MicroWheel attemptToReSpin]  @ 0x001bf1a0
void MicroWheel::attemptToReSpin()
{
    auto* gd       = GameData::sharedData();
    const int eggs = _type == 1 ? gd->goldenEggs() : gd->silverEggs();
    if (eggs > 0)
    {
        prepareForReSpin();
        return;
    }
    const int price = _type == 1 ? gd->goldenEggPrice() : gd->silverEggPrice();
    if (gd->diamonds() < price)
    {
        Audio::shared().playEffect("UI Error.wav");
        loadPromptWithTextAndYesSelectorAndNoSelector("Not enough diamonds to buy  eggs. Get more diamonds?", [this] {
            yesBuyMoreDiamonds();
        }, [this] { noBuyMoreDiamonds(); });
    }
    else
    {
        Audio::shared().playEffect("UI Select.wav");
        loadPromptWithTextAndYesSelectorAndNoSelector(
            nsformat("You need a %@ Egg. Would you like to buy one for %d diamonds?",
                     std::string(_type == 1 ? "Golden" : "Silver"), price),
            [this] { yesBuyEggWithDiamonds(); }, [this] { noBuyEggWithDiamonds(); });
    }
}

// PORT: -[MicroWheel yesBuyEggWithDiamonds]  @ 0x001bf35c
void MicroWheel::yesBuyEggWithDiamonds()
{
    Audio::shared().playEffect("UI Select Option.wav");
    auto* gd           = GameData::sharedData();
    const int diamonds = gd->diamonds();
    const int price    = _type == 1 ? gd->goldenEggPrice() : gd->silverEggPrice();
    gd->setDiamonds(diamonds - price);
    if (_type == 1)
        gd->setGoldenEggs(gd->goldenEggs() + 1);
    else
        gd->setSilverEggs(gd->silverEggs() + 1);
    _bars->updateData();
    detach(_prompt);
    prepareForReSpin();
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0xff);
}

// PORT: -[MicroWheel noBuyEggWithDiamonds]  @ 0x001bf508
void MicroWheel::noBuyEggWithDiamonds()
{
    Audio::shared().playEffect("UI Back.wav");
    detach(_prompt);
    _bars->enable();
    _button->setEnabled(true);
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0xff);
}

// PORT: -[MicroWheel yesBuyMoreDiamonds]  @ 0x001bf5d0
void MicroWheel::yesBuyMoreDiamonds()
{
    Audio::shared().playEffect("UI Select Option.wav");
    detach(_prompt);
    _bars->enable();
    _button->setEnabled(true);
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingDiamonds());
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0xff);
}

// PORT: -[MicroWheel noBuyMoreDiamonds]  @ 0x001bf6e4
void MicroWheel::noBuyMoreDiamonds()
{
    Audio::shared().playEffect("UI Back.wav");
    detach(_prompt);
    _bars->enable();
    _button->setEnabled(true);
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0xff);
}

// PORT: -[MicroWheel prepareForReSpin]  @ 0x001bf7ac
void MicroWheel::prepareForReSpin()
{
    auto* gd = GameData::sharedData();
    if (lowercase(gd->tempBGMBeingPlayed()) != "newmicrowheelbgm.mp3")
    {
        Audio::shared().playBackgroundMusic("NewMicroWheelBGM.mp3", true);
        gd->setTempBGMBeingPlayed("NewMicroWheelBGM.mp3");
    }
    chargeEgg();
    if (_type == 1)
        _fever->increaseFever();
    _button->setNormalImage(Sprite::create("MicroWheelStopButton1.png"));
    _button->setSelectedImage(Sprite::create("MicroWheelStopButton2.png"));
    detach(_finishDialog);
    detach(_rewarder);
    detach(_spinner);
    // The phone slid off the bottom of the screen to show the reward; bring it back.
    _phone->runAction(MoveBy::create(0.5f, Vec2(0.0f, winSize().height)));
    schedule([this](float) { reSpinReady(); }, 0.6f, "reSpinReady");
}

// PORT: -[MicroWheel reSpinReady]  @ 0x001bfa3c
void MicroWheel::reSpinReady()
{
    unschedule("reSpinReady");
    startSpin();
}

// PORT: -[MicroWheel chargeEgg]  @ 0x001bfa78
void MicroWheel::chargeEgg()
{
    auto* gd = GameData::sharedData();
    if (_type == 1)
        gd->setGoldenEggs(gd->goldenEggs() - 1);
    else
        gd->setSilverEggs(gd->silverEggs() - 1);
    _bars->updateData();
}

// PORT: -[MicroWheel barsCloseButtonPressed]  @ 0x001bfb30
void MicroWheel::barsCloseButtonPressed()
{
    // During the shopping tutorial the wheel can only be left at its last step.
    const int stage = GameData::sharedData()->shoppingTutorialStage();
    if (stage > 0 && stage != 0x22)
        return;
    Audio::shared().playEffect("UI Back.wav");
    if (_showingReward || _spinning)
        return;
    // The original leaves with a 0.6 second fade; Axmol's popScene has no transition.
    Director::getInstance()->popScene();
}

// PORT: -[MicroWheel startSpin]  @ 0x001bfc40
void MicroWheel::startSpin()
{
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0x50);
    _spinnedOnce = true;
    // The stop button only works half a second after the spin starts.
    schedule([this](float) { allowStopSpin(); }, 0.5f, "allowStopSpin");
    _spinning = true;
    _spinner  = mm::create<MicroWheelSpinner>(
        [&](MicroWheelSpinner* o) { return o->initWithRewards(_rewardTable->getUniqueNames()); });
    if (!_spinner)
        return;
    const int k   = _usingIPad ? 2 : 1;
    const float x = _phone->getContentSize().width * 0.5f + static_cast<float>(10 * k);
    _spinner->setPosition(Vec2(x, static_cast<float>(130 * k)));
    _phone->addChild(_spinner, 0);
}

// PORT: -[MicroWheel stopSpin]  @ 0x001bfddc
void MicroWheel::stopSpin()
{
    const std::string reward = chooseReward();
    _spinning                = false;
    _showingReward           = true;
    _button->setEnabled(false);
    mm::setItemImagesOpacity(_button, 100);
    auto* gd           = GameData::sharedData();
    ValueMap& player   = gd->playerData();
    ValueVector& party = player["PlayerMobimon"].asValueVector();
    const int count    = static_cast<int>(party.size());
    _sentToStorage     = count > 5;
    // The new monster gets the average level of the three strongest monsters and the best growth rate.
    _rewardedMonsterData = gd->generateDataForMicromonWithLevelAndGrowthRateWithLimitedSkillset(
        reward, gd->averageLevelOfThreeStrongestMicromon(), 10, false);
    // The TestFlight checkpoint naming the received monster is dropped.
    if (count < 6)
    {
        party.push_back(Value(_rewardedMonsterData));
    }
    else
    {
        ValueVector& storage = player["Storage"].asValueVector();
        // The original inserts it just before the last stored monster.
        if (!storage.empty())
            storage.insert(storage.end() - 1, Value(_rewardedMonsterData));
        else
            storage.push_back(Value(_rewardedMonsterData));
    }
    auto addOnce = [&](const char* key) {
        ValueVector& list = player[key].asValueVector();
        for (const auto& v : list)
            if (v.getType() == Value::Type::STRING && v.asString() == reward)
                return;
        list.push_back(Value(reward));
    };
    addOnce("SeenMicromon");
    addOnce("CapturedMicromon");
    if (gd->shoppingTutorialStage() < 1)
    {
        gd->saveGame();
        gd->showNowSaving();
    }
    _spinner->slowDownWithReward(reward);
    schedule([this](float) { showReward(); }, 7.5f, "showReward");
}

// PORT: -[MicroWheel showReward]  @ 0x001c0228
void MicroWheel::showReward()
{
    unschedule("showReward");
    auto* gd = GameData::sharedData();
    if (lowercase(gd->tempBGMBeingPlayed()) != "newvictorybgm.mp3")
    {
        Audio::shared().playBackgroundMusic("WheelPrize.mp3", true);
        gd->setTempBGMBeingPlayed("WheelPrize.mp3");
    }
    _rewarder = mm::create<MicroWheelRewarder>([&](MicroWheelRewarder* o) {
        return o->initWithRewardAndData(_spinner->getChosenReward(), _rewardedMonsterData);
    });
    if (_rewarder)
    {
        _rewarder->setPosition(Vec2::ZERO);
        addChild(_rewarder, 0x14);
    }
    // The spinner and the phone slide down off the screen while the egg's platform rises.
    _spinner->runAction(Sequence::create(MoveBy::create(0.35f, Vec2(0.0f, -winSize().height)),
                                         CallFunc::create([this] { removeSpinner(); }), nullptr));
    _phone->runAction(MoveBy::create(0.35f, Vec2(0.0f, -winSize().height)));
    _jackpot->setVisible(false);
    schedule([this](float) { finish(); }, 8.0f, "finish");
}

// PORT: -[MicroWheel finish]  @ 0x001c0570
void MicroWheel::finish()
{
    // A full fever meter is spent on the spin that used it.
    if (_type == 1 && _fever->getFeverLevel() > 7)
        _fever->emptyFever();
    showFinishDialogWithMicromonAndSentToStorage(_rewarder ? _rewarder->getRewardName() : std::string(),
                                                 _sentToStorage);
    _bars->enable();
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0xff);
    _button->setEnabled(true);
    _button->setNormalImage(Sprite::create("MicroWheelSpinButton1.png"));
    _button->setSelectedImage(Sprite::create("MicroWheelSpinButton2.png"));
    _spinning      = false;
    _showingReward = false;
    unschedule("finish");
    generateSpinRewards();
    _jackpot->reloadWithMonstersWithEnterAnimation(_rewardTable->getJackpotNames(), true);
    _jackpot->setVisible(true);
    auto* gd = GameData::sharedData();
    if (gd->shoppingTutorialStage() == 0x1c)
    {
        _button->setEnabled(false);
        _bars->disable();
        gd->setShoppingTutorialStage(0x1d);
        showDialogForCurrentShoppingTutorialStage();
    }
}

// PORT: -[MicroWheel generateSpinRewards]  @ 0x001c0818
void MicroWheel::generateSpinRewards()
{
    _levelToUse      = GameData::sharedData()->averageLevelOfThreeStrongestMicromon();
    _growthRateToUse = 10;
    // From fever level 7 the golden wheel switches to its fever table.
    const bool feverMode = _type == 1 && _fever->getFeverLevel() > 6;
    _rewardTable->loadNamesWithFeverMode(feverMode);
}

// PORT: -[MicroWheel chooseReward]  @ 0x001c08c4
std::string MicroWheel::chooseReward()
{
    return _rewardTable->getReward();
}

// PORT: -[MicroWheel highestQualityRewardIndexFrom:]  @ 0x001c08e4
int MicroWheel::highestQualityRewardIndexFrom(const ax::ValueVector& from0)
{
    // Unused by the game. The original returns an uninitialised index when the first entry is already the best.
    const ValueMap& mobimon = GameData::sharedData()->mobimon();
    auto quality = [&](size_t i) { return objc::intValue(at(asMap(at(mobimon, objc::str(at(from0, i)))), "Quality")); };
    int best     = quality(0);
    int index    = 0;
    for (size_t i = 0; i < from0.size(); ++i)
    {
        int q = quality(i);
        if (best < q)
        {
            best  = q;
            index = static_cast<int>(i);
        }
    }
    return index;
}

// PORT: -[MicroWheel removeSpinner]  @ 0x001c0a10
void MicroWheel::removeSpinner()
{
    detach(_spinner);
}

// PORT: -[MicroWheel barsWantToBuyDiamonds]  @ 0x001c0a44
void MicroWheel::barsWantToBuyDiamonds()
{
    if (GameData::sharedData()->shoppingTutorialStage() >= 1)
        return;
    Audio::shared().playEffect("UI Select Option.wav");
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingDiamonds());
}

// PORT: -[MicroWheel barsWantToBuyGold]  @ 0x001c0b04
void MicroWheel::barsWantToBuyGold()
{
    if (GameData::sharedData()->shoppingTutorialStage() >= 1)
        return;
    Audio::shared().playEffect("UI Select Option.wav");
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingGold());
}

// PORT: -[MicroWheel barsWantToBuyGoldenEgg]  @ 0x001c0bc4
void MicroWheel::barsWantToBuyGoldenEgg()
{
    if (GameData::sharedData()->shoppingTutorialStage() >= 1)
        return;
    Audio::shared().playEffect("UI Select Option.wav");
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingGoldenEggs());
}

// PORT: -[MicroWheel barsWantToBuySilverEgg]  @ 0x001c0c84
void MicroWheel::barsWantToBuySilverEgg()
{
    if (GameData::sharedData()->shoppingTutorialStage() >= 1)
        return;
    Audio::shared().playEffect("UI Select Option.wav");
    Director::getInstance()->pushScene(PremiumShop::sceneForBuyingSilverEggs());
}

// PORT: -[MicroWheel allowStopSpin]  @ 0x001c0d44
void MicroWheel::allowStopSpin()
{
    _button->setEnabled(true);
    mm::setItemImagesOpacity(_button, 0xff);
    unschedule("allowStopSpin");
}

// PORT: -[MicroWheel repositionScrollingTexture]  @ 0x001c0da0
void MicroWheel::repositionScrollingTexture()
{
    _scrollingTexture->stopAllActions();
    _scrollingTexture->setPosition(Vec2::ZERO);
    _scrollingTexture->runAction(Sequence::create(MoveBy::create(400.0f, Vec2(-20480.0f, -20480.0f)),
                                                  CallFunc::create([this] { repositionScrollingTexture(); }), nullptr));
}

// PORT: -[MicroWheel loadPromptWithText:andYesSelector:andNoSelector:]  @ 0x001c0e7c
void MicroWheel::loadPromptWithTextAndYesSelectorAndNoSelector(const std::string& text0,
                                                               std::function<void()> yes1,
                                                               std::function<void()> no2)
{
    detach(_prompt);
    _prompt = mm::create<MicroWheelPrompt>([&](MicroWheelPrompt* o) {
        return o->initWithTextAndYesSelectorAndNoSelectorForTarget(text0, std::move(yes1), std::move(no2));
    });
    _prompt->setPosition(Vec2::ZERO);
    addChild(_prompt, 10000);
    mm::setItemImagesOpacity(_bars->getCloseButton(), 0x50);
}

// PORT: -[MicroWheel levelForMonster:]  @ 0x001c0f84
int MicroWheel::levelForMonster(const std::string& monster0)
{
    return _levelToUse;
}

// PORT: -[MicroWheel growthForMonster:]  @ 0x001c0f94
int MicroWheel::growthForMonster(const std::string& monster0)
{
    return _growthRateToUse;
}

// PORT: -[MicroWheel exitScene]  @ 0x001c0fa4
void MicroWheel::exitScene()
{
    unschedule("exitScene");
    Audio::shared().stopBackgroundMusic();
    GameData::sharedData()->setTempBGMBeingPlayed("");
    Director::getInstance()->popScene();
}

// PORT: -[MicroWheel ccTouchesEnded:withEvent:]  @ 0x001c1058
void MicroWheel::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    // Taps only advance the shopping tutorial; a dialog that is still typing swallows them.
    auto* gd = GameData::sharedData();
    if (gd->shoppingTutorialStage() < 1)
        return;
    if (_dialogManager && _dialogManager->isActive() && _dialogManager->isDialogActive())
        return;
    // The arrows point at the spin button (stages 0x19 and 0x21) and at the close button (0x22).
    const Vec2 spinArrow =
        gd->iphone5() ? Vec2(470.0f, 115.0f) : (_usingIPad ? Vec2(435.0f, 100.0f) : Vec2(405.0f, 115.0f));
    switch (gd->shoppingTutorialStage())
    {
    case 0x14:
        gd->setShoppingTutorialStage(0x15);
        killShoppingArrow();
        break;
    case 0x15:
        gd->setShoppingTutorialStage(0x16);
        killShoppingArrow();
        break;
    case 0x16:
        gd->setShoppingTutorialStage(0x17);
        break;
    case 0x17:
        gd->setShoppingTutorialStage(0x18);
        break;
    case 0x18:
        gd->setShoppingTutorialStage(0x19);
        showShoppingArrowAt(spinArrow);
        break;
    case 0x19:
        gd->setShoppingTutorialStage(0x1a);
        break;
    case 0x1a:
        gd->setShoppingTutorialStage(0x1b);
        _dialogManager->clearExistingDialogs();
        _button->setEnabled(true);
        return;
    case 0x1d:
        gd->setShoppingTutorialStage(0x1e);
        break;
    case 0x1e:
        gd->setShoppingTutorialStage(0x1f);
        break;
    case 0x1f:
        gd->setShoppingTutorialStage(0x20);
        break;
    case 0x20:
        gd->setShoppingTutorialStage(0x21);
        showDialogForCurrentShoppingTutorialStage();
        showShoppingArrowAt(spinArrow);
        return;
    case 0x21:
    {
        gd->setShoppingTutorialStage(0x22);
        _dialogManager->clearExistingDialogs();
        Vec2 closeArrow =
            gd->iphone5() ? Vec2(518.0f, 270.0f) : (_usingIPad ? Vec2(490.0f, 295.0f) : Vec2(458.0f, 270.0f));
        showShoppingArrowAt(closeArrow);
        _bars->enable();
        return;
    }
    default:
        return;
    }
    showDialogForCurrentShoppingTutorialStage();
}

// PORT: -[MicroWheel showDialogForCurrentShoppingTutorialStage]  @ 0x001c1478
void MicroWheel::showDialogForCurrentShoppingTutorialStage()
{
    _dialogManager->clearExistingDialogs();
    auto* gd    = GameData::sharedData();
    auto dialog = [this](const std::string& text, const char* position) {
        _dialogManager->displayDialogWithTextAndPositionAndPortraitAndNameAndPortraitDirection(text, position, "",
                                                                                               "Malk", "Left");
    };
    switch (gd->shoppingTutorialStage())
    {
    case 0x14:
        dialog("You can here check how many eggs you have. As you can see, you already have one goldenegg!", "Bottom");
        if (_usingIPad)
            showShoppingArrowAt(Vec2(348.0f, 300.0f));
        else
            showShoppingArrowAt(gd->iphone5() ? Vec2(373.0f, 275.0f) : Vec2(352.0f, 270.0f));
        return;
    case 0x15:
        dialog("You can also buy eggs directly from here by tapping the  \"+\" button.", "Bottom");
        if (_usingIPad)
            showShoppingArrowAt(Vec2(401.0f, 300.0f));
        else
            showShoppingArrowAt(gd->iphone5() ? Vec2(425.0f, 275.0f) : Vec2(404.0f, 270.0f));
        return;
    case 0x16:
        dialog("This is the jackpot, it changes every time you access the wheel.", "Bottom");
        showShoppingArrowAt(Vec2(gd->iphone5() ? 92.0f : 120.0f, 210.0f));
        return;
    case 0x17:
        dialog("It will highlight which ones are the rarest Micromon available each time you access the wheel.",
               "Bottom");
        return;
    case 0x18:
        dialog(
            "Any micromon you get from the wheel will come with the highest development rate, 10. Also, its level "
            "will be equivalent to the average level of your 5 strongest micromon!",
            "Bottom");
        return;
    case 0x19:
        dialog("Ok let's see how lucky you are. Go ahead and spin the wheel!", "Top");
        return;
    case 0x1a:
        dialog("Good luck!", "Top");
        return;
    case 0x1d:
        dialog("Congratulations!!!!", "Bottom");
        return;
    case 0x1e:
        dialog("You just earned a new Micromon!", "Bottom");
        return;
    case 0x1f:
        dialog("Any Micromon you earn will go automatically  to your party, unless its full.", "Bottom");
        return;
    case 0x20:
        dialog("If so, it will be stored in your denn at the Hatchery.", "Bottom");
        return;
    case 0x21:
        dialog(
            "You can spin the wheel multiple times or just exit the lucky wheel. Go ahead and click on the X to "
            "exit.",
            "Top");
        return;
    default:
        return;
    }
}

// PORT: -[MicroWheel showShoppingArrowAt:]  @ 0x001c18b8
void MicroWheel::showShoppingArrowAt(const ax::Vec2& at0)
{
    Vec2 position(at0.x + 26.0f, at0.y);
    if (_usingIPad)
        position = Vec2(position.x * 2.0f, at0.y * 2.0f + 60.0f);
    removeChildByTag(kShoppingArrowTag, true);
    auto* arrow = Sprite::create("ApostoliMoreUpArrow.png");
    arrow->setTag(kShoppingArrowTag);
    addChild(arrow, 10000);
    const float bob = _usingIPad ? 30.0f : 15.0f;
    const int stage = GameData::sharedData()->shoppingTutorialStage();
    if (stage != 0x19 && stage != 0x21)
    {
        // Points up and bobs upward.
        arrow->runAction(RepeatForever::create(Sequence::create(MoveBy::create(0.1f, Vec2(0.0f, bob)),
                                                                MoveBy::create(0.1f, Vec2(0.0f, -bob)),
                                                                DelayTime::create(0.3f), nullptr)));
    }
    else
    {
        // Points down at the spin button.
        arrow->runAction(RepeatForever::create(Sequence::create(MoveBy::create(0.1f, Vec2(0.0f, -bob)),
                                                                MoveBy::create(0.1f, Vec2(0.0f, bob)),
                                                                DelayTime::create(0.3f), nullptr)));
        arrow->setFlippedY(true);
    }
    arrow->setPosition(position);
}

// PORT: -[MicroWheel killShoppingArrow]  @ 0x001c1c18
void MicroWheel::killShoppingArrow()
{
    removeChildByTag(kShoppingArrowTag, true);
}

// PORT: +[MicroWheel sceneWithEggType:]  @ 0x001bdaa4
ax::Scene* MicroWheel::sceneWithEggType(int type0)
{
    ax::Scene* scene = ax::Scene::create();
    auto* wheel      = mm::create<MicroWheel>([&](MicroWheel* o) { return o->initWithEggType(type0); });
    if (scene && wheel)
        scene->addChild(wheel);
    return scene;
}

}  // namespace mm
