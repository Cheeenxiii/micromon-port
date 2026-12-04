#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class BackpackItemDescription : public ax::Node
{
public:
    BackpackItemDescription()           = default;
    ~BackpackItemDescription() override = default;

    bool init() override;                                      // -[BackpackItemDescription init]
    void loadBackground();                                     // -[BackpackItemDescription loadBackground]
    void loadLabel();                                          // -[BackpackItemDescription loadLabel]
    void setDescriptionForItem(const std::string& item0);      // -[BackpackItemDescription setDescriptionForItem:]
    void setText(const std::string& text0);                    // -[BackpackItemDescription setText:]
    std::string descriptionForItem(const std::string& item0);  // -[BackpackItemDescription descriptionForItem:]

protected:
    ax::Sprite* _background{nullptr};  // 0xe8
    ax::Label* _label{nullptr};        // 0xec
    bool _usingIPad{};                 // 0xf0
};
}  // namespace mm
