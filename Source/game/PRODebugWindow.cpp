#include "game/PRODebugWindow.h"

#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[PRODebugWindow init]  @ 0x001128f0
bool PRODebugWindow::init()
{
    if (!ax::Node::init())
        return false;
    _currentTurn = "Back";
    loadBackground();
    loadLabels();
    return true;
}

// PORT: -[PRODebugWindow loadBackground]  @ 0x00112960
void PRODebugWindow::loadBackground()
{
    _background        = Sprite::create("PRODebugBG.png");
    const Size content = _background->getContentSize();
    // Hangs from the top edge of the screen, 35 points down.
    _background->setPosition(Vec2(content.width * 0.5f, 320.0f - content.height * 0.5f - 35.0f));
    _background->setOpacity(0x6e);
    addChild(_background, 0);
}

// PORT: -[PRODebugWindow loadLabels]  @ 0x00112a6c
void PRODebugWindow::loadLabels()
{
    _currentTurnLabel = Label::createWithSystemFont(nsformat("Current Turn: %@", _currentTurn), "Arial", 15.0f);
    _currentTurnLabel->setAnchorPoint(Vec2(0.0f, 0.5f));
    _currentTurnLabel->setPosition(Vec2(5.0f, _background->getContentSize().height - 10.0f));
    _background->addChild(_currentTurnLabel, 0);
}

// PORT: -[PRODebugWindow refresh]  @ 0x00112b84
void PRODebugWindow::refresh()
{
    _currentTurnLabel->setString(nsformat("Current Turn: %@", _currentTurn));
}

}  // namespace mm
