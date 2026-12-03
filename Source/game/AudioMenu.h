#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class AudioMenu : public ax::Layer
{
public:
    AudioMenu()           = default;
    ~AudioMenu() override = default;

    bool init() override;                                // -[AudioMenu init]
    void loadBackground();                               // -[AudioMenu loadBackground]
    void loadBackgroundIcons();                          // -[AudioMenu loadBackgroundIcons]
    void loadBars();                                     // -[AudioMenu loadBars]
    void loadMenu();                                     // -[AudioMenu loadMenu]
    void bgmButtonPressed(const std::string& pressed0);  // -[AudioMenu bgmButtonPressed:]
    void seButtonPressed(ax::Object* pressed0);          // -[AudioMenu seButtonPressed:]
    void repositionScrollingTexture();                   // -[AudioMenu repositionScrollingTexture]
    void barsCloseButtonPressed();                       // -[AudioMenu barsCloseButtonPressed]
    static ax::Scene* scene();                           // +[AudioMenu scene]

protected:
    ax::ValueVector _bgmList{};              // 0xec
    ax::ValueVector _seList{};               // 0xf0
    ax::Sprite* _background{nullptr};        // 0xf4
    ax::Sprite* _scrollingTexture{nullptr};  // 0xf8
    ShoppingBars* _bars{nullptr};            // 0xfc
};
}  // namespace mm
