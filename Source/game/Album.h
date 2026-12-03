#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Album : public ax::Layer
{
public:
    Album()           = default;
    ~Album() override = default;

    bool init() override;                                     // -[Album init]
    void updateTrainerTimers();                               // -[Album updateTrainerTimers]
    void onEnter() override;                                  // -[Album onEnter]
    void onExit() override;                                   // -[Album onExit]
    void loadBackground();                                    // -[Album loadBackground]
    void loadBackIcons();                                     // -[Album loadBackIcons]
    void loadCategories();                                    // -[Album loadCategories]
    void loadBars();                                          // -[Album loadBars]
    void loadMenu();                                          // -[Album loadMenu]
    void loadComments();                                      // -[Album loadComments]
    void startUpdatingComments();                             // -[Album startUpdatingComments]
    void updateComments();                                    // -[Album updateComments]
    void disable();                                           // -[Album disable]
    void enable();                                            // -[Album enable]
    void categoryButtonPressed(const std::string& pressed0);  // -[Album categoryButtonPressed:]
    void repositionScrollingTexture();                        // -[Album repositionScrollingTexture]
    void showInfoForMicromon(const ax::ValueMap& micromon0);  // -[Album showInfoForMicromon:]
    void closeInfoDialog();                                   // -[Album closeInfoDialog]
    void barsWantToBuyDiamonds();                             // -[Album barsWantToBuyDiamonds]
    void barsWantToBuyGold();                                 // -[Album barsWantToBuyGold]
    void barsCloseButtonPressed();                            // -[Album barsCloseButtonPressed]
    void tryToBuyMicromonNamedWithDiamondPrice(ax::Object* named0,
                                               int price1);  // -[Album tryToBuyMicromonNamed:withDiamondPrice:]
    void loadPromptWithTextAndYesSelectorAndNoSelector(
        const std::string& text0,
        SEL_NAME selector1,
        SEL_NAME selector2);                    // -[Album loadPromptWithText:andYesSelector:andNoSelector:]
    void yesBuySelectedMicromonWithDiamonds();  // -[Album yesBuySelectedMicromonWithDiamonds]
    void noBuySelectedMicromonWithDiamonds();   // -[Album noBuySelectedMicromonWithDiamonds]
    void yesBuyMoreDiamonds();                  // -[Album yesBuyMoreDiamonds]
    void noBuyMoreDiamonds();                   // -[Album noBuyMoreDiamonds]
    void closeHatch();                          // -[Album closeHatch]
    static ax::Scene* scene();                  // +[Album scene]

protected:
    ax::Sprite* _scrollingTexture{nullptr};           // 0xec
    ShoppingBars* _bars{nullptr};                     // 0xf0
    ax::Menu* _categoryMenu{nullptr};                 // 0xf4
    AlbumMenu* _menu{nullptr};                        // 0xf8
    bool _usingIPad{};                                // 0xfc
    int _categoryIndex{};                             // 0x100
    MLinkerDatabaseInfoDialog* _infoDialog{nullptr};  // 0x104
    bool _firstEnter{};                               // 0x108
    MicroWheelPrompt* _prompt{nullptr};               // 0x10c
    std::string _selectedMicromonName{};              // 0x110
    int _selectedMicromonPrice{};                     // 0x114
    AlbumHatch* _hatch{nullptr};                      // 0x118
    ax::ValueVector _comments{};                      // 0x11c
};
}  // namespace mm
