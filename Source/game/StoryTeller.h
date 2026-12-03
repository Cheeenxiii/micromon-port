#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class StoryTeller : public ax::Layer
{
public:
    StoryTeller()           = default;
    ~StoryTeller() override = default;

    bool init() override;                  // -[StoryTeller init]
    void loadSkipButton();                 // -[StoryTeller loadSkipButton]
    void skip(ax::Node* skip0);            // -[StoryTeller skip:]
    void loadDialog();                     // -[StoryTeller loadDialog]
    void start();                          // -[StoryTeller start]
    void centerSprite(ax::Node* sprite0);  // -[StoryTeller centerSprite:]
    void dismissDialog();                  // -[StoryTeller dismissDialog]
    void doLogic();                        // -[StoryTeller doLogic]
    void finalSlide();                     // -[StoryTeller finalSlide]
    void ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0,
                                 ax::Event* event1);  // -[StoryTeller ccTouchesEnded:withEvent:]
    void goToProfileCreation();                       // -[StoryTeller goToProfileCreation]
    void tiledAnimation();                            // -[StoryTeller tiledAnimation]
    static ax::Scene* scene();                        // +[StoryTeller scene]

protected:
    DialogManager* _dialog{nullptr};  // 0xec
    int _step{};                      // 0xf0
    bool _finishing{};                // 0xf4
};
}  // namespace mm
