#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MLinkerPartyInfo : public ax::Layer
{
public:
    MLinkerPartyInfo()           = default;
    ~MLinkerPartyInfo() override = default;

    bool initWithData(const ax::ValueMap& data0);  // -[MLinkerPartyInfo initWithData:]
    void onEnter() override;                       // -[MLinkerPartyInfo onEnter]
    void loadDialog();                             // -[MLinkerPartyInfo loadDialog]
    void loadMonster();                            // -[MLinkerPartyInfo loadMonster]
    void loadInfo();                               // -[MLinkerPartyInfo loadInfo]
    void loadOverlay();                            // -[MLinkerPartyInfo loadOverlay]
    void loadBars();                               // -[MLinkerPartyInfo loadBars]
    void loadStats();                              // -[MLinkerPartyInfo loadStats]
    void loadSkills();                             // -[MLinkerPartyInfo loadSkills]

protected:
    ax::ValueMap _data{};          // 0xec
    ax::Sprite* _dialog{nullptr};  // 0xf0
    bool _usingIPad{};             // 0xf4
};
}  // namespace mm
