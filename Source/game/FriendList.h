#pragma once

#include "core/Compat.h"
#include "core/GameKit.h"
#include "game/Forward.h"

namespace mm
{
class FriendList : public ax::Layer
{
public:
    FriendList()           = default;
    ~FriendList() override = default;

    bool init() override;                                         // -[FriendList init]
    void spawnDot();                                              // -[FriendList spawnDot]
    void killNode(ax::Node* node0);                               // -[FriendList killNode:]
    void onExit() override;                                       // -[FriendList onExit]
    void loadBackIcons();                                         // -[FriendList loadBackIcons]
    void repositionScrollingTexture();                            // -[FriendList repositionScrollingTexture]
    void start();                                                 // -[FriendList start]
    void loadBackground();                                        // -[FriendList loadBackground]
    void loadStatusLabel();                                       // -[FriendList loadStatusLabel]
    void loadMenu();                                              // -[FriendList loadMenu]
    void loadBars();                                              // -[FriendList loadBars]
    void loadArrowMenu();                                         // -[FriendList loadArrowMenu]
    void refreshArrows();                                         // -[FriendList refreshArrows]
    void leftArrowPressed();                                      // -[FriendList leftArrowPressed]
    void rightArrowPressed();                                     // -[FriendList rightArrowPressed]
    void friendsLoaded(const std::vector<std::string>& loaded0);  // -[FriendList friendsLoaded:]
    void scoresLoaded(const ax::ValueVector& loaded0);            // -[FriendList scoresLoaded:]
    void battlesLoaded(const ax::ValueVector& loaded0);           // -[FriendList battlesLoaded:]
    void victoriesLoaded(const ax::ValueVector& loaded0);         // -[FriendList victoriesLoaded:]
    void challengeButtonPressedForPlayerAtIndex(int index0);  // -[FriendList challengeButtonPressedForPlayerAtIndex:]
    void friendSlotPressed(ax::Node* pressed0);               // -[FriendList friendSlotPressed:]
    void barsCloseButtonPressed();                            // -[FriendList barsCloseButtonPressed]
    static ax::Scene* scene();                                // +[FriendList scene]

protected:
    // The tail of scoresLoaded:, battlesLoaded: and victoriesLoaded: once all three lists have arrived.
    void showFriendsWhenAllLoaded();

    ax::Sprite* _statusBar{nullptr};                      // 0xec
    ax::Label* _statusLabel{nullptr};                     // 0xf0
    std::vector<std::string> _loadedFriendIDs{};          // 0xf4
    std::vector<gamekit::Player> _loadedFriendObjects{};  // 0xf8
    ax::ValueVector _loadedFriendScores{};                // 0xfc
    ax::ValueVector _loadedFriendBattles{};               // 0x100
    ax::ValueVector _loadedFriendVictories{};             // 0x104
    int _firstIndex{};                                    // 0x108
    int _lastIndex{};                                     // 0x10c
    ax::Node* _menu{nullptr};                             // 0x110
    ax::MenuItemImage* _leftArrow{nullptr};               // 0x114
    ax::MenuItemImage* _rightArrow{nullptr};              // 0x118
    ShoppingBars* _bars{nullptr};                         // 0x11c
    ax::Sprite* _table{nullptr};                          // 0x120
    ax::Sprite* _scrollingTexture{nullptr};               // 0x124
    bool _exiting{};                                      // 0x128
};
}  // namespace mm
