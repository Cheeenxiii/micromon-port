#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

#include <map>

namespace mm
{
class CloudEngine : public ax::Node
{
public:
    CloudEngine()           = default;
    ~CloudEngine() override = default;

    bool initWithMapSizeWithObjectGroup(const ax::Size& size0,
                                        ax::TMXObjectGroup* group1);  // -[CloudEngine initWithMapSize:withObjectGroup:]
    void loadCache();                                                 // -[CloudEngine loadCache]
    void loadBatchNode();                                             // -[CloudEngine loadBatchNode]
    void loadGroupObjects();                                          // -[CloudEngine loadGroupObjects]
    void updateClouds(float clouds0);                                 // -[CloudEngine updateClouds:]
    void updateRespawn();                                             // -[CloudEngine updateRespawn]
    void updateFromPlayerPosition(const ax::Vec2& position0);         // -[CloudEngine updateFromPlayerPosition:]
    void createCloudAtPositionWithTag(const ax::Vec2& position0,
                                      int tag1);  // -[CloudEngine createCloudAtPosition:withTag:]
    void createCloudAtEmitter(int emitter0);      // -[CloudEngine createCloudAtEmitter:]
    void killCloud(ax::Sprite* cloud0);           // -[CloudEngine killCloud:]
    bool isCloudWithinMap(ax::Sprite* cloud0);    // -[CloudEngine isCloudWithinMap:]
    void kill();                                  // -[CloudEngine kill]

protected:
    ax::SpriteBatchNode* _batch{nullptr};     // 0xe8
    ax::TMXObjectGroup* _group{nullptr};      // 0xec
    std::map<int, ax::ValueMap> _emitters{};  // 0xf0 (keyed by the emitter's _id)
    ax::Vector<ax::Sprite*> _clouds;          // 0xf4
    // The original CCNode category's extraTag, kept per cloud (Axmol nodes have no extraTag).
    static int extraTag(ax::Sprite* s) { return static_cast<int>(reinterpret_cast<intptr_t>(s->getUserData())); }
    static void setExtraTag(ax::Sprite* s, int v) { s->setUserData(reinterpret_cast<void*>(static_cast<intptr_t>(v))); }
    ax::Size _mapSize{};  // 0xf8
    bool _killed{};       // 0x100
    bool _usingIPad{};    // 0x101
};
}  // namespace mm
