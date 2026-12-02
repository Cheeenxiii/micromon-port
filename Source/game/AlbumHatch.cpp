#include "game/AlbumHatch.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[AlbumHatch initWithMonsterData:andSentToParty:andAlbum:]  @ 0x000663a0
bool AlbumHatch::initWithMonsterDataAndSentToPartyAndAlbum(const ax::ValueMap& data0, bool party1, ax::Object* album2)
{
    TODO_PORT(); return {};
}

// PORT: -[AlbumHatch allowQuit]
// PORT-AUTO: tools/codegen/transpile.py (review)
void AlbumHatch::allowQuit()
{
  this->unschedule("allowQuit");
  _canQuit = 1;
  return;
}

// PORT: -[AlbumHatch ccTouchesEnded:withEvent:]  @ 0x00066f00
void AlbumHatch::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

}  // namespace mm
