#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class Grass : public ax::Node
{
public:
    Grass()           = default;
    ~Grass() override = default;

    bool initWithFile(const std::string& file0);               // -[Grass initWithFile:]
    void loadSpriteWithShadow(bool shadow0);                   // -[Grass loadSpriteWithShadow:]
    void updateFromPlayerPosition(const ax::Vec2& position0);  // -[Grass updateFromPlayerPosition:]
    void vibrate();                                            // -[Grass vibrate]
    void still();                                              // -[Grass still]
    void fix();                                                // -[Grass fix]
    void stopActions();                                        // -[Grass stopActions]
    void resumeActions();                                      // -[Grass resumeActions]
    void resetSkew();                                          // -[Grass resetSkew]
    void stillAnimation(ax::Node* animation0);                 // -[Grass stillAnimation:]
    void vibrateAnimation(ax::Node* animation0);               // -[Grass vibrateAnimation:]
    void resetAnimation();                                     // -[Grass resetAnimation]
    void sleep();                                              // -[Grass sleep]
    void wake();                                               // -[Grass wake]
    void glow();                                               // -[Grass glow]
    void unglow();                                             // -[Grass unglow]
    void spawnGlows();                                         // -[Grass spawnGlows]
    void giveItems(const ax::ValueVector& items0);             // -[Grass giveItems:]
    std::string getRandomItem();                               // -[Grass getRandomItem]
    void setToSleep();                                         // -[Grass setToSleep]
    void setToWake();                                          // -[Grass setToWake]
    void spawnSleep();                                         // -[Grass spawnSleep]
    void killSleep(ax::Node* sleep0);                          // -[Grass killSleep:]
    void killGlow(ax::Node* glow0);                            // -[Grass killGlow:]
    int width();                                               // -[Grass width]
    int height();                                              // -[Grass height]
    bool hasItems();                                           // -[Grass hasItems]
    void setMonsterName(const std::string& name0);             // -[Grass setMonsterName:]
    void touchedByPlayer();                                    // -[Grass touchedByPlayer]
    std::string getMonsterName();                              // -[Grass getMonsterName]
    bool vibrating() const { return _vibrating; }              // PORT: -[Grass vibrating] (generated)
    void setVibrating(bool v) { _vibrating = v; }              // PORT: -[Grass setVibrating:] (generated)
    bool glowing() const { return _glowing; }                  // PORT: -[Grass glowing] (generated)
    void setGlowing(bool v) { _glowing = v; }                  // PORT: -[Grass setGlowing:] (generated)
    bool sleeping() const { return _sleeping; }                // PORT: -[Grass sleeping] (generated)
    void setSleeping(bool v) { _sleeping = v; }                // PORT: -[Grass setSleeping:] (generated)
    int mobID() const { return _mobID; }                       // PORT: -[Grass mobID] (generated)
    void setMobID(int v) { _mobID = v; }                       // PORT: -[Grass setMobID:] (generated)
    int grassBlockIndex() const { return _grassBlockIndex; }   // PORT: -[Grass grassBlockIndex] (generated)
    void setGrassBlockIndex(int v) { _grassBlockIndex = v; }   // PORT: -[Grass setGrassBlockIndex:] (generated)
    ax::ValueVector& items() { return _items; }                // PORT: -[Grass items] (generated)
    const ax::ValueVector& items() const { return _items; }
    void setItems(const ax::ValueVector& v) { _items = v; }  // PORT: -[Grass setItems:] (generated)
    int monsterLevel() const { return _monsterLevel; }       // PORT: -[Grass monsterLevel] (generated)
    void setMonsterLevel(int v) { _monsterLevel = v; }       // PORT: -[Grass setMonsterLevel:] (generated)

protected:
    bool _shadow{};                             // 0xe8
    ax::Vector<ax::Sprite*> _sprites{};         // 0xec
    std::string _file{};                        // 0xf0
    float _randomWait{};                        // 0xf4
    bool _vibrating{};                          // 0xf8
    bool _glowing{};                            // 0xf9
    int _mobID{};                               // 0xfc
    int _grassBlockIndex{};                     // 0x100
    ax::Vector<ax::Sprite*> _glowingSprites{};  // 0x104
    ax::SpriteBatchNode* _glowBatch{nullptr};   // 0x108
    ax::SpriteBatchNode* _sleepBatch{nullptr};  // 0x10c
    ax::ValueVector _items{};                   // 0x110
    bool _sleeping{};                           // 0x114
    std::string _monsterName{};                 // 0x118
    int _monsterLevel{};                        // 0x11c
};
}  // namespace mm
