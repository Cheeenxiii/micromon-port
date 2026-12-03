#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

#include <string>
#include <vector>

namespace mm
{
class GradualMessageBox : public ax::Layer
{
public:
    GradualMessageBox()           = default;
    ~GradualMessageBox() override = default;

    // position0 is the dialog position name ("Bottom" / "Top" / "Center").
    bool initAtPositionAndPortraitAndPortraitDirection(
        const std::string& position0,
        const std::string& portrait1,
        const std::string& direction2);  // -[GradualMessageBox initAtPosition:andPortrait:andPortraitDirection:]
    ax::Sprite* getBG();                 // -[GradualMessageBox getBG]
    void onEnter() override;             // -[GradualMessageBox onEnter]
    void loadNameLabel();                // -[GradualMessageBox loadNameLabel]
    // Hides Node::setName(std::string_view) on purpose: this is the game's
    // name-label setter, called as in the original.
    void setName(const std::string& name0);  // -[GradualMessageBox setName:]
    // The original takes an NSString and stores its length.
    void setPreloaded(const std::string& preloaded0);         // -[GradualMessageBox setPreloaded:]
    void createButton();                                      // -[GradualMessageBox createButton]
    void updateButton();                                      // -[GradualMessageBox updateButton]
    void setPaddingForLabelTo(ax::Label* label0, float to1);  // -[GradualMessageBox setPaddingForLabel:to:]
    void generateLabels();                                    // -[GradualMessageBox generateLabels]
    void positionLabels();                                    // -[GradualMessageBox positionLabels]
    void autoComplete();                                      // -[GradualMessageBox autoComplete]
    void write();                                             // -[GradualMessageBox write]
    // The original takes the NSArray of lines (NSStrings) built by DialogManager.
    void setText(const ax::ValueVector& text0);         // -[GradualMessageBox setText:]
    void clearLabels();                                 // -[GradualMessageBox clearLabels]
    void toggleVisible();                               // -[GradualMessageBox toggleVisible]
    void show();                                        // -[GradualMessageBox show]
    void hide();                                        // -[GradualMessageBox hide]
    void changePosition(const std::string& position0);  // -[GradualMessageBox changePosition:]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[GradualMessageBox ccTouchesEnded:withEvent:]
    void loadButton();                                // -[GradualMessageBox loadButton]
    void loadPortrait();                              // -[GradualMessageBox loadPortrait]
    bool isPortraitValid(const std::string& valid0);  // -[GradualMessageBox isPortraitValid:]
    bool active() const { return _active; }           // PORT: -[GradualMessageBox active] (generated)
    void setActive(bool v) { _active = v; }           // PORT: -[GradualMessageBox setActive:] (generated)

protected:
    // Body of ccTouchesEnded after the touch location is known (shared with
    // the desktop keyboard handler).
    void handleTapAt(const ax::Vec2& location);
    template <class T>
    bool grandparentIs();
    ax::Node* grandparent();

    ax::Sprite* _bg{nullptr};              // 0xec
    ax::Sprite* _button{nullptr};          // 0xf0
    ax::Sprite* _portraitSprite{nullptr};  // 0xf4
    int _buttonIndex{};                    // 0xf8
    ax::ValueVector _lines{};              // 0xfc (NSStrings, UTF-8)
    // 0x100, NSMutableArray of NSMutableString. Kept as UTF-16 so lengths and
    // character indices match NSString's length / characterAtIndex:.
    std::vector<std::u16string> _written{};
    std::string _portrait{};           // 0x104
    std::string _portraitDirection{};  // 0x108
    bool _active{};                    // 0x10c
    ax::Label* _nameLabel{nullptr};    // 0x110
    std::string _dialogPos{};          // 0x114
    int _preloaded{};                  // 0x118
    bool _enteredOnce{};               // 0x11c
};
}  // namespace mm
