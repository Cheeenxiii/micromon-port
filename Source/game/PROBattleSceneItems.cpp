#include "game/PROBattleScene.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

// PROBattleScene methods: Items (split by tools/codegen/split_class.py)

namespace mm
{
// PORT: -[PROBattleScene loadCaptureButton]  @ 0x000f4944
void PROBattleScene::loadCaptureButton()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene captureButtonPressed]  @ 0x000f4f30
void PROBattleScene::captureButtonPressed()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene cancelChipsSelector]  @ 0x000f5240
void PROBattleScene::cancelChipsSelector()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene executeItemNamed:from:]  @ 0x000f8b80
void PROBattleScene::executeItemNamedFrom(const std::string& named0, const std::string& from1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene reviveMonsterWithData:]  @ 0x000f9468
void PROBattleScene::reviveMonsterWithData(ax::ValueMap& data0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene resumeAfterRevivingMonster]  @ 0x000f9720
void PROBattleScene::resumeAfterRevivingMonster()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene interpretItemOnMonsterData:called:]  @ 0x000fe710
void PROBattleScene::interpretItemOnMonsterDataCalled(ax::ValueMap& data0, const std::string& called1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene attemptToUseItemFrom:called:]  @ 0x000fed70
void PROBattleScene::attemptToUseItemFromCalled(const std::string& from0, const std::string& called1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene attemptToUseItem]  @ 0x000fede8
void PROBattleScene::attemptToUseItem()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene monsterChosenForItem:]  @ 0x000ff280
void PROBattleScene::monsterChosenForItem(ax::ValueMap& item0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene confirmedPartyWideItemUse:]  @ 0x000ff5a8
void PROBattleScene::confirmedPartyWideItemUse(const std::string& use0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene attemptToCaptureMicromonWithChances:andChipNamed:]  @ 0x0010177c
void PROBattleScene::attemptToCaptureMicromonWithChancesAndChipNamed(float chances0, const std::string& named1)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene captureMonster]  @ 0x00101ae8
void PROBattleScene::captureMonster()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene failToCaptureMonster]  @ 0x00101fc0
void PROBattleScene::failToCaptureMonster()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene storeRevivalItemTempDataWithItem:]  @ 0x00102ab8
void PROBattleScene::storeRevivalItemTempDataWithItem(const std::string& item0)
{
    TODO_PORT();
}

// PORT: -[PROBattleScene getCaptureChancesUsingChipNamed:andElement:]  @ 0x0010748c
float PROBattleScene::getCaptureChancesUsingChipNamedAndElement(const std::string& named0, const std::string& element1)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene reviveCancelled]  @ 0x001074b8
void PROBattleScene::reviveCancelled()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene itemCancelled]  @ 0x0010756c
void PROBattleScene::itemCancelled()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene isRevivalItem:]  @ 0x00107620
bool PROBattleScene::isRevivalItem(const std::string& item0)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene isCaptureItem:]  @ 0x00107750
bool PROBattleScene::isCaptureItem(const std::string& item0)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene chipElementForItem:]  @ 0x00107880
std::string PROBattleScene::chipElementForItem(const std::string& item0)
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene hideInterfaceForCapture]  @ 0x00107da0
void PROBattleScene::hideInterfaceForCapture()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene getBasicCaptureChance]  @ 0x0010a154
float PROBattleScene::getBasicCaptureChance()
{
    TODO_PORT();
    return {};
}

// PORT: -[PROBattleScene disableCaptureButton]  @ 0x0010a224
void PROBattleScene::disableCaptureButton()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene enableCaptureButton]  @ 0x0010a264
void PROBattleScene::enableCaptureButton()
{
    TODO_PORT();
}

// PORT: -[PROBattleScene captureChancesUsingChipOfLevel:]  @ 0x0010b6b8
float PROBattleScene::captureChancesUsingChipOfLevel(int level0)
{
    TODO_PORT();
    return {};
}

}  // namespace mm
