#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class DataScreen : public ax::Layer
{
public:
    DataScreen()           = default;
    ~DataScreen() override = default;

    bool init() override;       // -[DataScreen init]
    void shouldCallSupport();   // -[DataScreen shouldCallSupport]
    void onEnter() override;    // -[DataScreen onEnter]
    void loadBG();              // -[DataScreen loadBG]
    void loadButtons();         // -[DataScreen loadButtons]
    void newGameWarning();      // -[DataScreen newGameWarning]
    void newGame();             // -[DataScreen newGame]
    void yesNew();              // -[DataScreen yesNew]
    void noNew();               // -[DataScreen noNew]
    void loadGame();            // -[DataScreen loadGame]
    static ax::Scene* scene();  // +[DataScreen scene]

protected:
    ax::Sprite* _dialog{nullptr};         // 0xec
    ax::Menu* _menu{nullptr};             // 0xf0
    ax::Sprite* _newGameDialog{nullptr};  // 0xf4
    ax::Menu* _newGameMenu{nullptr};      // 0xf8
    bool _callSupport{};                  // 0xfc
};
}  // namespace mm
