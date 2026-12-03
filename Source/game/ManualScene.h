#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class ManualScene : public ax::Layer
{
public:
    ManualScene()           = default;
    ~ManualScene() override = default;

    bool init() override;                        // -[ManualScene init]
    void loadBackground();                       // -[ManualScene loadBackground]
    void loadBackgroundIcons();                  // -[ManualScene loadBackgroundIcons]
    void loadBars();                             // -[ManualScene loadBars]
    void loadMenuOfType(int type0);              // -[ManualScene loadMenuOfType:]
    void loadSlide(int slide0);                  // -[ManualScene loadSlide:]
    void repositionScrollingTexture();           // -[ManualScene repositionScrollingTexture]
    void manualMenuButtonPressed(int pressed0);  // -[ManualScene manualMenuButtonPressed:]
    void destroyMenu();                          // -[ManualScene destroyMenu]
    void destroySlide();                         // -[ManualScene destroySlide]
    void barsCloseButtonPressed();               // -[ManualScene barsCloseButtonPressed]
    static ax::Scene* scene();                   // +[ManualScene scene]

protected:
    ax::Sprite* _background{nullptr};        // 0xec
    ax::Sprite* _scrollingTexture{nullptr};  // 0xf0
    ManualMenu* _menu{nullptr};              // 0xf4
    ShoppingBars* _bars{nullptr};            // 0xf8
    ax::Sprite* _slide{nullptr};             // 0xfc
    int _lastMenuType{};                     // 0x100
    bool _usingIPad{};                       // 0x104
};
}  // namespace mm
