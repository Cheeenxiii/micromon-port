#include "game/PROBattleScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

// PROBattleScene methods: Skills (split by tools/codegen/split_class.py)

namespace mm
{
// PORT: -[PROBattleScene applyTerrainElementOnMonster:]  @ 0x000f682c
void PROBattleScene::applyTerrainElementOnMonster(const ax::ValueVector& monster0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene executeSkillNamed:from:]  @ 0x000f6a28
void PROBattleScene::executeSkillNamedFrom(ax::Object* named0, ax::Object* from1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene executeSkillNamed:from:withPrecalculatedData:]  @ 0x000f6c60
void PROBattleScene::executeSkillNamedFromWithPrecalculatedData(ax::Object* named0, ax::Object* from1, const ax::ValueMap& data2)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene interpretSkill]  @ 0x000f98f8
void PROBattleScene::interpretSkill()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene interpretSkillFrom:to:called:]  @ 0x000f9994
void PROBattleScene::interpretSkillFromToCalled(ax::Object* from0, ax::Object* to1, ax::Object* called2)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene interpretSkillFrom:to:called:withPrecalculatedData:]  @ 0x000f99b8
void PROBattleScene::interpretSkillFromToCalledWithPrecalculatedData(ax::Object* from0, ax::Object* to1, ax::Object* called2, const ax::ValueMap& data3)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene interpretStatusEffectsForMonster:]  @ 0x000ff7f8
void PROBattleScene::interpretStatusEffectsForMonster(const ax::ValueVector& monster0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene interpretStatusEffectsForMonster:withPrecalculatedData:]  @ 0x000ff810
void PROBattleScene::interpretStatusEffectsForMonsterWithPrecalculatedData(const ax::ValueVector& monster0, const ax::ValueMap& data1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene sendDamageTo:withValue:]  @ 0x00102250
void PROBattleScene::sendDamageToWithValue(ax::Object* to0, int value1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene shakeInterface]  @ 0x001026e8
void PROBattleScene::shakeInterface()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene spawnTextAt:withString:withColor:andSize:]  @ 0x001028a0
void PROBattleScene::spawnTextAtWithStringWithColorAndSize(const ax::Vec2& at0, const std::string& string1, const ax::Color3B& color2, float size3)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene updateBuffers]  @ 0x0010410c
void PROBattleScene::updateBuffers()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene checkSpeedBuffers]  @ 0x00104250
void PROBattleScene::checkSpeedBuffers()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene getDamageModifierForSourceElement:againstTargetElement:]  @ 0x00105e8c
float PROBattleScene::getDamageModifierForSourceElementAgainstTargetElement(const std::string& element0, const std::string& element1)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene getDamageTakenWithAttackerData:skillData:andDefenderData:]  @ 0x00105f50
int PROBattleScene::getDamageTakenWithAttackerDataSkillDataAndDefenderData(const ax::ValueMap& data0, const ax::ValueMap& data1, const ax::ValueMap& data2)
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene backHasRetributionBuffer]  @ 0x001090d8
bool PROBattleScene::backHasRetributionBuffer()
{
    TODO_PORT(); return {};
}

// PORT: -[PROBattleScene setBuffer:forMonster:withValue:]  @ 0x0010bb14
void PROBattleScene::setBufferForMonsterWithValue(ax::Object* buffer0, const ax::ValueVector& monster1, int value2)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene setBufferFromMultiplayerHost:forMonster:withValue:]  @ 0x0010bd34
void PROBattleScene::setBufferFromMultiplayerHostForMonsterWithValue(ax::Object* host0, const ax::ValueVector& monster1, int value2)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene playMissAnimationOnMonster:]  @ 0x0010c028
void PROBattleScene::playMissAnimationOnMonster(const ax::ValueVector& monster0)
{
    TODO_PORT();
}

}  // namespace mm
