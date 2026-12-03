#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBattlePostScreen : public ax::Layer
{
public:
    PROBattlePostScreen() = default;
    ~PROBattlePostScreen() override;

    bool initWithMode(const std::string& mode0);              // -[PROBattlePostScreen initWithMode:]
    void onEnter() override;                                  // -[PROBattlePostScreen onEnter]
    void spawnEvolutionBalls();                               // -[PROBattlePostScreen spawnEvolutionBalls]
    void loadBlackScreen();                                   // -[PROBattlePostScreen loadBlackScreen]
    void checkMode();                                         // -[PROBattlePostScreen checkMode]
    void beginNormalMode();                                   // -[PROBattlePostScreen beginNormalMode]
    void skipPressed();                                       // -[PROBattlePostScreen skipPressed]
    void beginCapturedMode();                                 // -[PROBattlePostScreen beginCapturedMode]
    void loadShareButton();                                   // -[PROBattlePostScreen loadShareButton]
    void sharePressed();                                      // -[PROBattlePostScreen sharePressed]
    ax::ValueMap parseURLParams(const std::string& params0);  // -[PROBattlePostScreen parseURLParams:]
    void spawnCyanLine();                                     // -[PROBattlePostScreen spawnCyanLine]
    void startPlayingSound();                                 // -[PROBattlePostScreen startPlayingSound]
    void playSound();                                         // -[PROBattlePostScreen playSound]
    void jumpSound();                                         // -[PROBattlePostScreen jumpSound]
    void stopCyanLines();                                     // -[PROBattlePostScreen stopCyanLines]
    void doTiles(ax::Object* tiles0);                         // -[PROBattlePostScreen doTiles:]
    void loadMicromonSlots();                                 // -[PROBattlePostScreen loadMicromonSlots]
    void finishExperienceMode();                              // -[PROBattlePostScreen finishExperienceMode]
    void startLevelUpMode();                                  // -[PROBattlePostScreen startLevelUpMode]
    void finishLevelUpMode();                                 // -[PROBattlePostScreen finishLevelUpMode]
    void startSkillsMode();                                   // -[PROBattlePostScreen startSkillsMode]
    void displaySkillDialogs();                               // -[PROBattlePostScreen displaySkillDialogs]
    ax::Label* labelWithTextAtAndSizeAndColorAndAnchor(
        const std::string& text0,
        const ax::Vec2& at1,
        float size2,
        const ax::Color3B& color3,
        const ax::Vec2& anchor4);   // -[PROBattlePostScreen labelWithText:at:andSize:andColor:andAnchor:]
    bool someoneLevelledUp();       // -[PROBattlePostScreen someoneLevelledUp]
    void checkForSkillsUnlocked();  // -[PROBattlePostScreen checkForSkillsUnlocked]
    bool skillsUnlocked();          // -[PROBattlePostScreen skillsUnlocked]
    bool isSkillOfTypeActive(const std::string& active0);  // -[PROBattlePostScreen isSkillOfTypeActive:]
    void allowSkipSkills();                                // -[PROBattlePostScreen allowSkipSkills]
    void goToMap();                                        // -[PROBattlePostScreen goToMap]
    int nextToEvolve();                                    // -[PROBattlePostScreen nextToEvolve]
    void evolveMicromon(int micromon0);                    // -[PROBattlePostScreen evolveMicromon:]
    void finishOneEvolution();                             // -[PROBattlePostScreen finishOneEvolution]
    void removeSlots();                                    // -[PROBattlePostScreen removeSlots]
    void loadEvolutionBackground();                        // -[PROBattlePostScreen loadEvolutionBackground]
    ax::ValueMap evolutionMonsterDataForMonster(
        const ax::ValueMap& monster0);  // -[PROBattlePostScreen evolutionMonsterDataForMonster:]
    void showLoot();                    // -[PROBattlePostScreen showLoot]
    void loadContinueButton();          // -[PROBattlePostScreen loadContinueButton]
    void continueButtonPressed();       // -[PROBattlePostScreen continueButtonPressed]
    ax::Sprite* itemSlotForItemWithAmount(const std::string& item0,
                                          int amount1);  // -[PROBattlePostScreen itemSlotForItem:withAmount:]
    void loadScroller();                                 // -[PROBattlePostScreen loadScroller]
    int numberOfScrollerSteps();                         // -[PROBattlePostScreen numberOfScrollerSteps]
    void upButton();                                     // -[PROBattlePostScreen upButton]
    void downButton();                                   // -[PROBattlePostScreen downButton]
    void refresLootSlots();                              // -[PROBattlePostScreen refresLootSlots]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[PROBattlePostScreen ccTouchesEnded:withEvent:]
    void finishCaptureMode();                         // -[PROBattlePostScreen finishCaptureMode]
    void loadNameSelector();                          // -[PROBattlePostScreen loadNameSelector]
    void nameChosen(const std::string& chosen0);      // -[PROBattlePostScreen nameChosen:]
    void popScene();                                  // -[PROBattlePostScreen popScene]
    void flash();                                     // -[PROBattlePostScreen flash]
    void killSprite(ax::Node* sprite0);               // -[PROBattlePostScreen killSprite:]
    void loadCaptureBackground();                     // -[PROBattlePostScreen loadCaptureBackground]
    void loadCaptureBackIcons();                      // -[PROBattlePostScreen loadCaptureBackIcons]
    void repositionScrollingTexture();                // -[PROBattlePostScreen repositionScrollingTexture]
    void dialogBoxWithTextWithColorizedString(
        const std::string& text0,
        const std::string& string1);  // -[PROBattlePostScreen dialogBoxWithText:withColorizedString:]
    void dialogBoxWithTextWithColorizedStringsTo(
        const std::string& text0,
        const ax::ValueVector& strings1,
        const ax::Color3B& to2);                // -[PROBattlePostScreen dialogBoxWithText:withColorizedStrings:to:]
    void startFireworks();                      // -[PROBattlePostScreen startFireworks]
    void spawnFirework();                       // -[PROBattlePostScreen spawnFirework]
    void fireWorkExplosionFor(ax::Node* for0);  // -[PROBattlePostScreen fireWorkExplosionFor:]
    void stopFireworks();                       // -[PROBattlePostScreen stopFireworks]
    void killNode(ax::Node* node0);             // -[PROBattlePostScreen killNode:]
    void killPixel();                           // -[PROBattlePostScreen killPixel]
    void killStream();                          // -[PROBattlePostScreen killStream]
    std::string& mode() { return _mode; }       // PORT: -[PROBattlePostScreen mode] (generated)
    const std::string& mode() const { return _mode; }
    void setMode(const std::string& v) { _mode = v; }        // PORT: -[PROBattlePostScreen setMode:] (generated)
    std::string& animationMode() { return _animationMode; }  // PORT: -[PROBattlePostScreen animationMode] (generated)
    const std::string& animationMode() const { return _animationMode; }
    void setAnimationMode(const std::string& v)
    {
        _animationMode = v;
    }  // PORT: -[PROBattlePostScreen setAnimationMode:] (generated)

protected:
    std::string _mode{};                                    // 0xec
    std::string _animationMode{};                           // 0xf0
    ax::Vector<ax::Sprite*> _slots;                         // 0xf4, one panel per party member
    ax::Vector<ax::Node*> _statLevelUpLabels;               // 0xf8, the "+n" labels floating up on the level-up panels
    std::vector<int> _statLevelUpTargets;                   // where each of those labels ends up (y)
    std::vector<std::vector<std::string>> _skillsUnlocked;  // 0xfc, per party member: skills learnt at the new levels
    ax::Vector<ax::Sprite*> _itemSlots;                     // 0x100
    bool _allowSkipSkill{};                                 // 0x104
    ax::Sprite* _evolutionBackground{nullptr};              // 0x108
    PROBattleMonster* _oldMonster{nullptr};                 // 0x10c
    PROBattleMonster* _newMonster{nullptr};                 // 0x110
    ax::ValueMap _evolvedData{};                            // the evolved monster's data, which _newMonster points to
    bool _someoneIsEvolving{};                              // 0x114
    ax::Sprite* _evolutionDialog{nullptr};                  // 0x118
    ax::Sprite* _upArrow{nullptr};                          // 0x11c
    ax::Sprite* _downArrow{nullptr};                        // 0x120
    ax::Sprite* _lootBox{nullptr};                          // 0x124
    int _amountOfLoot{};                                    // 0x128
    PROVerticalScroller* _scroller{nullptr};                // 0x12c
    ax::Sprite* _reportTopBar{nullptr};                     // 0x130
    ax::Sprite* _lootTopBar{nullptr};                       // 0x134
    NameSelection* _nameSelector{nullptr};                  // 0x138
    bool _nicknameChosen{};                                 // 0x13c
    ax::Sprite* _scrollingTexture{nullptr};                 // 0x140
    ax::Sprite* _platform{nullptr};                         // 0x144
    ax::Sprite* _dialogBox{nullptr};                        // 0x148
    ax::SpriteBatchNode* _fireworksBatch{nullptr};          // 0x14c
    std::string _tempOldName{};                             // 0x150
    std::string _tempNewName{};                             // 0x154
    bool _usingIPad{};                                      // 0x158
    ax::Sprite* _pixel{nullptr};                            // 0x15c
    ax::Sprite* _stream{nullptr};                           // 0x160
    bool _theContinueButtonWasPressed{};                    // 0x164
    ax::MenuItemImage* _captureShareButton{nullptr};        // 0x168
    std::string _pictureURLForSharing{};                    // 0x16c
    int _capturedLevel{};                                   // 0x170
    bool _evolved{};                                        // 0x174
    std::string _preevolutionName{};                        // 0x178
    ax::Sprite* _tapScreen{nullptr};                        // 0x17c
    ax::Menu* _skipMenu{nullptr};                           // 0x180
    bool _skipPressedFlag{};                                // 0x184
    PROBattleMonster* _captureMonster{nullptr};             // 0x188
};
}  // namespace mm
