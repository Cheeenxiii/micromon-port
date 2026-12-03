#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class DialogCommunicator : public ax::Layer
{
public:
    DialogCommunicator()           = default;
    ~DialogCommunicator() override = default;

    bool init() override;                             // -[DialogCommunicator init]
    void setPortrait(const std::string& portrait0);   // -[DialogCommunicator setPortrait:]
    bool isPortraitValid(const std::string& valid0);  // -[DialogCommunicator isPortraitValid:]
    void createSprite();                              // -[DialogCommunicator createSprite]
    void removeSprite();                              // -[DialogCommunicator removeSprite]

protected:
    std::string _currentPortrait{};              // 0xec
    DialogCommunicatorSprite* _sprite{nullptr};  // 0xf0
    bool _usingIPad{};                           // 0xf4
};
}  // namespace mm
