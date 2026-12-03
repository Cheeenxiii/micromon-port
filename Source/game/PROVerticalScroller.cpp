#include "game/PROVerticalScroller.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PROVerticalScroller init]  @ 0x00147c40
bool PROVerticalScroller::init()
{
    if (!ax::Layer::init())
        return false;
    _usingIPad = GameData::sharedData()->ipad();
    return true;
}

// PORT: -[PROVerticalScroller loadGraphicsWithBar:andButton:andCursor:]  @ 0x00147cac
void PROVerticalScroller::loadGraphicsWithBarAndButtonAndCursor(const std::string& bar0,
                                                                const std::string& button1,
                                                                const std::string& cursor2)
{
    cleanGraphics();
    drawBarWithFile(bar0);
    drawCursorWithFile(cursor2);
    drawMenuWithFile(button1);
}

// PORT: -[PROVerticalScroller loadDataWithHeight:andElements:andIndex:]  @ 0x00147d08
void PROVerticalScroller::loadDataWithHeightAndElementsAndIndex(float height0, int elements1, int index2)
{
    _index    = index2;
    _elements = elements1;
    _step     = height0 / static_cast<float>(elements1 - 1);
    resizeCursor();
    positionCursor();
}

// PORT: -[PROVerticalScroller drawBarWithFile:]  @ 0x00147d78
void PROVerticalScroller::drawBarWithFile(const std::string& file0)
{
    _bar = Sprite::create(file0);
    _bar->setPosition(Vec2::ZERO);
    addChild(_bar, 0);
}

// PORT: -[PROVerticalScroller drawCursorWithFile:]  @ 0x00147de8
void PROVerticalScroller::drawCursorWithFile(const std::string& file0)
{
    _cursor = Sprite::create(file0);
    _cursor->setPosition(Vec2::ZERO);
    _cursor->setAnchorPoint(Vec2(0.5f, 1.0f));
    _bar->addChild(_cursor, 1);
}

// PORT: -[PROVerticalScroller drawMenuWithFile:]  @ 0x00147e7c
void PROVerticalScroller::drawMenuWithFile(const std::string& file0)
{
    _menu = Menu::create();
    _menu->setPosition(Vec2::ZERO);
    _bar->addChild(_menu, 2);

    const float inset  = _usingIPad ? 50.0f : 25.0f;
    const Size barSize = _bar ? _bar->getContentSize() : Size::ZERO;

    auto up = MenuItemImage::create(nsformat("%@1.png", file0), nsformat("%@2.png", file0),
                                    [this](ax::Object* sender) { buttonPressed(sender); });
    up->setTag(0);
    up->setPosition(Vec2(barSize.width * 0.5f, barSize.height - inset));
    up->setAnchorPoint(Vec2(0.5f, 0.5f));
    _menu->addChild(up, 0);

    // The down arrow is the same image turned upside down.
    auto down = MenuItemImage::create(nsformat("%@1.png", file0), nsformat("%@2.png", file0),
                                      [this](ax::Object* sender) { buttonPressed(sender); });
    down->setTag(1);
    down->setPosition(Vec2(barSize.width * 0.5f, inset - down->getContentSize().height));
    down->setAnchorPoint(Vec2(0.5f, 1.0f));
    down->setRotation(180.0f);
    _menu->addChild(down, 0);
}

// PORT: -[PROVerticalScroller buttonPressed:]  @ 0x0014818c
void PROVerticalScroller::buttonPressed(ax::Object* pressed0)
{
    const int tag = static_cast<ax::Node*>(pressed0)->getTag();
    if (tag == 0)
    {
        if (_index < 1)
            return;
        _index -= 1;
    }
    else if (tag == 1)
    {
        if (_index >= _elements - 1)
            return;
        _index += 1;
    }
    else
        return;
    positionCursor();
    Audio::shared().playEffect("UI Cursor.wav");

    // The owner is either the scroller's parent or its grandparent, depending on the screen.
    ax::Node* parent      = getParent();
    ax::Node* grandparent = parent ? parent->getParent() : nullptr;
    const bool up         = tag == 0;
    if (auto* list = dynamic_cast<HatcheryList*>(parent))
        up ? list->upButton() : list->downButton();
    else if (auto* viewer = dynamic_cast<AgoraItemViewer*>(parent))
        up ? viewer->upButton() : viewer->downButton();
    else if (auto* selector = dynamic_cast<PROBattleItemSelector*>(grandparent))
        up ? selector->upButton() : selector->downButton();
    else if (auto* post = dynamic_cast<PROBattlePostScreen*>(grandparent))
        up ? post->upButton() : post->downButton();
    else if (auto* linker = dynamic_cast<MLinkerDatabase*>(parent))
        up ? linker->upButton() : linker->downButton();
    // The original also forwards to a grandparent InitialMicromonSelection, which has no such method.
}

// PORT: -[PROVerticalScroller resizeCursor]  @ 0x00148504
void PROVerticalScroller::resizeCursor() {}

// PORT: -[PROVerticalScroller positionCursor]  @ 0x00148508
void PROVerticalScroller::positionCursor()
{
    const Size barSize = _bar ? _bar->getContentSize() : Size::ZERO;
    const float top    = _usingIPad ? 70.0f : 35.0f;
    _cursor->setPosition(Vec2(barSize.width * 0.5f, (barSize.height - top) - _step * static_cast<float>(_index)));
}

// PORT: -[PROVerticalScroller cleanGraphics]  @ 0x001485fc
void PROVerticalScroller::cleanGraphics()
{
    if (_menu)
    {
        _menu->removeAllChildrenWithCleanup(true);
        _menu->removeFromParentAndCleanup(true);
        _menu = nullptr;
    }
    if (_bar)
    {
        _bar->removeFromParentAndCleanup(true);
        _bar = nullptr;
    }
    if (_cursor)
    {
        _cursor->removeFromParentAndCleanup(true);
        _cursor = nullptr;
    }
}

// PORT: -[PROVerticalScroller activate]  @ 0x00148690
void PROVerticalScroller::activate()
{
    GameData::sharedData()->setMenuToEnabledValue(_menu, true);
}

// PORT: -[PROVerticalScroller deactivate]  @ 0x001486d8
void PROVerticalScroller::deactivate()
{
    GameData::sharedData()->setMenuToEnabledValue(_menu, false);
}

}  // namespace mm
