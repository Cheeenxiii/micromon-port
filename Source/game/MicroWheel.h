#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MicroWheel : public ax::Layer
{
public:
    MicroWheel() = default;
    ~MicroWheel() override;  // -[MicroWheel dealloc]

    bool initWithEggType(int type0);  // -[MicroWheel initWithEggType:]
    void updateTrainerTimers();       // -[MicroWheel updateTrainerTimers]
    void onEnter() override;          // -[MicroWheel onEnter]
    void onExit() override;           // -[MicroWheel onExit]
    void loadBackground();            // -[MicroWheel loadBackground]
    void loadBackIcons();             // -[MicroWheel loadBackIcons]
    void loadHeaderAndBottom();       // -[MicroWheel loadHeaderAndBottom]
    void loadPhone();                 // -[MicroWheel loadPhone]
    void loadJackpot();               // -[MicroWheel loadJackpot]
    void loadFever();                 // -[MicroWheel loadFever]
    void loadButton();                // -[MicroWheel loadButton]
    void loadBars();                  // -[MicroWheel loadBars]
    void showFinishDialogWithMicromonAndSentToStorage(
        const std::string& micromon0,
        bool storage1);             // -[MicroWheel showFinishDialogWithMicromon:andSentToStorage:]
    void buttonPressed();           // -[MicroWheel buttonPressed]
    void attemptToReSpin();         // -[MicroWheel attemptToReSpin]
    void yesBuyEggWithDiamonds();   // -[MicroWheel yesBuyEggWithDiamonds]
    void noBuyEggWithDiamonds();    // -[MicroWheel noBuyEggWithDiamonds]
    void yesBuyMoreDiamonds();      // -[MicroWheel yesBuyMoreDiamonds]
    void noBuyMoreDiamonds();       // -[MicroWheel noBuyMoreDiamonds]
    void prepareForReSpin();        // -[MicroWheel prepareForReSpin]
    void reSpinReady();             // -[MicroWheel reSpinReady]
    void chargeEgg();               // -[MicroWheel chargeEgg]
    void barsCloseButtonPressed();  // -[MicroWheel barsCloseButtonPressed]
    void startSpin();               // -[MicroWheel startSpin]
    void stopSpin();                // -[MicroWheel stopSpin]
    void showReward();              // -[MicroWheel showReward]
    void finish();                  // -[MicroWheel finish]
    void generateSpinRewards();     // -[MicroWheel generateSpinRewards]
    std::string chooseReward();     // -[MicroWheel chooseReward]
    int highestQualityRewardIndexFrom(const ax::ValueVector& from0);  // -[MicroWheel highestQualityRewardIndexFrom:]
    void removeSpinner();                                             // -[MicroWheel removeSpinner]
    void barsWantToBuyDiamonds();                                     // -[MicroWheel barsWantToBuyDiamonds]
    void barsWantToBuyGold();                                         // -[MicroWheel barsWantToBuyGold]
    void barsWantToBuyGoldenEgg();                                    // -[MicroWheel barsWantToBuyGoldenEgg]
    void barsWantToBuySilverEgg();                                    // -[MicroWheel barsWantToBuySilverEgg]
    void allowStopSpin();                                             // -[MicroWheel allowStopSpin]
    void repositionScrollingTexture();                                // -[MicroWheel repositionScrollingTexture]
    void loadPromptWithTextAndYesSelectorAndNoSelector(
        const std::string& text0,
        std::function<void()> yes1,
        std::function<void()> no2);                    // -[MicroWheel loadPromptWithText:andYesSelector:andNoSelector:]
    int levelForMonster(const std::string& monster0);  // -[MicroWheel levelForMonster:]
    int growthForMonster(const std::string& monster0);  // -[MicroWheel growthForMonster:]
    void exitScene();                                   // -[MicroWheel exitScene]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);   // -[MicroWheel ccTouchesEnded:withEvent:]
    void showDialogForCurrentShoppingTutorialStage();  // -[MicroWheel showDialogForCurrentShoppingTutorialStage]
    void showShoppingArrowAt(const ax::Vec2& at0);     // -[MicroWheel showShoppingArrowAt:]
    void killShoppingArrow();                          // -[MicroWheel killShoppingArrow]
    static ax::Scene* sceneWithEggType(int type0);     // +[MicroWheel sceneWithEggType:]

protected:
    int _type{};                                   // 0xec
    ax::Sprite* _background{nullptr};              // 0xf0
    ax::Sprite* _scrollingTexture{nullptr};        // 0xf4
    ax::Sprite* _phone{nullptr};                   // 0xf8
    ax::Sprite* _blackBase{nullptr};               // 0xfc
    MicroWheelJackpot* _jackpot{nullptr};          // 0x100
    MicroWheelFever* _fever{nullptr};              // 0x104
    MicroWheelSpinner* _spinner{nullptr};          // 0x108
    MicroWheelRewarder* _rewarder{nullptr};        // 0x10c
    ax::MenuItemImage* _button{nullptr};           // 0x110
    bool _spinning{};                              // 0x114
    bool _showingReward{};                         // 0x115
    ax::ValueVector _duplicatedSpinRewards{};      // 0x118
    ax::ValueVector _uniqueSpinRewards{};          // 0x11c
    ax::Sprite* _finishDialog{nullptr};            // 0x120
    MicroWheelBars* _bars{nullptr};                // 0x124
    bool _spinnedOnce{};                           // 0x128
    MicroWheelPrompt* _prompt{nullptr};            // 0x12c
    MicroWheelRewardTable* _rewardTable{nullptr};  // 0x130
    int _growthRateToUse{};                        // 0x134
    int _levelToUse{};                             // 0x138
    bool _sentToStorage{};                         // 0x13c
    ax::ValueMap _rewardedMonsterData{};           // 0x140
    DialogManager* _dialogManager{nullptr};        // 0x144
    bool _enteredOnce{};                           // 0x148
    bool _usingIPad{};                             // 0x149
    RotatingWheelText* _rotator{nullptr};          // 0x14c
};
}  // namespace mm
