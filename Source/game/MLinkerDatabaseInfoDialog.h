#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MLinkerDatabaseInfoDialog : public ax::Layer
{
public:
    MLinkerDatabaseInfoDialog()           = default;
    ~MLinkerDatabaseInfoDialog() override = default;

    bool initWithMicromonName(const std::string& name0);  // -[MLinkerDatabaseInfoDialog initWithMicromonName:]
    void loadBlackScreen();                               // -[MLinkerDatabaseInfoDialog loadBlackScreen]
    void loadBackground();                                // -[MLinkerDatabaseInfoDialog loadBackground]
    void loadInfo();                                      // -[MLinkerDatabaseInfoDialog loadInfo]
    void loadBackButton();                                // -[MLinkerDatabaseInfoDialog loadBackButton]
    std::string numberString();                           // -[MLinkerDatabaseInfoDialog numberString]
    void back();                                          // -[MLinkerDatabaseInfoDialog back]

protected:
    std::string _name{};               // 0xec
    ax::Sprite* _background{nullptr};  // 0xf0
    bool _usingIPad{};                 // 0xf4
    ax::ValueMap _monsterData{};       // the specimen's data, which its node points to
};
}  // namespace mm
