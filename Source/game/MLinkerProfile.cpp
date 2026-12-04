#include "stubs/MLinkerProfile.h"

using namespace ax;

namespace mm
{
// STUB (online feature): -[MLinkerProfile init]
bool MLinkerProfile::init()
{
    TODO_PORT();
    return ax::Layer::init();
}

// STUB (online feature): -[MLinkerProfile onEnter]
void MLinkerProfile::onEnter()
{
    TODO_PORT();
    ax::Layer::onEnter();
}

// STUB (online feature): -[MLinkerProfile loadBackground]
void MLinkerProfile::loadBackground() {}

// STUB (online feature): -[MLinkerProfile loadCharacters]
void MLinkerProfile::loadCharacters() {}

// STUB (online feature): -[MLinkerProfile loadBadges]
void MLinkerProfile::loadBadges() {}

// STUB (online feature): -[MLinkerProfile loadInfo]
void MLinkerProfile::loadInfo() {}

// STUB (online feature): -[MLinkerProfile loadChangerMenu]
void MLinkerProfile::loadChangerMenu() {}

// STUB (online feature): -[MLinkerProfile badgePressed:]
void MLinkerProfile::badgePressed(ax::Object* pressed0) {}

// STUB (online feature): -[MLinkerProfile changeMenuButtonPressed:]
void MLinkerProfile::changeMenuButtonPressed(ax::Object* pressed0) {}

// STUB (online feature): -[MLinkerProfile mlinker]
ax::Object* MLinkerProfile::mlinker()
{
    return nullptr;
}

// STUB (online feature): -[MLinkerProfile labelWithText:at:andSize:andColor:andAnchor:]
std::string MLinkerProfile::labelWithTextAtAndSizeAndColorAndAnchor(const std::string& text0,
                                                                    const ax::Vec2& at1,
                                                                    float size2,
                                                                    const ax::Color3B& color3,
                                                                    const ax::Vec2& anchor4)
{
    return {};
}

// STUB (online feature): -[MLinkerProfile changerIsActive]
bool MLinkerProfile::changerIsActive()
{
    return {};
}

// STUB (online feature): -[MLinkerProfile closeChanger]
void MLinkerProfile::closeChanger() {}

// STUB (online feature): -[MLinkerProfile getErrorDialog]
ax::Object* MLinkerProfile::getErrorDialog()
{
    return nullptr;
}

// STUB (online feature): -[MLinkerProfile showErrorDialogWithText:]
void MLinkerProfile::showErrorDialogWithText(const std::string& text0) {}

// STUB (online feature): -[MLinkerProfile dismissErrorDialog]
void MLinkerProfile::dismissErrorDialog() {}

// STUB (online feature): -[MLinkerProfile ccTouchesEnded:withEvent:]
void MLinkerProfile::ccTouchesEndedWithEvent(ax::Object* ended0, const ax::ValueVector& event1) {}

}  // namespace mm
