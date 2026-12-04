#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MicroWheelSelection : public ax::Layer
{
public:
    MicroWheelSelection()           = default;
    ~MicroWheelSelection() override = default;

    bool init() override;     // -[MicroWheelSelection init]
    void onEnter() override;  // -[MicroWheelSelection onEnter]
    void loadBackground();    // -[MicroWheelSelection loadBackground]
    void loadBackIcons();     // -[MicroWheelSelection loadBackIcons]
    void loadBars();          // -[MicroWheelSelection loadBars]
    void loadCover();         // -[MicroWheelSelection loadCover]
    void loadSlots();         // -[MicroWheelSelection loadSlots]
    void loadPromptWithTextAndYesSelectorAndNoSelector(
        const std::string& text0,
        std::function<void()> yes1,
        std::function<void()> no2);          // -[MicroWheelSelection loadPromptWithText:andYesSelector:andNoSelector:]
    void goldSlotPressed();                  // -[MicroWheelSelection goldSlotPressed]
    void silverSlotPressed();                // -[MicroWheelSelection silverSlotPressed]
    void getSilverEggsPressed();             // -[MicroWheelSelection getSilverEggsPressed]
    void getGoldenEggsPressed();             // -[MicroWheelSelection getGoldenEggsPressed]
    void barsWantToBuyDiamonds();            // -[MicroWheelSelection barsWantToBuyDiamonds]
    void useSilverEggsPressed();             // -[MicroWheelSelection useSilverEggsPressed]
    void useGoldenEggsPressed();             // -[MicroWheelSelection useGoldenEggsPressed]
    void barsWantToBuySilverEgg();           // -[MicroWheelSelection barsWantToBuySilverEgg]
    void barsWantToBuyGoldenEgg();           // -[MicroWheelSelection barsWantToBuyGoldenEgg]
    void barsCloseButtonPressed();           // -[MicroWheelSelection barsCloseButtonPressed]
    void getMoreDiamondsPromptYesPressed();  // -[MicroWheelSelection getMoreDiamondsPromptYesPressed]
    void getMoreDiamondsPromptNoPressed();   // -[MicroWheelSelection getMoreDiamondsPromptNoPressed]
    void buyGoldenEggsForDiamondsYesPressed();  // -[MicroWheelSelection buyGoldenEggsForDiamondsYesPressed]
    void buyGoldenEggsForDiamondsNoPressed();   // -[MicroWheelSelection buyGoldenEggsForDiamondsNoPressed]
    void buySilverEggsForDiamondsYesPressed();  // -[MicroWheelSelection buySilverEggsForDiamondsYesPressed]
    void buySilverEggsForDiamondsNoPressed();   // -[MicroWheelSelection buySilverEggsForDiamondsNoPressed]
    void repositionScrollingTexture();          // -[MicroWheelSelection repositionScrollingTexture]
    void enableMenu();                          // -[MicroWheelSelection enableMenu]
    void disableMenu();                         // -[MicroWheelSelection disableMenu]
    static ax::Scene* scene();                  // +[MicroWheelSelection scene]

protected:
    ax::Sprite* _scrollingTexture{nullptr};  // 0xec
    MicroWheelBars* _bars{nullptr};          // 0xf0
    ax::Menu* _menu{nullptr};                // 0xf4
    MicroWheelPrompt* _prompt{nullptr};      // 0xf8
    ax::Menu* _slotsMenu{nullptr};           // 0xfc
    bool _usingIPad{};                       // 0x100
};
}  // namespace mm
