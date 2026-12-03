#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MicroWheelFever : public ax::Layer
{
public:
    MicroWheelFever()           = default;
    ~MicroWheelFever() override = default;

    bool init() override;          // -[MicroWheelFever init]
    void onEnter() override;       // -[MicroWheelFever onEnter]
    void loadBase();               // -[MicroWheelFever loadBase]
    void loadArrowAndFace();       // -[MicroWheelFever loadArrowAndFace]
    void refreshFaceSprite();      // -[MicroWheelFever refreshFaceSprite]
    void animateFiredUpFace();     // -[MicroWheelFever animateFiredUpFace]
    void increaseFever();          // -[MicroWheelFever increaseFever]
    void emptyFever();             // -[MicroWheelFever emptyFever]
    std::string faceSpriteFile();  // -[MicroWheelFever faceSpriteFile]
    int getFeverLevel();           // -[MicroWheelFever getFeverLevel]

protected:
    ax::Sprite* _base{nullptr};     // 0xec
    ax::Sprite* _arrow{nullptr};    // 0xf0
    ax::Sprite* _face{nullptr};     // 0xf4
    int _feverLevel{};              // 0xf8
    int _firedUpFaceFrameIndex{};   // 0xfc
    bool _usingIPad{};              // 0x100
    ax::Node* _arrowBase{nullptr};  // 0x104
};
}  // namespace mm
