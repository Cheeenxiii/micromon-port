#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class OnlineTimer : public ax::Layer
{
public:
    OnlineTimer()           = default;
    ~OnlineTimer() override = default;

    bool initWithTimeAndSubject(float time0, int subject1);  // -[OnlineTimer initWithTime:andSubject:]
    bool initWithTimeAndSubjectInstant(float time0,
                                       int subject1,
                                       bool instant2);  // -[OnlineTimer initWithTime:andSubject:instant:]
    int getSubject();                                   // -[OnlineTimer getSubject]
    void loadBar();                                     // -[OnlineTimer loadBar]
    void updateDots();                                  // -[OnlineTimer updateDots]
    void reduce();                                      // -[OnlineTimer reduce]
    void begoneInstant(bool instant0);                  // -[OnlineTimer begoneInstant:]
    void suicide();                                     // -[OnlineTimer suicide]

protected:
    float _originalTime{};            // 0xec
    float _time{};                    // 0xf0
    bool _usingIPad{};                // 0xf4
    int _subject{};                   // 0xf8
    OnlineCircleBar* _bar{nullptr};   // 0xfc
    ax::Label* _timerLabel{nullptr};  // 0x100
    bool _instant{};                  // 0x104
    ax::Sprite* _box{nullptr};        // 0x108
    ax::ValueVector _dots{};          // 0x10c
};
}  // namespace mm
