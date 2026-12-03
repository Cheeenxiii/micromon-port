#include "game/AudioMenu.h"

using namespace ax;

namespace mm
{
// PORT: -[AudioMenu init]  @ 0x00121300
bool AudioMenu::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// PORT: -[AudioMenu loadBackground]  @ 0x00121470
void AudioMenu::loadBackground()
{
    TODO_PORT();
}

// PORT: -[AudioMenu loadBackgroundIcons]  @ 0x0012150c
void AudioMenu::loadBackgroundIcons()
{
    TODO_PORT();
}

// PORT: -[AudioMenu loadBars]  @ 0x00121704
void AudioMenu::loadBars()
{
    TODO_PORT();
}

// PORT: -[AudioMenu loadMenu]  @ 0x00121798
void AudioMenu::loadMenu()
{
    TODO_PORT();
}

// PORT: -[AudioMenu bgmButtonPressed:]  @ 0x00121aa8
void AudioMenu::bgmButtonPressed(const std::string& pressed0)
{
    TODO_PORT();
}

// PORT: -[AudioMenu seButtonPressed:]  @ 0x00121b1c
void AudioMenu::seButtonPressed(ax::Object* pressed0)
{
    TODO_PORT();
}

// PORT: -[AudioMenu repositionScrollingTexture]  @ 0x00121b90
void AudioMenu::repositionScrollingTexture()
{
    TODO_PORT();
}

// PORT: -[AudioMenu barsCloseButtonPressed]  @ 0x00121c6c
void AudioMenu::barsCloseButtonPressed()
{
    TODO_PORT();
}

// PORT: +[AudioMenu scene]  @ 0x001212b0
ax::Scene* AudioMenu::scene()
{
    TODO_PORT();
    return nullptr;
}

}  // namespace mm
