#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class CapturePositioner : public ax::Layer
{
public:
    CapturePositioner()           = default;
    ~CapturePositioner() override = default;

    bool init() override;       // -[CapturePositioner init]
    void loadMenu();            // -[CapturePositioner loadMenu]
    void rightButtonPressed();  // -[CapturePositioner rightButtonPressed]
    void leftButtonPressed();   // -[CapturePositioner leftButtonPressed]
    void loadMonster();         // -[CapturePositioner loadMonster]
    void updateMainLabel();     // -[CapturePositioner updateMainLabel]
    void ccTouchesBeganWithEvent(const std::vector<ax::Touch*>& began0,
                                 ax::Event* event1);  // -[CapturePositioner ccTouchesBegan:withEvent:]
    void ccTouchesMovedWithEvent(const std::vector<ax::Touch*>& moved0,
                                 ax::Event* event1);  // -[CapturePositioner ccTouchesMoved:withEvent:]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[CapturePositioner ccTouchesEnded:withEvent:]
    static ax::Scene* scene();                        // +[CapturePositioner scene]

protected:
    ax::Sprite* _dexSprite{nullptr};      // 0xec
    bool _touching{};                     // 0xf0
    ax::Vec2 _pickPosition{};             // 0xf4
    ax::Vec2 _spriteOriginalPosition{};   // 0xfc
    int _monsterIndex{};                  // 0x104
    ax::ValueVector _monsterNames{};      // 0x108
    PROBattleMonster* _monster{nullptr};  // 0x10c
    ax::Sprite* _monsterSprite{nullptr};  // 0x110
    ax::Label* _mainLabel{nullptr};       // 0x114
};
}  // namespace mm
