#include "game/WalkSmokeEmitter.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[WalkSmokeEmitter init]  @ 0x000e3320
bool WalkSmokeEmitter::init()
{
    if (!ax::Node::init())
        return false;
    loadCache();
    return true;
}

// PORT: -[WalkSmokeEmitter loadCache]  @ 0x000e3364
void WalkSmokeEmitter::loadCache()
{
    _batchNode = SpriteBatchNode::create("WalkSmoke.png");
    _batchNode->setPosition(Vec2::ZERO);
    addChild(_batchNode, 0);
}

// PORT: -[WalkSmokeEmitter spawn]  @ 0x000e33e0
void WalkSmokeEmitter::spawn()
{
    // 5 to 14 puffs around the feet, each growing and fading out at its own speed.
    const int count = static_cast<int>(arc4random() % 10 + 5);
    for (int i = 0; i < count; ++i)
    {
        // The puff's rect is the batch node's content size, which a batch node never sets (in cocos2d 1.x
        // as in Axmol): the rect is empty, so the original's puffs draw nothing.
        const Size size = _batchNode ? _batchNode->getContentSize() : Size::ZERO;
        auto* puff  = Sprite::createWithTexture(_batchNode->getTexture(), Rect(0.0f, 0.0f, size.width, size.height));
        const int x = static_cast<int>(arc4random() % 20) - 10;
        const int y = static_cast<int>(arc4random() % 5) - 5;
        puff->setPosition(Vec2(static_cast<float>(x), static_cast<float>(y)));
        puff->setScale(static_cast<float>((arc4random() % 10 + 1) * 0.1));
        const double growTime  = (arc4random() % 15) * 0.1 + 0.6;
        const double growScale = (arc4random() % 7 + 1) * 0.1;
        puff->runAction(ScaleBy::create(static_cast<float>(growTime), static_cast<float>(growScale)));
        const double fadeTime = (arc4random() % 7) * 0.1 + 0.4;
        puff->runAction(Sequence::create(FadeOut::create(static_cast<float>(fadeTime)),
                                         CallFuncN::create([this](Node* n) { killSprite(n); }), nullptr));
        _batchNode->addChild(puff, 0);
    }
}

// PORT: -[WalkSmokeEmitter killSprite:]  @ 0x000e3708
void WalkSmokeEmitter::killSprite(ax::Object* sprite0)
{
    if (auto* node = dynamic_cast<Node*>(sprite0))
        _batchNode->removeChild(node, true);
}

}  // namespace mm
