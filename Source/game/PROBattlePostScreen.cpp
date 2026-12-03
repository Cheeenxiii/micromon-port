#include "game/PROBattlePostScreen.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROBattlePostScreen initWithMode:]  @ 0x00154778
bool PROBattlePostScreen::initWithMode(const std::string& mode0)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattlePostScreen onEnter]
// PORT-AUTO
void PROBattlePostScreen::onEnter()
{
    ax::Layer::onEnter();
    this->checkMode();
    return;
}

// PORT: -[PROBattlePostScreen spawnEvolutionBalls]  @ 0x00154968
void PROBattlePostScreen::spawnEvolutionBalls()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen loadBlackScreen]  @ 0x00154d88
void PROBattlePostScreen::loadBlackScreen()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen checkMode]  @ 0x00154ec0
void PROBattlePostScreen::checkMode()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen beginNormalMode]
// PORT-AUTO
void PROBattlePostScreen::beginNormalMode()
{
    this->setAnimationMode(std::string("experience"));
    this->checkForSkillsUnlocked();
    this->loadMicromonSlots();
    return;
}

// PORT: -[PROBattlePostScreen skipPressed]  @ 0x0015504c
void PROBattlePostScreen::skipPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen beginCapturedMode]  @ 0x001556e4
void PROBattlePostScreen::beginCapturedMode()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen loadShareButton]  @ 0x00156684
void PROBattlePostScreen::loadShareButton()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen sharePressed]
// PORT-AUTO
void PROBattlePostScreen::sharePressed()
{
    return;
}

// PORT: -[PROBattlePostScreen parseURLParams:]  @ 0x0015698c
ax::Object* PROBattlePostScreen::parseURLParams(ax::Object* params0)
{
    TODO_PORT();
    return nullptr;
}

// PORT: -[PROBattlePostScreen spawnCyanLine]  @ 0x00156ae4
void PROBattlePostScreen::spawnCyanLine()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen startPlayingSound]
// PORT-AUTO
void PROBattlePostScreen::startPlayingSound()
{
    this->schedule([this](float dt) {
        (void)dt;
        playSound();
    }, 0.8f, "playSound");
    return;
}

// PORT: -[PROBattlePostScreen playSound]
// PORT-AUTO
void PROBattlePostScreen::playSound()
{
    if (_skipPressedFlag == '\0')
    {
        auto IVar1 = (&mm::Audio::shared());
        (IVar1)->playEffect(std::string("Recover1.wav"));
        return;
    }
    this->unschedule("playSound");
    return;
}

// PORT: -[PROBattlePostScreen jumpSound]
// PORT-AUTO
void PROBattlePostScreen::jumpSound()
{
    auto IVar1 = (&mm::Audio::shared());
    (IVar1)->playEffect(std::string("JumpSound.wav"));
    return;
}

// PORT: -[PROBattlePostScreen stopCyanLines]
// PORT-AUTO
void PROBattlePostScreen::stopCyanLines()
{
    this->unschedule("spawnCyanLine");
    this->unschedule("playSound");
    return;
}

// PORT: -[PROBattlePostScreen doTiles:]  @ 0x00156d78
void PROBattlePostScreen::doTiles(ax::Object* tiles0)
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen loadMicromonSlots]  @ 0x00156d90
void PROBattlePostScreen::loadMicromonSlots()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen finishExperienceMode]
// PORT-AUTO
void PROBattlePostScreen::finishExperienceMode()
{
    this->unschedule("finishExperienceMode");
    this->setAnimationMode(std::string("experience_done"));
    return;
}

// PORT: -[PROBattlePostScreen startLevelUpMode]  @ 0x00157f10
void PROBattlePostScreen::startLevelUpMode()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen finishLevelUpMode]
// PORT-AUTO
void PROBattlePostScreen::finishLevelUpMode()
{
    this->unschedule("finishLevelUpMode");
    this->setAnimationMode(std::string("levels_done"));
    mm::objc::removeAllObjects(_statLevelUpLabels);
    return;
}

// PORT: -[PROBattlePostScreen startSkillsMode]  @ 0x00158cf4
void PROBattlePostScreen::startSkillsMode()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen displaySkillDialogs]  @ 0x00158e08
void PROBattlePostScreen::displaySkillDialogs()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen labelWithText:at:andSize:andColor:andAnchor:]  @ 0x0015975c
ax::Label* PROBattlePostScreen::labelWithTextAtAndSizeAndColorAndAnchor(const std::string& text0,
                                                                        const ax::Vec2& at1,
                                                                        float size2,
                                                                        const ax::Color3B& color3,
                                                                        const ax::Vec2& anchor4)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattlePostScreen someoneLevelledUp]  @ 0x001597ec
bool PROBattlePostScreen::someoneLevelledUp()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattlePostScreen checkForSkillsUnlocked]  @ 0x00159918
void PROBattlePostScreen::checkForSkillsUnlocked()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen skillsUnlocked]  @ 0x00159d8c
bool PROBattlePostScreen::skillsUnlocked()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattlePostScreen isSkillOfTypeActive:]  @ 0x00159e68
bool PROBattlePostScreen::isSkillOfTypeActive(const std::string& active0)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattlePostScreen allowSkipSkills]
// PORT-AUTO
void PROBattlePostScreen::allowSkipSkills()
{
    this->unschedule("allowSkipSkills");
    _allowSkipSkill = 1;
    return;
}

// PORT: -[PROBattlePostScreen goToMap]
// PORT-AUTO
void PROBattlePostScreen::goToMap()
{
    this->popScene();
    return;
}

// PORT: -[PROBattlePostScreen nextToEvolve]  @ 0x00159f08
int PROBattlePostScreen::nextToEvolve()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattlePostScreen evolveMicromon:]  @ 0x0015a0e4
void PROBattlePostScreen::evolveMicromon(int micromon0)
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen finishOneEvolution]  @ 0x0015b1fc
void PROBattlePostScreen::finishOneEvolution()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen removeSlots]  @ 0x0015b400
void PROBattlePostScreen::removeSlots()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen loadEvolutionBackground]  @ 0x0015b4dc
void PROBattlePostScreen::loadEvolutionBackground()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen evolutionMonsterDataForMonster:]  @ 0x0015b780
ax::ValueMap PROBattlePostScreen::evolutionMonsterDataForMonster(const ax::ValueMap& monster0)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattlePostScreen showLoot]  @ 0x0015b850
void PROBattlePostScreen::showLoot()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen loadContinueButton]  @ 0x0015b9b8
void PROBattlePostScreen::loadContinueButton()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen continueButtonPressed]  @ 0x0015bae4
void PROBattlePostScreen::continueButtonPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen itemSlotForItem:withAmount:]  @ 0x0015bb24
ax::Sprite* PROBattlePostScreen::itemSlotForItemWithAmount(const std::string& item0, int amount1)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattlePostScreen loadScroller]  @ 0x0015bdb8
void PROBattlePostScreen::loadScroller()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen numberOfScrollerSteps]  @ 0x0015bfa0
int PROBattlePostScreen::numberOfScrollerSteps()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattlePostScreen upButton]  @ 0x0015bfc8
void PROBattlePostScreen::upButton()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen downButton]  @ 0x0015c1b4
void PROBattlePostScreen::downButton()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen refresLootSlots]  @ 0x0015c3a0
void PROBattlePostScreen::refresLootSlots()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen ccTouchesEnded:withEvent:]  @ 0x0015c570
void PROBattlePostScreen::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen finishCaptureMode]  @ 0x0015d6ac
void PROBattlePostScreen::finishCaptureMode()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen loadNameSelector]  @ 0x0015d7a0
void PROBattlePostScreen::loadNameSelector()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen nameChosen:]  @ 0x0015d8b0
void PROBattlePostScreen::nameChosen(const std::string& chosen0)
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen popScene]  @ 0x0015d970
void PROBattlePostScreen::popScene()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen flash]  @ 0x0015da58
void PROBattlePostScreen::flash()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen killSprite:]  @ 0x0015dbf0
void PROBattlePostScreen::killSprite(ax::Node* sprite0)
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen loadCaptureBackground]  @ 0x0015dc04
void PROBattlePostScreen::loadCaptureBackground()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen loadCaptureBackIcons]  @ 0x0015dd64
void PROBattlePostScreen::loadCaptureBackIcons()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen repositionScrollingTexture]  @ 0x0015df0c
void PROBattlePostScreen::repositionScrollingTexture()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen dialogBoxWithText:withColorizedString:]  @ 0x0015dfe8
void PROBattlePostScreen::dialogBoxWithTextWithColorizedString(const std::string& text0, const std::string& string1)
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen dialogBoxWithText:withColorizedStrings:to:]  @ 0x0015e2b0
void PROBattlePostScreen::dialogBoxWithTextWithColorizedStringsTo(const std::string& text0,
                                                                  const ax::ValueVector& strings1,
                                                                  const ax::Color3B& to2)
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen startFireworks]  @ 0x0015e63c
void PROBattlePostScreen::startFireworks()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen spawnFirework]  @ 0x0015e710
void PROBattlePostScreen::spawnFirework()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen fireWorkExplosionFor:]  @ 0x0015e958
void PROBattlePostScreen::fireWorkExplosionFor(ax::Node* for0)
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen stopFireworks]
// PORT-AUTO
void PROBattlePostScreen::stopFireworks()
{
    this->unschedule("spawnFirework");
    auto IVar1 = ax::SpriteFrameCache::getInstance();
    (IVar1)->removeSpriteFramesFromFile(std::string("Fireworks.plist"));
    return;
}

// PORT: -[PROBattlePostScreen killNode:]  @ 0x0015eadc
void PROBattlePostScreen::killNode(ax::Node* node0)
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen killPixel]  @ 0x0015eaf0
void PROBattlePostScreen::killPixel()
{
    TODO_PORT();
}

// PORT: -[PROBattlePostScreen killStream]  @ 0x0015eb1c
void PROBattlePostScreen::killStream()
{
    TODO_PORT();
}

}  // namespace mm
