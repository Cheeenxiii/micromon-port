#include "game/BalanceInterface.h"

#include "game/Game.h"

using namespace ax;

namespace mm
{
// PORT: -[BalanceInterface initWithAxis:]  @ 0x000e5320
bool BalanceInterface::initWithAxis(const std::string& axis0)
{
    if (!Node::init())
        return false;
    _deathTimer = 0;
    _deathArea  = false;
    _axis       = axis0;
    if (_axis == "Horizontal")
    {
        loadHorizontalBG();
        loadHorizontalArrow();
    }
    else if (_axis == "Vertical")
    {
        loadVerticalBG();
        loadVerticalArrow();
    }
    return true;
}

// PORT: -[BalanceInterface updateAxisWithAxis:]  @ 0x000e5410
void BalanceInterface::updateAxisWithAxis(const std::string& axis0)
{
    _axis = axis0;
    if (_axis == "Horizontal")
    {
        loadHorizontalBG();
        loadHorizontalArrow();
    }
    else if (_axis == "Vertical")
    {
        loadVerticalBG();
        loadVerticalArrow();
    }
}

// PORT: -[BalanceInterface loadHorizontalBG]  @ 0x000e54ac
void BalanceInterface::loadHorizontalBG()
{
    if (_bg && getChildren().contains(_bg))
    {
        removeChild(_bg, true);
        _bg = nullptr;
    }
    _bg = Sprite::create("BalanceBar.png");
    _bg->setPosition(Vec2(winSize().width * 0.5f, 290.0f));
    addChild(_bg, 0);
}

// PORT: -[BalanceInterface loadVerticalBG]  @ 0x000e55b8
void BalanceInterface::loadVerticalBG()
{
    if (_bg && getChildren().contains(_bg))
    {
        removeChild(_bg, true);
        _bg = nullptr;
    }
    _bg = Sprite::create("BalanceBGVertical.png");
    _bg->setPosition(Vec2(winSize().width + -30.0f, 160.0f));
    addChild(_bg, 0);
}

// PORT: -[BalanceInterface loadHorizontalArrow]  @ 0x000e56cc
void BalanceInterface::loadHorizontalArrow()
{
    if (_bg && _arrow && _bg->getChildren().contains(_arrow))
    {
        _arrow->removeChild(_face, true);
        _bg->removeChild(_arrow, true);
        _arrow = nullptr;
        _face  = nullptr;
    }
    _arrow = Sprite::create("BalanceArrow.png");
    _arrow->setPosition(Vec2(_bg->getContentSize().width * 0.5f, _arrow->getContentSize().height * -0.5f));
    _bg->addChild(_arrow, 0);

    _face = Sprite::create("BalanceSmile.png");
    _face->setPosition(Vec2(_arrow->getContentSize().width * 0.5f, -5.0f - _face->getContentSize().height * 0.5f));
    _arrow->addChild(_face, 0);
}

// PORT: -[BalanceInterface loadVerticalArrow]  @ 0x000e58e4
void BalanceInterface::loadVerticalArrow()
{
    if (_bg && _arrow && _bg->getChildren().contains(_arrow))
    {
        _arrow->removeChild(_face, true);
        _bg->removeChild(_arrow, true);
        _arrow = nullptr;
        _face  = nullptr;
    }
    _arrow = Sprite::create("BalanceArrow.png");
    _arrow->setRotation(90.0f);
    _arrow->setPosition(Vec2(-_arrow->getContentSize().width, _bg->getContentSize().height * 0.5f));
    _bg->addChild(_arrow, 0);

    _face = Sprite::create("BalanceSmile.png");
    // The face is positioned with the arrow's height and its own width, as in the original.
    _face->setPosition(Vec2(_arrow->getContentSize().height * 0.5f, -5.0f - _face->getContentSize().width * 0.5f));
    _face->setRotation(-90.0f);
    _arrow->addChild(_face, 0);
}

// PORT: -[BalanceInterface updateArrowWithAcceleration:]  @ 0x000e5b24
void BalanceInterface::updateArrowWithAcceleration(float acceleration0)
{
    if (_arrow)
        _arrow->stopAllActions();
    if (_axis == "Horizontal")
    {
        Size bgSize = _bg ? _bg->getContentSize() : Size::ZERO;
        float x     = bgSize.width * 0.5f - bgSize.width * 0.5f * acceleration0;
        Vec2 pos    = _arrow ? _arrow->getPosition() : Vec2::ZERO;
        if (_arrow)
            _arrow->runAction(MoveTo::create(0.9f, Vec2(x, pos.y)));
    }
    else if (_axis == "Vertical")
    {
        Vec2 pos    = _arrow ? _arrow->getPosition() : Vec2::ZERO;
        Size bgSize = _bg ? _bg->getContentSize() : Size::ZERO;
        float y     = bgSize.height * 0.5f + bgSize.height * 0.5f * acceleration0;
        if (_arrow)
            _arrow->runAction(MoveTo::create(1.1f, Vec2(pos.x, y)));
    }
}

// PORT: -[BalanceInterface loadDirectionMenuWithDirections:]  @ 0x000e5d78
void BalanceInterface::loadDirectionMenuWithDirections(const std::string& directions0)
{
    if (_arrow)
        _arrow->setVisible(false);
    if (_bg)
        _bg->setVisible(false);

    auto menu       = Menu::create();
    auto directions = split(directions0, ",");
    auto has = [&](const char* d) { return std::find(directions.begin(), directions.end(), d) != directions.end(); };
    auto callback = [this](ax::Object* sender) { directionOptionChosen(sender); };

    auto addItem = [&](const char* normal, const char* selected, Vec2 move, int tag, float rotation) {
        auto item = MenuItemImage::create(normal, selected, callback);
        item->setPosition(Vec2(240.0f, 160.0f));
        item->runAction(MoveBy::create(0.25f, move));
        setItemImagesOpacity(item, 200);
        item->setTag(tag);
        if (rotation != 0.0f)
            item->setRotation(rotation);
        menu->addChild(item);
    };

    if (has("8"))
        addItem("BalanceDirectionUp1.png", "BalanceDirectionUp2.png", Vec2(0, 100), 8, 0);
    if (has("2"))
        addItem("BalanceDirectionUp1.png", "BalanceDirectionUp2.png", Vec2(0, -100), 2, 180);
    if (has("6"))
        addItem("BalanceDirectionRight1.png", "BalanceDirectionRight2.png", Vec2(100, 0), 6, 0);
    if (has("4"))
        addItem("BalanceDirectionRight1.png", "BalanceDirectionRight2.png", Vec2(-100, 0), 4, 180);

    menu->setPosition(Vec2::ZERO);
    addChild(menu, 2);
    menu->setTag(10);
}

// PORT: -[BalanceInterface directionOptionChosen:]  @ 0x000e6264
void BalanceInterface::directionOptionChosen(ax::Object* sender0)
{
    std::string chosen = "ERROR";
    switch (static_cast<Node*>(sender0)->getTag())
    {
    case 2:
        chosen = "down";
        break;
    case 4:
        chosen = "left";
        break;
    case 6:
        chosen = "right";
        break;
    case 8:
        chosen = "up";
        break;
    }
    if (_arrow)
        _arrow->setVisible(true);
    if (_bg)
        _bg->setVisible(true);
    removeChildByTag(10, true);
    if (auto game = dynamic_cast<Game*>(getParent()))
        game->balanceDirectionChosen(chosen);
}

// PORT: -[BalanceInterface getLoseStatus]  @ 0x000e6348
int BalanceInterface::getLoseStatus()
{
    if (_axis == "Horizontal")
    {
        if (_arrow && _arrow->getPositionX() > 250.0f)
            return 1;
        if (!_arrow)
            return 0;
        if (_arrow->getPositionX() < 0.0f)
            return 2;
    }
    else
    {
        if (_arrow && _arrow->getPositionY() > 250.0f)
            return -1;
        if (!_arrow)
            return 0;
        if (_arrow->getPositionY() < 0.0f)
            return -2;
    }
    return 0;
}

// PORT: -[BalanceInterface getLoseStatusFromDeathArea]  @ 0x000e6448
int BalanceInterface::getLoseStatusFromDeathArea()
{
    int status = 0;
    bool dead  = true;
    if (_axis == "Horizontal")
    {
        float x = _arrow ? _arrow->getPositionX() : 0.0f;
        if (x > 164.0f)
            status = 1;
        else if (x >= 80.0f)
            dead = false;
        else
            status = 2;
    }
    else
    {
        float y = _arrow ? _arrow->getPositionY() : 0.0f;
        if (y > 162.0f)
            status = -1;
        else if (y >= 82.0f)
            dead = false;
        else
            status = -2;
    }

    if (!dead)
    {
        if (_face)
            _face->setTexture(Sprite::create("BalanceSmile.png")->getTexture());
        if (_deathArea)
        {
            _deathArea  = false;
            _deathTimer = 0;
        }
        return 0;
    }

    if (_face)
        _face->setTexture(Sprite::create("BalanceSad.png")->getTexture());
    if (!_deathArea)
    {
        _deathArea  = true;
        _deathTimer = 0;
    }
    // The timer grows by a fixed step per call; the loss only counts once it passes 1.1.
    // The step and the limit are doubles in the original, which decides on which call the limit is passed.
    _deathTimer = static_cast<float>(static_cast<double>(_deathTimer) + 0.01);
    if (static_cast<double>(_deathTimer) < 1.1)
        status = 0;
    return status;
}

}  // namespace mm
