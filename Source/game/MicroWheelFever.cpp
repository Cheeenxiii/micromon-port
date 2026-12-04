#include "game/MicroWheelFever.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
// PORT: -[MicroWheelFever init]  @ 0x001c26e0
bool MicroWheelFever::init()
{
    if (!Layer::init())
        return false;
    _firedUpFaceFrameIndex = 1;
    _feverLevel            = objc::intValue(at(GameData::sharedData()->playerData(), "WheelFever"));
    _usingIPad             = GameData::sharedData()->ipad();
    loadBase();
    loadArrowAndFace();
    return true;
}

// PORT: -[MicroWheelFever onEnter]  @ 0x001c27d4
void MicroWheelFever::onEnter()
{
    ax::Layer::onEnter();
    return;
}

// PORT: -[MicroWheelFever loadBase]  @ 0x001c2800
void MicroWheelFever::loadBase()
{
    _base = Sprite::create("MicroWheelFeverBase.png");
    _base->setPosition(Vec2(winSize().width - 110.0f, 185.0f));
    addChild(_base, 0);
    // Eight bar segments stacked from the bottom, tagged 1 to 8; the first fever level segments are lit.
    // The per-segment offsets close the gaps between the segment pictures.
    static const float edits[8] = {-1.0f, 0.0f, -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 0.0f};
    float y                     = _usingIPad ? 30.0f : 15.0f;
    for (int i = 1; i <= 8; ++i)
    {
        auto* segment = Sprite::create(nsformat("MicroWheelFever%d.png", i));
        segment->setAnchorPoint(Vec2(0.5f, 0.0f));
        segment->setPosition(Vec2(_usingIPad ? 94.0f : 47.0f, y));
        _base->addChild(segment, 0);
        segment->setTag(i);
        segment->setVisible(i <= _feverLevel);
        double height = segment->getContentSize().height;
        y += ceilf(static_cast<float>(edits[i - 1] + height + (_usingIPad ? 2.0 : 1.0)));
    }
}

// PORT: -[MicroWheelFever loadArrowAndFace]  @ 0x001c2a74
void MicroWheelFever::loadArrowAndFace()
{
    _arrowBase = Node::create();
    _base->addChild(_arrowBase, 10);
    _arrow = Sprite::create("MicroWheelFeverArrow.png");
    _arrow->runAction(RepeatForever::create(
        Sequence::create(ScaleTo::create(0.3f, 1.0f, -1.0f), ScaleTo::create(0.3f, 1.0f, 1.0f), nullptr)));
    if (_feverLevel < 1)
    {
        const int k = _usingIPad ? 2 : 1;
        _arrowBase->setPosition(Vec2(static_cast<float>(k * 85), static_cast<float>(k * 15)));
    }
    else
    {
        // The arrow points at the top of the highest lit segment.
        Node* segment = _base->getChildByTag(_feverLevel);
        float top     = segment ? segment->getPosition().y + segment->getContentSize().height : 0.0f;
        _arrowBase->setPosition(Vec2(_usingIPad ? 170.0f : 85.0f, static_cast<float>(static_cast<int>(top))));
    }
    _arrowBase->addChild(_arrow, 10);
    _face = Sprite::create(faceSpriteFile());
    _face->setPosition(Vec2(_arrow->getPosition().x + (_usingIPad ? 72.0f : 36.0f), _arrow->getPosition().y));
    _arrowBase->addChild(_face, 0);
    refreshFaceSprite();
    if (_feverLevel > 0)
    {
        _face->stopAllActions();
        _face->setScale(1.0f);
        _face->runAction(RepeatForever::create(
            Sequence::create(ScaleTo::create(0.35f, 0.85f), ScaleTo::create(0.35f, 1.0f), nullptr)));
    }
}

// PORT: -[MicroWheelFever refreshFaceSprite]  @ 0x001c2eb0
void MicroWheelFever::refreshFaceSprite()
{
    _face->stopAllActions();
    Texture2D* texture = Director::getInstance()->getTextureCache()->addImage(faceSpriteFile());
    _face->setTexture(texture);
    if (_feverLevel < 8)
        return;
    // Full fever: the face flickers through its three fired-up frames.
    schedule([this](float) { animateFiredUpFace(); }, 0.05f, "animateFiredUpFace");
    _face->stopAllActions();
}

// PORT: -[MicroWheelFever animateFiredUpFace]  @ 0x001c2f84
void MicroWheelFever::animateFiredUpFace()
{
    _firedUpFaceFrameIndex = _firedUpFaceFrameIndex > 2 ? 1 : _firedUpFaceFrameIndex + 1;
    _face->setTexture(Director::getInstance()->getTextureCache()->addImage(
        nsformat("MicroWheelFace5%d.png", _firedUpFaceFrameIndex)));
}

// PORT: -[MicroWheelFever increaseFever]  @ 0x001c3024
void MicroWheelFever::increaseFever()
{
    if (_feverLevel >= 8)
        return;
    _feverLevel++;
    Node* segment = _base->getChildByTag(_feverLevel);
    if (segment)
        segment->setVisible(true);
    refreshFaceSprite();
    float top = segment ? segment->getPosition().y + segment->getContentSize().height : 0.0f;
    _arrowBase->runAction(MoveTo::create(0.15f, Vec2(_usingIPad ? 170.0f : 85.0f, top)));
    GameData::sharedData()->playerData()["WheelFever"] = _feverLevel;
    _face->setScale(1.0f);
    _face->runAction(
        RepeatForever::create(Sequence::create(ScaleTo::create(0.35f, 0.85f), ScaleTo::create(0.35f, 1.0f), nullptr)));
}

// PORT: -[MicroWheelFever emptyFever]  @ 0x001c3288
void MicroWheelFever::emptyFever()
{
    _feverLevel = 0;
    _face->stopAllActions();
    _face->setScale(1.0f);
    // Every child of the base is hidden, the arrow base included, which is shown again right after.
    for (auto* child : _base->getChildren())
        child->setVisible(false);
    _arrowBase->setVisible(true);
    const int k = _usingIPad ? 2 : 1;
    _arrowBase->runAction(MoveTo::create(0.5f, Vec2(static_cast<float>(k * 85), static_cast<float>(k * 15))));
    GameData::sharedData()->playerData()["WheelFever"] = _feverLevel;
    refreshFaceSprite();
    _face->stopAllActions();
    _face->setScale(1.0f);
    unschedule("animateFiredUpFace");
}

// PORT: -[MicroWheelFever faceSpriteFile]  @ 0x001c34f8
std::string MicroWheelFever::faceSpriteFile()
{
    switch (_feverLevel)
    {
    case 0:
    case 1:
        return std::string("MicroWheelFace1.png");
    case 2:
    case 3:
        return std::string("MicroWheelFace2.png");
    case 4:
    case 5:
        return std::string("MicroWheelFace3.png");
    case 6:
    case 7:
        return std::string("MicroWheelFace4.png");
    case 8:
        return std::string("MicroWheelFace51.png");
    default:
        return {};
    }
}

// PORT: -[MicroWheelFever getFeverLevel]  @ 0x001c3558
int MicroWheelFever::getFeverLevel()
{
    return _feverLevel;
}

}  // namespace mm
