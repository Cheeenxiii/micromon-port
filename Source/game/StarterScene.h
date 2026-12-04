#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class StarterScene : public ax::Layer
{
public:
    StarterScene() = default;
    ~StarterScene() override;

    bool initWithName(const std::string& name0);                // -[StarterScene initWithName:]
    void load();                                                // -[StarterScene load]
    void loadBackIcons();                                       // -[StarterScene loadBackIcons]
    void repositionScrollingTexture();                          // -[StarterScene repositionScrollingTexture]
    void spawnMonster();                                        // -[StarterScene spawnMonster]
    void jumpSound();                                           // -[StarterScene jumpSound]
    void spawnSunburst();                                       // -[StarterScene spawnSunburst]
    void spawnCongratulations();                                // -[StarterScene spawnCongratulations]
    void voodoo(ax::Object* voodoo0);                           // -[StarterScene voodoo:]
    void spawnMenu();                                           // -[StarterScene spawnMenu]
    void continuePressed();                                     // -[StarterScene continuePressed]
    static ax::Scene* sceneWithName(const std::string& name0);  // +[StarterScene sceneWithName:]

protected:
    std::string _monsterName{};              // 0xec
    ax::Sprite* _monsterSprite{nullptr};     // 0xf0
    ax::Sprite* _scrollingTexture{nullptr};  // 0xf4
    std::string _savedBGM{};                 // 0xf8
    ax::ValueMap _monsterData{};
};
}  // namespace mm
