#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MLinkerData : public ax::Layer
{
public:
    MLinkerData()           = default;
    ~MLinkerData() override = default;

    bool init() override;         // -[MLinkerData init]
    void onEnter() override;      // -[MLinkerData onEnter]
    void loadBackground();        // -[MLinkerData loadBackground]
    void loadMenu();              // -[MLinkerData loadMenu]
    void loadNoDataMenu();        // -[MLinkerData loadNoDataMenu]
    void loadExistingDataMenu();  // -[MLinkerData loadExistingDataMenu]
    void noDataButtonPressed();   // -[MLinkerData noDataButtonPressed]
    void loadButtonPressed();     // -[MLinkerData loadButtonPressed]
    void saveButtonPressed();     // -[MLinkerData saveButtonPressed]
    void newButtonPressed();      // -[MLinkerData newButtonPressed]
    void yesOverwrite();          // -[MLinkerData yesOverwrite]
    void noOverwrite();           // -[MLinkerData noOverwrite]
    bool onOverwriteMode();       // -[MLinkerData onOverwriteMode]
    void exitOverwriteMode();     // -[MLinkerData exitOverwriteMode]
    void yesLoad();               // -[MLinkerData yesLoad]
    void noLoad();                // -[MLinkerData noLoad]
    bool onLoadMode();            // -[MLinkerData onLoadMode]
    void exitLoadMode();          // -[MLinkerData exitLoadMode]
    void yesNew();                // -[MLinkerData yesNew]
    void noNew();                 // -[MLinkerData noNew]
    bool onNewMode();             // -[MLinkerData onNewMode]
    void exitNewMode();           // -[MLinkerData exitNewMode]

protected:
    ax::Sprite* _background{nullptr};   // 0xec
    ax::Sprite* _noDataFound{nullptr};  // 0xf0
    bool _overwriteMode{};              // 0xf4
    bool _loadMode{};                   // 0xf5
    bool _newMode{};                    // 0xf6
    bool _usingIPad{};                  // 0xf7
};
}  // namespace mm
