#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class CreditsScene : public ax::Layer
{
public:
    CreditsScene()           = default;
    ~CreditsScene() override = default;

    bool init() override;        // -[CreditsScene init]
    void onEnter() override;     // -[CreditsScene onEnter]
    void playMusic();            // -[CreditsScene playMusic]
    void loadConfirmation();     // -[CreditsScene loadConfirmation]
    void thanks();               // -[CreditsScene thanks]
    void allowSave();            // -[CreditsScene allowSave]
    void finish();               // -[CreditsScene finish]
    void confirmationSaveYes();  // -[CreditsScene confirmationSaveYes]
    void confirmationSaveNo();   // -[CreditsScene confirmationSaveNo]
    void ccTouchesEndedWithEvent(ax::Object* ended0,
                                 const ax::ValueVector& event1);  // -[CreditsScene ccTouchesEnded:withEvent:]
    static ax::Scene* scene();                                    // +[CreditsScene scene]

protected:
    bool _thanked{};                             // 0xea
    bool _finished{};                            // 0xeb
    bool _canSave{};                             // 0xec
    bool _showingSaveDialog{};                   // 0xed
    bool _usingIPad{};                           // 0xee
    DialogManager* _dialogManager{nullptr};      // 0xf0
    ConfirmationBox* _confirmationBox{nullptr};  // 0xf4
    ax::Sprite* _words{nullptr};                 // 0xf8
    int _dialogIndex{};                          // 0xfc
};
}  // namespace mm
