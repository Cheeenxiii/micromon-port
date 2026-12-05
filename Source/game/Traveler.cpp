#include "game/Traveler.h"

#include "core/ObjC.h"

using namespace ax;

namespace mm
{
// PORT: -[Traveler init]  @ 0x000d945c
bool Traveler::init()
{
    if (!ax::Node::init())
        return false;
    static const char* const names[7] = {"Navia", "Magma", "Thundara", "Aera", "Militia", "Mineralia", "Encounter"};
    Vector<MenuItem*> items;
    for (int i = 0; i < 7; ++i)
    {
        auto* item = MenuItemFont::create(names[i], [this](ax::Object* sender) { buttonPressed(sender); });
        item->setTag(i + 1);
        items.pushBack(item);
    }
    auto* menu = Menu::createWithArray(items);
    menu->alignItemsVertically();
    menu->setPosition(Vec2::ZERO);
    addChild(menu, 0);
    return true;
}

// PORT: -[Traveler buttonPressed:]  @ 0x000d9644
void Traveler::buttonPressed(ax::Object* pressed0)
{
    // The original reads the tag and does nothing with it.
    (void)static_cast<ax::Node*>(pressed0)->getTag();
}

}  // namespace mm
