#include "game/StarterScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[StarterScene initWithName:]  @ 0x001df608
bool StarterScene::initWithName(const std::string& name0)
{
    TODO_PORT(); return {};
}

// PORT: -[StarterScene load]  @ 0x001df72c
void StarterScene::load()
{
    TODO_PORT();
}

// PORT: -[StarterScene loadBackIcons]  @ 0x001df840
void StarterScene::loadBackIcons()
{
    TODO_PORT();
}

// PORT: -[StarterScene repositionScrollingTexture]  @ 0x001df9a4
void StarterScene::repositionScrollingTexture()
{
    TODO_PORT();
}

// PORT: -[StarterScene spawnMonster]  @ 0x001dfa80
void StarterScene::spawnMonster()
{
    TODO_PORT();
}

// PORT: -[StarterScene jumpSound]
// PORT-AUTO: tools/codegen/transpile.py (review)
void StarterScene::jumpSound()
{
  auto IVar1 = (&mm::Audio::shared());
  (IVar1)->playEffect(std::string("JumpSound.wav"));
  return;
}

// PORT: -[StarterScene spawnSunburst]  @ 0x001dfff4
void StarterScene::spawnSunburst()
{
    TODO_PORT();
}

// PORT: -[StarterScene spawnCongratulations]  @ 0x001e01d0
void StarterScene::spawnCongratulations()
{
    TODO_PORT();
}

// PORT: -[StarterScene voodoo:]  @ 0x001e0418
void StarterScene::voodoo(ax::Object* voodoo0)
{
    TODO_PORT();
}

// PORT: -[StarterScene spawnMenu]  @ 0x001e04d0
void StarterScene::spawnMenu()
{
    TODO_PORT();
}

// PORT: -[StarterScene continuePressed]
// PORT-AUTO: tools/codegen/transpile.py (review)
void StarterScene::continuePressed()
{
  auto IVar1 = ax::Director::getInstance();
  (IVar1)->popScene();
  return;
}

// PORT: +[StarterScene sceneWithName:]  @ 0x001df588
ax::Scene* StarterScene::sceneWithName(const std::string& name0)
{
    TODO_PORT(); return nullptr;
}

}  // namespace mm
