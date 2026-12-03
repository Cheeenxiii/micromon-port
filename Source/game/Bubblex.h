#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Bubblex : public ax::Layer
{
public:
    Bubblex()           = default;
    ~Bubblex() override = default;

    bool initWithTypeOnNode(const std::string& type0, ax::Node* node1);  // -[Bubblex initWithType:onNode:]
    ax::Node* getNode();                                                 // -[Bubblex getNode]
    void loadTextures();                                                 // -[Bubblex loadTextures]
    void loadSprite();                                                   // -[Bubblex loadSprite]
    void updateSprite();                                                 // -[Bubblex updateSprite]
    ax::Sprite* getSprite();                                             // -[Bubblex getSprite]
    float timer() const { return _timer; }                               // PORT: -[Bubblex timer] (generated)
    void setTimer(float v) { _timer = v; }                               // PORT: -[Bubblex setTimer:] (generated)
    std::string& type() { return _type; }                                // PORT: -[Bubblex type] (generated)
    const std::string& type() const { return _type; }
    void setType(const std::string& v) { _type = v; }  // PORT: -[Bubblex setType:] (generated)
    std::string& eventName() { return _eventName; }    // PORT: -[Bubblex eventName] (generated)
    const std::string& eventName() const { return _eventName; }
    void setEventName(const std::string& v) { _eventName = v; }  // PORT: -[Bubblex setEventName:] (generated)

protected:
    std::string _type{};                     // 0xec
    ax::Sprite* _sprite{nullptr};            // 0xf0
    ax::Vector<ax::Texture2D*> _textures{};  // 0xf4
    int _spriteIndex{};                      // 0xf8
    float _timer{};                          // 0xfc
    ax::Node* _node{nullptr};                // 0x100 (not retained, as in the original)
    float _spriteTimer{};                    // 0x104
    std::string _eventName{};                // 0x108
};
}  // namespace mm
