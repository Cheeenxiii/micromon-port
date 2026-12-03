#include "stubs/GCHelper.h"

using namespace ax;

namespace mm
{
// STUB (online feature): -[GCHelper isGameCenterAvailable]
bool GCHelper::isGameCenterAvailable()
{
    return {};
}

// STUB (online feature): -[GCHelper init]
bool GCHelper::init()
{
    return {};
}

// STUB (online feature): -[GCHelper authenticationChanged]
void GCHelper::authenticationChanged() {}

// STUB (online feature): -[GCHelper lookupPlayers]
void GCHelper::lookupPlayers() {}

// STUB (online feature): -[GCHelper authenticateLocalUser]
void GCHelper::authenticateLocalUser() {}

// STUB (online feature): -[GCHelper findMatchWithMinPlayers:maxPlayers:viewController:delegate:]
void GCHelper::findMatchWithMinPlayersMaxPlayersViewControllerDelegate(int players0,
                                                                       int players1,
                                                                       ax::Object* controller2,
                                                                       ax::Object* delegate3)
{}

// STUB (online feature): -[GCHelper matchmakerViewControllerWasCancelled:]
void GCHelper::matchmakerViewControllerWasCancelled(ax::Object* cancelled0) {}

// STUB (online feature): -[GCHelper matchmakerViewController:didFailWithError:]
void GCHelper::matchmakerViewControllerDidFailWithError(ax::Object* controller0, ax::Object* error1) {}

// STUB (online feature): -[GCHelper matchmakerViewController:didFindMatch:]
void GCHelper::matchmakerViewControllerDidFindMatch(ax::Object* controller0, ax::Object* match1) {}

// STUB (online feature): -[GCHelper match:didReceiveData:fromPlayer:]
void GCHelper::matchDidReceiveDataFromPlayer(ax::Object* match0, const ax::ValueMap& data1, ax::Object* player2) {}

// STUB (online feature): -[GCHelper match:player:didChangeState:]
void GCHelper::matchPlayerDidChangeState(ax::Object* match0, ax::Object* player1, int state2) {}

// STUB (online feature): -[GCHelper match:connectionWithPlayerFailed:withError:]
void GCHelper::matchConnectionWithPlayerFailedWithError(ax::Object* match0, ax::Object* failed1, ax::Object* error2) {}

// STUB (online feature): -[GCHelper match:didFailWithError:]
void GCHelper::matchDidFailWithError(ax::Object* match0, ax::Object* error1) {}

// STUB (online feature): +[GCHelper sharedInstance]
GCHelper* GCHelper::sharedInstance()
{
    return nullptr;
}

}  // namespace mm
