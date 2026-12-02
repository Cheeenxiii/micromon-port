#include "game/AlbumMenu.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[AlbumMenu initWithAlbum:]  @ 0x00019d38
bool AlbumMenu::initWithAlbum(ax::Object* album0)
{
    TODO_PORT(); return {};
}

// PORT: -[AlbumMenu loadWithMonsters:]  @ 0x0001a5dc
void AlbumMenu::loadWithMonsters(const ax::ValueVector& monsters0)
{
    TODO_PORT();
}

// PORT: -[AlbumMenu loadInitialItems]  @ 0x0001a6b8
void AlbumMenu::loadInitialItems()
{
    TODO_PORT();
}

// PORT: -[AlbumMenu ccTouchesBegan:withEvent:]  @ 0x0001b1e0
void AlbumMenu::ccTouchesBeganWithEvent(ax::Object* began0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[AlbumMenu ccTouchesMoved:withEvent:]  @ 0x0001b8c0
void AlbumMenu::ccTouchesMovedWithEvent(ax::Object* moved0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[AlbumMenu ccTouchesEnded:withEvent:]  @ 0x0001ba78
void AlbumMenu::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1)
{
    TODO_PORT();
}

// PORT: -[AlbumMenu minIndexToDisplay]  @ 0x0001bf60
int AlbumMenu::minIndexToDisplay()
{
    TODO_PORT(); return {};
}

// PORT: -[AlbumMenu updateAcceleration]  @ 0x0001bff8
void AlbumMenu::updateAcceleration()
{
    TODO_PORT();
}

// PORT: -[AlbumMenu updateStability]  @ 0x0001c440
void AlbumMenu::updateStability()
{
    TODO_PORT();
}

// PORT: -[AlbumMenu updateItemView]  @ 0x0001ca10
void AlbumMenu::updateItemView()
{
    TODO_PORT();
}

// PORT: -[AlbumMenu queryXPosition]  @ 0x0001defc
void AlbumMenu::queryXPosition()
{
    TODO_PORT();
}

// PORT: -[AlbumMenu buyButtonPressed:]
// PORT-AUTO: tools/codegen/transpile.py (review)
void AlbumMenu::buyButtonPressed(ax::Object* pressed0)
{
  return;
}

// PORT: -[AlbumMenu purchasedMicromonNamed:]  @ 0x0001dfc4
void AlbumMenu::purchasedMicromonNamed(ax::Object* named0)
{
    TODO_PORT();
}

// PORT: -[AlbumMenu enable]
// PORT-AUTO: tools/codegen/transpile.py (review)
void AlbumMenu::enable()
{
  _enabled = 1;
  _mayTriggerButton = 0;
  return;
}

// PORT: -[AlbumMenu disable]
// PORT-AUTO: tools/codegen/transpile.py (review)
void AlbumMenu::disable()
{
  _enabled = 0;
  _mayTriggerButton = 0;
  return;
}

}  // namespace mm
