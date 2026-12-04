#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class MicroWheelSpinner : public ax::Layer
{
public:
    MicroWheelSpinner()           = default;
    ~MicroWheelSpinner() override = default;

    bool initWithRewards(const ax::ValueVector& rewards0);  // -[MicroWheelSpinner initWithRewards:]
    void onEnter() override;                                // -[MicroWheelSpinner onEnter]
    void loadTextures();                                    // -[MicroWheelSpinner loadTextures]
    void loadDisplay();                                     // -[MicroWheelSpinner loadDisplay]
    void spin();                                            // -[MicroWheelSpinner spin]
    void slowDownWithReward(const std::string& reward0);    // -[MicroWheelSpinner slowDownWithReward:]
    void stop();                                            // -[MicroWheelSpinner stop]
    std::string getChosenReward();                          // -[MicroWheelSpinner getChosenReward]

protected:
    ax::ValueVector _rewards{};            // 0xec
    ax::Vector<ax::Texture2D*> _textures;  // 0xf0
    ax::Sprite* _display{nullptr};         // 0xf4
    int _displayIndex{};                   // 0xf8
    float _spinDelay{};                    // 0xfc
    bool _slowingDown{};                   // 0x100
    std::string _chosenReward{};           // 0x104
};
}  // namespace mm
