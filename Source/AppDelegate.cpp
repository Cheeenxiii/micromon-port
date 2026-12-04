// Application entry: director setup, asset location, first scene.
// Mirrors -[AppDelegate applicationDidFinishLaunching:] of the original: a
// 480x320 point landscape screen with Retina (-hd) assets at 60 fps.

#include "AppDelegate.h"

#include "audio/AudioEngine.h"
#include "core/Assets.h"
#include "game/DebugRoute.h"
#include "game/Game.h"
#include "game/GameData.h"
#include "game/GameTitle.h"
#include "game/SplashScreen.h"

#if _AX_TESTS
#    include "doctest/doctest.h"
#endif

using namespace ax;

namespace
{
// The original's iPhone screen in points. Height stays fixed; wider screens
// show more of the world horizontally.
constexpr float kDesignWidth  = 480.0f;
constexpr float kDesignHeight = 320.0f;
// Assets are the original Retina (-hd) files: 2 pixels per point.
constexpr float kContentScale = 2.0f;
}  // namespace

AppDelegate::AppDelegate() {}

AppDelegate::~AppDelegate() {}

void AppDelegate::initGfxContextAttrs()
{
    GfxContextAttrs gfxContextAttrs = {8, 8, 8, 8, 24, 8, 0};
    RenderView::setGfxContextAttrs(gfxContextAttrs);
}

bool AppDelegate::applicationDidFinishLaunching()
{
    auto* director   = Director::getInstance();
    auto* renderView = director->getRenderView();
    if (!renderView)
    {
#if (AX_TARGET_PLATFORM != AX_PLATFORM_ANDROID) && (AX_TARGET_PLATFORM != AX_PLATFORM_IOS)
        // Desktop window: the original resolution at 2x, in a modern aspect ratio.
        renderView = RenderViewImpl::createWithRect("Micromon", Rect(0, 0, 1386, 640));
#else
        renderView = RenderViewImpl::create("Micromon");
#endif
        director->setRenderView(renderView);
    }

    director->setStatsDisplay(false);
    director->setAnimationInterval(1.0f / 60);
    renderView->setDesignResolutionSize(kDesignWidth, kDesignHeight, ResolutionPolicy::FIXED_HEIGHT);
    director->setContentScaleFactor(kContentScale);

    if (!mm::assets::init() || !mm::GameData::sharedData())
        return false;
    // -[AppDelegate applicationDidFinishLaunching:]: saving needs the password file.
    mm::GameData::sharedData()->createEncryptionPassword();
    // Fresh data; the title screen's Continue loads the save over it.
    mm::GameData::sharedData()->resetAllData();
    // Developer autopilot (MICROMON_START / MICROMON_SWITCHES / MICROMON_ROUTE); inert when unset.
    mm::debugroute::applyStartState();

#if !_AX_TESTS
    if (mm::debugroute::requested())
    {
        // Test runs skip the splash and title screens and start on the map.
        mm::GameTitle::initialLoad();
        director->runWithScene(mm::Game::scene());
        mm::debugroute::startRoute();
    }
    else
        director->runWithScene(mm::SplashScreen::scene());
#endif
    return true;
}

void AppDelegate::applicationDidEnterBackground()
{
    Director::getInstance()->stopAnimation();
    AudioEngine::pauseAll();
}

void AppDelegate::applicationWillEnterForeground()
{
    Director::getInstance()->startAnimation();
    AudioEngine::resumeAll();
}

void AppDelegate::applicationWillQuit() {}

#if _AX_TESTS
int AppDelegate::run(int argc, char** argv)
{
    AXLOGI("Running unit tests...\n");
    doctest::Context context;
    context.applyCommandLine(argc, argv);
    return context.run();
}
#endif
