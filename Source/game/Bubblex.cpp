#include "game/Bubblex.h"

using namespace ax;

namespace mm
{
// PORT: -[Bubblex initWithType:onNode:]  @ 0x001abb40
bool Bubblex::initWithTypeOnNode(const std::string& type0, ax::Node* node1)
{
    if (!Layer::init())
        return false;
    _node        = node1;  // assigned, not retained (as in the original)
    _timer       = 0.0f;
    _type        = lowercase(type0);
    _spriteIndex = 0;
    _spriteTimer = 0.0f;
    loadTextures();
    loadSprite();
    return true;
}

// PORT: -[Bubblex getNode]  @ 0x001abc08
ax::Node* Bubblex::getNode()
{
    return _node;
}

// PORT: -[Bubblex loadTextures]  @ 0x001abc18
void Bubblex::loadTextures()
{
    _textures.clear();
    for (int i = 1; i != 4; ++i)
    {
        auto* s = Sprite::create(nsformat("emo_%@_%d.png", _type, i));
        if (s)  // messaging nil adds nothing useful; Vector cannot hold nullptr
            _textures.pushBack(s->getTexture());
    }
}

// PORT: -[Bubblex loadSprite]  @ 0x001abd08
void Bubblex::loadSprite()
{
    _sprite = Sprite::create(nsformat("emo_%@_1.png", _type));
    if (!_sprite)
        return;
    _sprite->setPosition(Vec2::ZERO);
    addChild(_sprite, 0);
}

// PORT: -[Bubblex updateSprite]  @ 0x001abda0
void Bubblex::updateSprite()
{
    const double t = _spriteTimer + 0.02;
    _spriteTimer   = static_cast<float>(t);
    if (t < 0.15)
        return;
    _spriteTimer = 0.0f;
    int next     = _spriteIndex + 1;
    if (1 < _spriteIndex)
        next = 0;
    _spriteIndex = next;
    if (_sprite && _spriteIndex < static_cast<int>(_textures.size()))
        _sprite->setTexture(_textures.at(_spriteIndex));
}

// PORT: -[Bubblex getSprite]  @ 0x001abe58
ax::Sprite* Bubblex::getSprite()
{
    return _sprite;
}

}  // namespace mm
