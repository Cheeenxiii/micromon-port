// Application entry: director setup, asset location, first scene.
// Mirrors -[AppDelegate applicationDidFinishLaunching:] of the original: a
// 480x320 point landscape screen with Retina (-hd) assets at 60 fps.

#include "AppDelegate.h"

#include "audio/AudioEngine.h"
#include "core/Assets.h"
#include "game/DebugRoute.h"
#include "game/GKNexus.h"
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
// The original's 4-inch iPhone screen in points, the widest it laid out for (its full-screen art is
// 1136x640). Other screens show it whole, scaled to fit, with black bars.
constexpr float kDesignWidth  = 568.0f;
constexpr float kDesignHeight = 320.0f;
// Assets are the original Retina (-hd) files: 2 pixels per point.
constexpr float kContentScale = 2.0f;

// When Android recreates the GL context (back from the background), Axmol restores the contents of
// static buffers only. A tile layer's index buffer is dynamic, so it comes back empty and the layer
// only refills it once the camera moves by a tile: the map stays black while the sprites draw.
// Touching the opacity marks the layer dirty, so it rebuilds its buffers on the next frame.
void refreshTileLayers(Node* node)
{
    // FastTMXLayer::setOpacity is protected; the Node call reaches it virtually.
    if (dynamic_cast<TMXLayer*>(node))
        node->setOpacity(node->getOpacity());
    for (auto* child : node->getChildren())
        refreshTileLayers(child);
}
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
        // Desktop window: the original screen at 2x.
        renderView = RenderViewImpl::createWithRect("Micromon", Rect(0, 0, 1136, 640));
#else
        renderView = RenderViewImpl::create("Micromon");
#endif
        director->setRenderView(renderView);
    }

    director->setStatsDisplay(false);
    director->setAnimationInterval(1.0f / 60);
    renderView->setDesignResolutionSize(kDesignWidth, kDesignHeight, ResolutionPolicy::SHOW_ALL);
    director->setContentScaleFactor(kContentScale);
    director->getEventDispatcher()->addCustomEventListener(EVENT_RENDERER_RECREATED, [](EventCustom*) {
        if (auto* scene = Director::getInstance()->getRunningScene())
            refreshTileLayers(scene);
    });

    if (!mm::assets::init() || !mm::GameData::sharedData())
        return false;
    // -[AppDelegate applicationDidFinishLaunching:]: saving needs the password file.
    mm::GameData::sharedData()->createEncryptionPassword();
    // Game Center invitations open the online battle screen (none arrive in the offline port).
    mm::GKNexus::sharedNexus()->installInvitationHandler();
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
