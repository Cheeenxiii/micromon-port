#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROScrollBar : public ax::Node
{
public:
    PROScrollBar()           = default;
    ~PROScrollBar() override = default;

    bool initWithBackgroundBarAndListHeight(const std::string& background0,
                                            const std::string& bar1,
                                            int height2);   // -[PROScrollBar initWithBackground:bar:andListHeight:]
    void loadBackgroundWithFile(const std::string& file0);  // -[PROScrollBar loadBackgroundWithFile:]
    void loadSpriteWithFile(const std::string& file0);      // -[PROScrollBar loadSpriteWithFile:]
    void refreshWithListY(int y0);                          // -[PROScrollBar refreshWithListY:]

protected:
    ax::Sprite* _background{nullptr};  // 0xe8
    ax::Sprite* _bar{nullptr};         // 0xec
    int _listHeight{};                 // 0xf0
};
}  // namespace mm
