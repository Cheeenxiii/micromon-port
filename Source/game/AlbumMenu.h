#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class AlbumMenu : public ax::Layer
{
public:
    AlbumMenu()           = default;
    ~AlbumMenu() override = default;

    bool initWithAlbum(ax::Object* album0);                   // -[AlbumMenu initWithAlbum:]
    void loadWithMonsters(const ax::ValueVector& monsters0);  // -[AlbumMenu loadWithMonsters:]
    void loadInitialItems();                                  // -[AlbumMenu loadInitialItems]
    void ccTouchesBeganWithEvent(ax::Object* began0,
                                 const ax::ValueVector& event1);  // -[AlbumMenu ccTouchesBegan:withEvent:]
    void ccTouchesMovedWithEvent(ax::Object* moved0,
                                 const ax::ValueVector& event1);  // -[AlbumMenu ccTouchesMoved:withEvent:]
    void ccTouchesEndedWithEvent(ax::Object* ended0,
                                 const ax::ValueVector& event1);  // -[AlbumMenu ccTouchesEnded:withEvent:]
    int minIndexToDisplay();                                      // -[AlbumMenu minIndexToDisplay]
    void updateAcceleration();                                    // -[AlbumMenu updateAcceleration]
    void updateStability();                                       // -[AlbumMenu updateStability]
    void updateItemView();                                        // -[AlbumMenu updateItemView]
    void queryXPosition();                                        // -[AlbumMenu queryXPosition]
    void buyButtonPressed(ax::Object* pressed0);                  // -[AlbumMenu buyButtonPressed:]
    void purchasedMicromonNamed(ax::Object* named0);              // -[AlbumMenu purchasedMicromonNamed:]
    void enable();                                                // -[AlbumMenu enable]
    void disable();                                               // -[AlbumMenu disable]

protected:
    Album* _album{nullptr};                           // 0xec
    ax::Node* _base{nullptr};                         // 0xf0
    ax::ValueVector _monsters{};                      // 0xf4
    ax::ValueVector _items{};                         // 0xf8
    int _startX{};                                    // 0xfc
    int _originalX{};                                 // 0x100
    float _accelX{};                                  // 0x104
    bool _touching{};                                 // 0x108
    void* /*UITouch*/ _currentTouch{};                // 0x10c
    float _queriedXPosition{};                        // 0x110
    bool _movable{};                                  // 0x114
    bool _enabled{};                                  // 0x115
    ax::Sprite* _pressedSprite{nullptr};              // 0x118
    bool _mayTriggerButton{};                         // 0x11c
    MLinkerDatabaseInfoDialog* _infoDialog{nullptr};  // 0x120
    bool _usingIPad{};                                // 0x124
    ax::ValueMap _exceptions{};                       // 0x128
};
}  // namespace mm
