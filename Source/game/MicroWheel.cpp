#include "game/MicroWheel.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheel initWithEggType:]  @ 0x001bdb24
bool MicroWheel::initWithEggType(int type0)
{
    TODO_PORT(); return {};
}

// PORT: -[MicroWheel updateTrainerTimers]  @ 0x001bdf74
void MicroWheel::updateTrainerTimers()
{
    TODO_PORT();
}

// PORT: -[MicroWheel onEnter]  @ 0x001bdfd4
void MicroWheel::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// PORT: -[MicroWheel onExit]
// PORT-AUTO: tools/codegen/transpile.py (review)
void MicroWheel::onExit()
{
  ax::Layer::onExit();
  this->unschedule("updateTrainerTimers");
  return;
}

// PORT: -[MicroWheel loadBackground]  @ 0x001be200
void MicroWheel::loadBackground()
{
    TODO_PORT();
}

// PORT: -[MicroWheel loadBackIcons]  @ 0x001be480
void MicroWheel::loadBackIcons()
{
    TODO_PORT();
}

// PORT: -[MicroWheel loadHeaderAndBottom]
// PORT-AUTO: tools/codegen/transpile.py (review)
void MicroWheel::loadHeaderAndBottom()
{
  return;
}

// PORT: -[MicroWheel loadPhone]  @ 0x001be67c
void MicroWheel::loadPhone()
{
    TODO_PORT();
}

// PORT: -[MicroWheel loadJackpot]  @ 0x001be7a0
void MicroWheel::loadJackpot()
{
    TODO_PORT();
}

// PORT: -[MicroWheel loadFever]  @ 0x001be898
void MicroWheel::loadFever()
{
    TODO_PORT();
}

// PORT: -[MicroWheel loadButton]  @ 0x001be9c8
void MicroWheel::loadButton()
{
    TODO_PORT();
}

// PORT: -[MicroWheel loadBars]  @ 0x001beb5c
void MicroWheel::loadBars()
{
    TODO_PORT();
}

// PORT: -[MicroWheel showFinishDialogWithMicromon:andSentToStorage:]  @ 0x001bebe8
void MicroWheel::showFinishDialogWithMicromonAndSentToStorage(ax::Object* micromon0, bool storage1)
{
    TODO_PORT();
}

// PORT: -[MicroWheel buttonPressed]  @ 0x001bef70
void MicroWheel::buttonPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheel attemptToReSpin]  @ 0x001bf1a0
void MicroWheel::attemptToReSpin()
{
    TODO_PORT();
}

// PORT: -[MicroWheel yesBuyEggWithDiamonds]  @ 0x001bf35c
void MicroWheel::yesBuyEggWithDiamonds()
{
    TODO_PORT();
}

// PORT: -[MicroWheel noBuyEggWithDiamonds]  @ 0x001bf508
void MicroWheel::noBuyEggWithDiamonds()
{
    TODO_PORT();
}

// PORT: -[MicroWheel yesBuyMoreDiamonds]  @ 0x001bf5d0
void MicroWheel::yesBuyMoreDiamonds()
{
    TODO_PORT();
}

// PORT: -[MicroWheel noBuyMoreDiamonds]  @ 0x001bf6e4
void MicroWheel::noBuyMoreDiamonds()
{
    TODO_PORT();
}

// PORT: -[MicroWheel prepareForReSpin]  @ 0x001bf7ac
void MicroWheel::prepareForReSpin()
{
    TODO_PORT();
}

// PORT: -[MicroWheel reSpinReady]
// PORT-AUTO: tools/codegen/transpile.py (review)
void MicroWheel::reSpinReady()
{
  this->unschedule("reSpinReady");
  this->startSpin();
  return;
}

// PORT: -[MicroWheel chargeEgg]  @ 0x001bfa78
void MicroWheel::chargeEgg()
{
    TODO_PORT();
}

// PORT: -[MicroWheel barsCloseButtonPressed]  @ 0x001bfb30
void MicroWheel::barsCloseButtonPressed()
{
    TODO_PORT();
}

// PORT: -[MicroWheel startSpin]  @ 0x001bfc40
void MicroWheel::startSpin()
{
    TODO_PORT();
}

// PORT: -[MicroWheel stopSpin]  @ 0x001bfddc
void MicroWheel::stopSpin()
{
    TODO_PORT();
}

// PORT: -[MicroWheel showReward]  @ 0x001c0228
void MicroWheel::showReward()
{
    TODO_PORT();
}

// PORT: -[MicroWheel finish]  @ 0x001c0570
void MicroWheel::finish()
{
    TODO_PORT();
}

// PORT: -[MicroWheel generateSpinRewards]  @ 0x001c0818
void MicroWheel::generateSpinRewards()
{
    TODO_PORT();
}

// PORT: -[MicroWheel chooseReward]
// PORT-AUTO: tools/codegen/transpile.py (review)
ax::ValueVector MicroWheel::chooseReward()
{
  auto IVar1 = (_rewardTable)->getReward();
  return IVar1;
}

// PORT: -[MicroWheel highestQualityRewardIndexFrom:]  @ 0x001c08e4
int MicroWheel::highestQualityRewardIndexFrom(ax::Object* from0)
{
    TODO_PORT(); return {};
}

// PORT: -[MicroWheel removeSpinner]  @ 0x001c0a10
void MicroWheel::removeSpinner()
{
    TODO_PORT();
}

// PORT: -[MicroWheel barsWantToBuyDiamonds]  @ 0x001c0a44
void MicroWheel::barsWantToBuyDiamonds()
{
    TODO_PORT();
}

// PORT: -[MicroWheel barsWantToBuyGold]  @ 0x001c0b04
void MicroWheel::barsWantToBuyGold()
{
    TODO_PORT();
}

// PORT: -[MicroWheel barsWantToBuyGoldenEgg]  @ 0x001c0bc4
void MicroWheel::barsWantToBuyGoldenEgg()
{
    TODO_PORT();
}

// PORT: -[MicroWheel barsWantToBuySilverEgg]  @ 0x001c0c84
void MicroWheel::barsWantToBuySilverEgg()
{
    TODO_PORT();
}

// PORT: -[MicroWheel allowStopSpin]  @ 0x001c0d44
void MicroWheel::allowStopSpin()
{
    TODO_PORT();
}

// PORT: -[MicroWheel repositionScrollingTexture]  @ 0x001c0da0
void MicroWheel::repositionScrollingTexture()
{
    TODO_PORT();
}

// PORT: -[MicroWheel loadPromptWithText:andYesSelector:andNoSelector:]  @ 0x001c0e7c
void MicroWheel::loadPromptWithTextAndYesSelectorAndNoSelector(const std::string& text0, SEL_NAME selector1, SEL_NAME selector2)
{
    TODO_PORT();
}

// PORT: -[MicroWheel levelForMonster:]
// PORT-AUTO: tools/codegen/transpile.py (review)
int MicroWheel::levelForMonster(const ax::ValueVector& monster0)
{
  return _levelToUse;
}

// PORT: -[MicroWheel growthForMonster:]
// PORT-AUTO: tools/codegen/transpile.py (review)
int MicroWheel::growthForMonster(const ax::ValueVector& monster0)
{
  return _growthRateToUse;
}

// PORT: -[MicroWheel exitScene]  @ 0x001c0fa4
void MicroWheel::exitScene()
{
    TODO_PORT();
}

// PORT: -[MicroWheel ccTouchesEnded:withEvent:]  @ 0x001c1058
void MicroWheel::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[MicroWheel showDialogForCurrentShoppingTutorialStage]  @ 0x001c1478
void MicroWheel::showDialogForCurrentShoppingTutorialStage()
{
    TODO_PORT();
}

// PORT: -[MicroWheel showShoppingArrowAt:]  @ 0x001c18b8
void MicroWheel::showShoppingArrowAt(const ax::Vec2& at0)
{
    TODO_PORT();
}

// PORT: -[MicroWheel killShoppingArrow]  @ 0x001c1c18
void MicroWheel::killShoppingArrow()
{
    TODO_PORT();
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
