#include "game/PROBattleTutorial.h"

#include "core/Audio.h"
#include "core/ObjC.h"
#include "game/All.h"

using namespace ax;

namespace mm
{
namespace
{
// Movement codes passed to createSpriteWithFile:at:withMovement:andTag:. The directions follow a
// numeric keypad (2 down, 4 left, 6 right, 8 up); the two large values make the arrows "flip" in place.
constexpr int kMoveNone  = 0;
constexpr int kMoveDown  = 2;
constexpr int kMoveLeft  = 4;
constexpr int kMoveRight = 6;
constexpr int kMoveUp    = 8;
constexpr int kFlipX     = 0x1c8;
constexpr int kFlipY     = 0x354;
}  // namespace

// PORT: -[PROBattleTutorial init]  @ 0x001a53d8
bool PROBattleTutorial::init()
{
    if (!ax::Layer::init())
        return false;

    // [self setIsTouchEnabled:YES]: any tap advances the tutorial (see ccTouchesEnded:withEvent:).
    auto* touches           = EventListenerTouchAllAtOnce::create();
    touches->onTouchesEnded = [this](const std::vector<ax::Touch*>& t, ax::Event* e) { ccTouchesEndedWithEvent(t, e); };
    getEventDispatcher()->addEventListenerWithSceneGraphPriority(touches, this);

    _usingIPad = GameData::sharedData()->ipad();
    _step      = 0;
    _sprites.clear();
    return true;
}

// PORT: -[PROBattleTutorial nextStep]  @ 0x001a549c
void PROBattleTutorial::nextStep()
{
    unschedule("nextStep");

    const int current = _step;
    _step             = current + 1;

    // Offsets are scaled by 2 on iPad, which uses the iPhone layout at double size.
    const float s      = _usingIPad ? 2.0f : 1.0f;
    const Size win     = winSize();
    const Vec2 center  = Vec2(win.width * 0.5f, win.height * 0.5f);
    GameData* data     = GameData::sharedData();
    PROBattleScene* bs = battleScene();

    // The first step runs before the scene has built its battle menu; the original's messages to the
    // missing menu did nothing, and the scene disables the menu itself once it exists.
    auto disableMenu = [&](bool enabled) {
        if (bs->getBattleMenu())
            data->setMenuToEnabledValue(bs->getBattleMenu()->getPrimaryMenu(), enabled);
    };
    auto cursor = [] { Audio::shared().playEffect("UI Cursor.wav"); };

    switch (current)
    {
    case 0:
        // Battle start: lock the whole battle menu while the first pages are shown.
        if (bs->getBattleMenu())
            bs->getBattleMenu()->disableAllButtonsExceptFor("");
        disableMenu(false);
        createSpriteWithFileAtWithMovementAndTag("Tutorial1.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        break;

    case 1:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial2.png", Vec2(win.width - 170 * s, 120 * s), kMoveUp, 1);
        attachInstructionToLastSprite();
        if (!data->iphone5())
            createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(win.width - 110 * s, 165 * s), kFlipX,
                                                     1);
        else
            createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(win.width - 170.0f, 165.0f), kFlipX, 1);
        flipVerticallyLastSprite();
        break;

    case 2:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial3.png", Vec2(170 * s, 220 * s), kMoveDown, 1);
        attachInstructionToLastSprite();
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(170 * s, 175 * s), kFlipX, 1);
        break;

    case 3:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial4.png", _usingIPad ? Vec2(400, 480) : Vec2(200, 200), kMoveUp,
                                                 1);
        attachInstructionToLastSprite();
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", _usingIPad ? Vec2(420, 612) : Vec2(210, 255),
                                                 kFlipX, 1);
        flipVerticallyLastSprite();
        break;

    case 4:
    {
        cursor();
        killLastSprite();
        Vec2 text;
        if (!data->iphone5())
            text = _usingIPad ? Vec2(770, 470) : Vec2(335, 195);
        else
            text = Vec2(415, 195);
        createSpriteWithFileAtWithMovementAndTag("Tutorial5.png", text, kMoveNone, 1);
        attachInstructionToLastSprite();
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", _usingIPad ? Vec2(770, 600) : Vec2(385, 260),
                                                 kFlipX, 1);
        flipVerticallyLastSprite();
        Vec2 arrow;
        if (!data->iphone5())
            arrow = _usingIPad ? Vec2(500, 470) : Vec2(195, 225);
        else
            arrow = Vec2(275, 225);
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow2.png", arrow, kFlipY, 1);
        break;
    }

    case 5:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial6.png", Vec2(230 * s, 140 * s), kMoveDown, 1);
        attachInstructionToLastSprite();
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(120 * s, 85 * s), kFlipX, 1);
        // Step 6 is skipped.
        _step = _step + 1;
        break;

    case 6:
        // Unreachable (step 5 skips it); kept as in the original.
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial7.png", Vec2(130, 130), kMoveDown, 1);
        attachInstructionToLastSprite();
        break;

    case 7:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial7.png", Vec2(370 * s, 50 * s), kMoveLeft, 1);
        attachInstructionToLastSprite();
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow2.png", Vec2(245 * s, 42 * s), kFlipY, 1);
        break;

    case 8:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial8.png", Vec2(265 * s, 80 * s), kMoveDown, 1);
        attachInstructionToLastSprite();
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(260 * s, 30 * s), kFlipX, 1);
        break;

    case 9:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial9.png", Vec2(215 * s, 135 * s), kMoveDown, 1);
        attachInstructionToLastSprite();
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(215 * s, 95 * s), kFlipX, 1);
        break;

    case 10:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial10.png", Vec2(175 * s, 125 * s), kMoveDown, 1);
        attachInstructionToLastSprite();
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(40 * s, 80 * s), kFlipX, 1);
        break;

    case 11:
        // First attack: only the first skill can be used; the battle advances the tutorial when it is.
        bs->getBattleMenu()->disableAllButtonsExceptFor("first_skill");
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial11.png", center, kMoveNone, 1);
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(30 * s, 90 * s), kFlipX, 2);
        break;

    case 12:
        disableMenu(false);
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial12.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        break;

    case 13:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial13.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        break;

    case 14:
        // Let the enemy attack, then come back once its turn has played out.
        cursor();
        killLastSprite();
        bs->enemyTurn();
        scheduleNextStep(2.6f);
        break;

    case 15:
        createSpriteWithFileAtWithMovementAndTag("Tutorial14.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        break;

    case 16:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial15.png", center, kMoveNone, 1);
        break;

    case 17:
        // Healing: only the items button is available.
        bs->getBattleMenu()->disableAllButtonsExceptFor("items");
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial16.png", center, kMoveNone, 1);
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(win.width - 70 * s, 85 * s), kFlipX, 2);
        break;

    case 18:
        bs->getBattleMenu()->disableAllButtonsExceptFor("party");
        disableMenu(false);
        cursor();
        killLastSprite();
        break;

    case 19:
        bs->getBattleMenu()->disableAllButtonsExceptFor("first_skill");
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial17.png", center, kMoveNone, 1);
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(30 * s, 90 * s), kFlipX, 2);
        break;

    case 20:
        disableMenu(false);
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial18.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        break;

    case 21:
        // Capture: everything is locked except the capture button.
        bs->getBattleMenu()->disableAllButtonsExceptFor("");
        bs->enableCaptureButton();
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial19.png", center, kMoveNone, 1);
        if (!data->iphone5())
            createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(win.width - 195 * s, 85 * s), kFlipX,
                                                     2);
        else
            createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(win.width - 235 * s, 85 * s), kFlipX,
                                                     2);
        break;

    case 22:
    {
        disableMenu(false);
        cursor();
        killLastSprite();
        Vec2 arrow;
        if (!data->iphone5())
            arrow = _usingIPad ? Vec2(win.width - 370.0f, 190.0f) : Vec2(win.width - 175.0f, 72.0f);
        else
            arrow = Vec2(win.width - 205.0f, 72.0f);
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow2.png", arrow, kFlipY, 2);
        break;
    }

    case 24:
        // Shows one more page through step 99, which then resumes at step 25.
        bs->getBattleMenu()->disableAllButtonsExceptFor("");
        bs->enableCaptureButton();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial20.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        _step = 99;
        break;

    case 25:
        disableMenu(true);
        bs->getBattleMenu()->disableAllButtonsExceptFor("party");
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial22.png", center, kMoveNone, 1);
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(win.width - 115 * s, 80 * s), kFlipX, 2);
        break;

    case 26:
        bs->getBattleMenu()->disableAllButtonsExceptFor("party");
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial23.png", center, kMoveNone, 1);
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(win.width - 115 * s, 80 * s), kFlipX, 2);
        break;

    case 27:
        bs->getBattleMenu()->disableAllButtonsExceptFor("run");
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial25.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        createSpriteWithFileAtWithMovementAndTag("TutorialArrow1.png", Vec2(win.width - 25 * s, 80 * s), kFlipX, 2);
        break;

    case 28:
        bs->getBattleMenu()->disableAllButtonsExceptFor("");
        disableMenu(false);
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial24.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        break;

    case 29:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial27.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        break;

    case 30:
        cursor();
        killLastSprite();
        bs->loadPostScreenWithMode("normal");
        break;

    case 31:
        unschedule("nextStep");
        bs->getBattleMenu()->disableAllButtonsExceptFor("");
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial28.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        break;

    case 32:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial29.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        break;

    case 33:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial30.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        break;

    case 34:
        cursor();
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial31.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        break;

    case 35:
        // End of the tutorial battle: the world map then sends the player to the training with the bot.
        cursor();
        data->switches()["TrainWithBot"] = Value("YES");
        // The original released the battle scene down to a retain count of 1 here so that popping it freed
        // it; reference counting in the port already frees it on pop.
        Director::getInstance()->popScene();
        break;

    case 99:
        // Reached only through step 24, then the tutorial resumes at step 25.
        disableMenu(false);
        killLastSprite();
        createSpriteWithFileAtWithMovementAndTag("Tutorial21.png", center, kMoveNone, 1);
        attachInstructionToLastSprite();
        _step = 25;
        break;

    default:
        // Step 23 (waiting for the capture to resolve) and anything past 35 do nothing.
        break;
    }
}

// PORT: -[PROBattleTutorial createSpriteWithFile:at:withMovement:andTag:]  @ 0x001a80ac
void PROBattleTutorial::createSpriteWithFileAtWithMovementAndTag(const std::string& file0,
                                                                 const ax::Vec2& at1,
                                                                 int movement2,
                                                                 int tag3)
{
    auto* sprite = Sprite::create(file0);
    if (!sprite)
        return;
    sprite->setPosition(at1);
    sprite->setTag(tag3);
    addChild(sprite, 0);

    if (movement2 != kMoveNone)
    {
        ActionInterval* seq = nullptr;
        if (movement2 == kFlipX)
        {
            seq = Sequence::create(ScaleTo::create(0.5f, -1.0f, 1.0f), ScaleTo::create(0.5f, 1.0f, 1.0f), nullptr);
        }
        else if (movement2 == kFlipY)
        {
            seq = Sequence::create(ScaleTo::create(0.5f, 1.0f, -1.0f), ScaleTo::create(0.5f, 1.0f, 1.0f), nullptr);
        }
        else
        {
            // Nudge 6 points in the keypad direction and back, then pause.
            float dx = 0.0f, dy = 0.0f;
            if (movement2 == kMoveLeft)
                dx = -6.0f;
            else if (movement2 == kMoveRight)
                dx = 6.0f;
            if (movement2 == kMoveUp)
                dy = 6.0f;
            else if (movement2 == kMoveDown)
                dy = -6.0f;
            seq = Sequence::create(MoveBy::create(0.3f, Vec2(dx, dy)), MoveBy::create(0.3f, Vec2(-dx, -dy)),
                                   DelayTime::create(0.3f), nullptr);
        }
        sprite->runAction(RepeatForever::create(seq));
    }
    _sprites.pushBack(sprite);
}

// PORT: -[PROBattleTutorial flipHorizontallyLastSprite]  @ 0x001a8394
void PROBattleTutorial::flipHorizontallyLastSprite()
{
    if (_sprites.empty())
        return;
    _sprites.back()->setFlippedX(true);
}

// PORT: -[PROBattleTutorial flipVerticallyLastSprite]  @ 0x001a83e8
void PROBattleTutorial::flipVerticallyLastSprite()
{
    if (_sprites.empty())
        return;
    _sprites.back()->setFlippedY(true);
}

// PORT: -[PROBattleTutorial attachInstructionToLastSprite]  @ 0x001a843c
void PROBattleTutorial::attachInstructionToLastSprite()
{
    // Empty in the game: the "tap to continue" hint is drawn into each tutorial page.
}

// PORT: -[PROBattleTutorial killLastSprite]  @ 0x001a8440
void PROBattleTutorial::killLastSprite()
{
    // Despite the name, removes every sprite of the current page (text and arrows).
    for (auto* sprite : _sprites)
        sprite->removeFromParentAndCleanup(true);
    _sprites.clear();
}

// PORT: -[PROBattleTutorial battleScene]  @ 0x001a851c
PROBattleScene* PROBattleTutorial::battleScene()
{
    return dynamic_cast<PROBattleScene*>(getParent());
}

void PROBattleTutorial::scheduleNextStep(float interval)
{
    schedule([this](float) { nextStep(); }, interval, "nextStep");
}

// PORT: -[PROBattleTutorial ccTouchesEnded:withEvent:]  @ 0x001a852c
void PROBattleTutorial::ccTouchesEndedWithEvent(const std::vector<ax::Touch*>& ended0, ax::Event* event1)
{
    // Steps where the player has to act in the battle menu (or wait for the enemy) ignore taps:
    // the battle itself calls nextStep.
    constexpr unsigned kWaitingSteps = 0x8cdc9000u;  // 12, 15, 18, 19, 20, 22, 23, 26, 27, 31
    if (_step < 32 && ((1u << (_step & 0xff)) & kWaitingSteps) != 0)
        return;
    nextStep();
}

}  // namespace mm
