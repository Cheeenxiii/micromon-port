#pragma once

#include "core/Compat.h"
#include "game/Forward.h"

namespace mm
{
class IntroToGame : public ax::Layer
{
public:
    IntroToGame()           = default;
    ~IntroToGame() override = default;

    bool init() override;                // -[IntroToGame init]
    void loadBackground();               // -[IntroToGame loadBackground]
    void loadParticles();                // -[IntroToGame loadParticles]
    void loadPlayer();                   // -[IntroToGame loadPlayer]
    void rotatePlayerBase();             // -[IntroToGame rotatePlayerBase]
    void loadFlares();                   // -[IntroToGame loadFlares]
    void reduceFlares();                 // -[IntroToGame reduceFlares]
    void reduceParticles();              // -[IntroToGame reduceParticles]
    void showStar();                     // -[IntroToGame showStar]
    void killStuff();                    // -[IntroToGame killStuff]
    void blackOut();                     // -[IntroToGame blackOut]
    void showMessage();                  // -[IntroToGame showMessage]
    void goToGame();                     // -[IntroToGame goToGame]
    void flash();                        // -[IntroToGame flash]
    void killSprite(ax::Node* sprite0);  // -[IntroToGame killSprite:]
    void dismissDialog();                // -[IntroToGame dismissDialog]
    static ax::Scene* scene();           // +[IntroToGame scene]

protected:
    ax::Node* _playerBase{nullptr};    // 0xec
    ax::Vector<ax::Node*> _particles;  // 0xf0
    ax::Vector<ax::Node*> _flares;     // 0xf4
    DialogManager* _dialog{nullptr};   // 0xf8
};
}  // namespace mm
