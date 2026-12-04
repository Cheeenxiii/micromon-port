#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MLinkerProfileChanger : public ax::Layer
{
public:
    MLinkerProfileChanger()           = default;
    ~MLinkerProfileChanger() override = default;

    bool initWithModeWithBackgroundPosition(
        int mode0,
        const ax::Vec2& position1);                 // -[MLinkerProfileChanger initWithMode:withBackgroundPosition:]
    void loadBackgroundAt(const ax::Vec2& at0);     // -[MLinkerProfileChanger loadBackgroundAt:]
    void loadCharacters();                          // -[MLinkerProfileChanger loadCharacters]
    void loadArrowsMenu();                          // -[MLinkerProfileChanger loadArrowsMenu]
    void arrowButtonPressed(ax::Object* pressed0);  // -[MLinkerProfileChanger arrowButtonPressed:]
    void refreshView();                             // -[MLinkerProfileChanger refreshView]
    void refreshPreviews();                         // -[MLinkerProfileChanger refreshPreviews]
    void refreshDescription();                      // -[MLinkerProfileChanger refreshDescription]
    std::string fileNameForCharacter(const std::string& character0);  // -[MLinkerProfileChanger fileNameForCharacter:]
    std::vector<std::string> descriptionForCharacter(
        const std::string& character0);  // -[MLinkerProfileChanger descriptionForCharacter:]
    ax::Label* labelWithTextAtAndSizeAndColorAndAnchor(
        const std::string& text0,
        const ax::Vec2& at1,
        float size2,
        const ax::Color3B& color3,
        const ax::Vec2& anchor4);  // -[MLinkerProfileChanger labelWithText:at:andSize:andColor:andAnchor:]

protected:
    int _mode{};                                // 0xec
    ax::Sprite* _background{nullptr};           // 0xf0
    ax::ValueVector _characters{};              // 0xf4
    int _index{};                               // 0xf8
    ax::Menu* _arrowsMenu{nullptr};             // 0xfc
    ax::Vector<ax::Node*> _characterSprites{};  // 0x100
    ax::Vector<ax::Node*> _someSprites{};       // 0x104
    bool _usingIPad{};                          // 0x108
};
}  // namespace mm
