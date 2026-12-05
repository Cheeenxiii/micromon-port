#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class OnlinePostBattle : public ax::Layer
{
public:
    OnlinePostBattle()           = default;
    ~OnlinePostBattle() override = default;

    bool initWithStatus(int status0);  // -[OnlinePostBattle initWithStatus:]
    void onEnter() override;           // -[OnlinePostBattle onEnter]
    void loadBackground();             // -[OnlinePostBattle loadBackground]
    void loadBars();                   // -[OnlinePostBattle loadBars]
    void loadSlots();                  // -[OnlinePostBattle loadSlots]
    void loadParticularMessage();      // -[OnlinePostBattle loadParticularMessage]
    void showWinner();                 // -[OnlinePostBattle showWinner]
    int battlePointRewardForPlayerWithAndOtherWith(
        int with0,
        int with1);             // -[OnlinePostBattle battlePointRewardForPlayerWith:andOtherWith:]
    void startUpdatingSlots();  // -[OnlinePostBattle startUpdatingSlots]
    void updateSlots();         // -[OnlinePostBattle updateSlots]
    void showContinueButton();  // -[OnlinePostBattle showContinueButton]
    ax::Sprite* slotForPlayerWithIDAndIndex(const std::string& id0,
                                            int index1);  // -[OnlinePostBattle slotForPlayerWithID:andIndex:]
    void loadBanner();                                    // -[OnlinePostBattle loadBanner]
    void playBGM();                                       // -[OnlinePostBattle playBGM]
    void loadHeadline();                                  // -[OnlinePostBattle loadHeadline]
    void grantReward();                                   // -[OnlinePostBattle grantReward]
    void allowLeave();                                    // -[OnlinePostBattle allowLeave]
    void ccTouchesEndedWithEvent(ax::Object* ended0,
                                 const ax::ValueVector& event1);  // -[OnlinePostBattle ccTouchesEnded:withEvent:]
    void barsCloseButtonPressed();                                // -[OnlinePostBattle barsCloseButtonPressed]
    void leave();                                                 // -[OnlinePostBattle leave]
    static ax::Scene* sceneWithStatus(int status0);               // +[OnlinePostBattle sceneWithStatus:]

protected:
    int _status{};                 // 0xec
    bool _canLeave{};              // 0xf0
    bool _leaving{};               // 0xf1
    bool _usingIPad{};             // 0xf2
    ShoppingBars* _bars{nullptr};  // 0xf4
    ax::Sprite* _left{nullptr};    // 0xf8
    ax::Sprite* _right{nullptr};   // 0xfc
    int _updatedTimes{};           // 0x100
    // Per player: the value shown now, as three floats (battle points, change, new total).
    float _displayingSlot1[3]{};  // 0x104
    float _displayingSlot2[3]{};  // 0x110
    // Per player: the values to count up to, same three entries.
    int _expectedSlot1[3]{};  // 0x11c
    int _expectedSlot2[3]{};  // 0x128
};
}  // namespace mm
