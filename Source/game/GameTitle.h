#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class GameTitle : public ax::Layer
{
public:
    GameTitle()           = default;
    ~GameTitle() override = default;

    void requestFinishedWithData(ax::Object* request0,
                                 const ax::ValueMap& data1);                // -[GameTitle request:finishedWithData:]
    void waited6Seconds();                                                  // -[GameTitle waited6Seconds]
    void requestFailedWithError(ax::Object* request0, ax::Object* error1);  // -[GameTitle request:failedWithError:]
    bool init() override;                                                   // -[GameTitle init]
    void bah();                                                             // -[GameTitle bah]
    void killNode(ax::Object* node0);                                       // -[GameTitle killNode:]
    unsigned int memoryUsage();                                             // -[GameTitle memoryUsage]
    void loadParticles();                                                   // -[GameTitle loadParticles]
    void loadSocialButtons();                                               // -[GameTitle loadSocialButtons]
    void likeButtonPressed();                                               // -[GameTitle likeButtonPressed]
    void rateButtonPressed();                                               // -[GameTitle rateButtonPressed]
    void sound();                                                           // -[GameTitle sound]
    void authenticate();                                                    // -[GameTitle authenticate]
    void loadButtons();                                                     // -[GameTitle loadButtons]
    void singlePlayerPressed(ax::Object* pressed0);                         // -[GameTitle singlePlayerPressed:]
    void multiplayerPressed(ax::Object* pressed0);                          // -[GameTitle multiplayerPressed:]
    void goToSingleplayer();                                                // -[GameTitle goToSingleplayer]
    void goToMultiplayer();                                                 // -[GameTitle goToMultiplayer]
    void spawnRandomParticle();                                             // -[GameTitle spawnRandomParticle]
    void killParticle(ax::Object* particle0);                               // -[GameTitle killParticle:]
    void loadDigiFlow();                                                    // -[GameTitle loadDigiFlow]
    void onEnter() override;                                                // -[GameTitle onEnter]
    void loadBackground();                                                  // -[GameTitle loadBackground]
    void scarGlow(ax::Object* glow0);                                       // -[GameTitle scarGlow:]
    void loadEye();                                                         // -[GameTitle loadEye]
    void loadClaw();                                                        // -[GameTitle loadClaw]
    void loadTitle();                                                       // -[GameTitle loadTitle]
    void loadCharacters();                                                  // -[GameTitle loadCharacters]
    void loadTap();                                                         // -[GameTitle loadTap]
    void playMusic();                                                       // -[GameTitle playMusic]
    void ccTouchesEndedWithEvent(ax::Object* ended0,
                                 const ax::ValueVector& event1);  // -[GameTitle ccTouchesEnded:withEvent:]
    static ax::Scene* scene();                                    // +[GameTitle scene]

    // Port helper (not a separate method in the original): the one-time
    // asset preload at the start of -[GameTitle init]. Called from AppDelegate
    // until the title screen is ported; GameTitle::init will call it too.
    static void initialLoad();

protected:
    ax::SpriteBatchNode* _particlesBatch{nullptr};    // 0xec
    bool _iPad{};                                     // 0xf0
    bool _iPadRetina{};                               // 0xf1
    ax::Menu* _buttonsMenu{nullptr};                  // 0xf4
    ax::MenuItemImage* _singleplayerButton{nullptr};  // 0xf8
    ax::MenuItemImage* _multiplayerButton{nullptr};   // 0xfc
    int _spriteIndex{};                               // 0x100
    ax::MenuItemImage* _singlePlayer{nullptr};        // 0x104
    ax::MenuItemImage* _multiPlayer{nullptr};         // 0x108
    ax::Menu* _newMenu{nullptr};                      // 0x10c
    WebRequest* _profileRequest{nullptr};             // 0x110
    WebRequest* _victoryRequest{nullptr};             // 0x114
    WebRequest* _aliasRequest{nullptr};               // 0x118
};
}  // namespace mm
