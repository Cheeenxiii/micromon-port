#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class PROBar : public ax::Node
{
public:
    PROBar()           = default;
    ~PROBar() override = default;

    bool initWithFileAndMaxAndCurrent(const std::string& file0,
                                      float max1,
                                      float current2);        // -[PROBar initWithFile:andMax:andCurrent:]
    void echo();                                              // -[PROBar echo]
    void killNode(ax::Node* node0);                           // -[PROBar killNode:]
    void loadSpriteWithFile(const std::string& file0);        // -[PROBar loadSpriteWithFile:]
    void instantBarRefresh();                                 // -[PROBar instantBarRefresh]
    void updateBar();                                         // -[PROBar updateBar]
    void instantBarFinish();                                  // -[PROBar instantBarFinish]
    float widthForCurrentAndMax(float current0, float max1);  // -[PROBar widthForCurrent:andMax:]
    float currentTarget() const { return _currentTarget; }    // PORT: -[PROBar currentTarget] (generated)
    void setCurrentTarget(float v) { _currentTarget = v; }    // PORT: -[PROBar setCurrentTarget:] (generated)
    float max() const { return _max; }                        // PORT: -[PROBar max] (generated)
    void setMax(float v) { _max = v; }                        // PORT: -[PROBar setMax:] (generated)
    float current() const { return _current; }                // PORT: -[PROBar current] (generated)
    void setCurrent(float v) { _current = v; }                // PORT: -[PROBar setCurrent:] (generated)
    ax::Sprite* bar() const { return _bar; }                  // PORT: -[PROBar bar] (generated)
    void setBar(ax::Sprite* v) { _bar = v; }                  // PORT: -[PROBar setBar:] (generated)

protected:
    ax::Sprite* _bar{nullptr};  // 0xe8
    float _max{};               // 0xec
    float _current{};           // 0xf0
    float _currentTarget{};     // 0xf4
    float _soundTimer{};        // 0xf8
    float _echoTimer{};         // 0xfc
    bool _playSound{};          // 0x100
    bool _doEcho{};             // 0x101
    std::string _barFile{};     // 0x104
};
}  // namespace mm
