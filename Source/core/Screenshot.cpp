#include "core/Screenshot.h"

namespace mm
{
namespace
{
// Axmol sets the camera being visited only inside Scene::render; nodes that cull by it (the map's
// tile layers) need one when the scene is drawn into the screenshot.
struct VisitingCamera : ax::Camera
{
    static ax::Camera* swap(ax::Camera* camera)
    {
        ax::Camera* previous = _visitingCamera;
        _visitingCamera      = camera;
        return previous;
    }
};
}  // namespace

ax::Texture2D* takeScreenshotTexture()
{
    static ax::RenderTexture* s_last = nullptr;  // keeps the latest texture alive
    // The scene's draw commands run with the next frame. A caller that replaces the scene right
    // after the screenshot (the title going to the data screen) would free its nodes first, so
    // the scene is kept until that frame is drawn.
    static ax::Scene* s_drawn = nullptr;
    static bool s_listening   = false;
    auto* director            = ax::Director::getInstance();
    ax::Scene* scene          = director->getRunningScene();
    const ax::Size size       = director->getWinSize();
    auto* rt                  = ax::RenderTexture::create(static_cast<int>(size.width), static_cast<int>(size.height),
                                                          ax::backend::PixelFormat::RGBA8, ax::backend::PixelFormat::D24S8);
    if (!rt)
        return nullptr;
    if (scene)
    {
        // Draw upside down: a RenderTexture is bottom-up in GL, and Sprites expect
        // top-down image data, so the texture then displays upright like a normal image.
        // The flip goes on the scene's own scale, not on the parent transform: nodes cache
        // the transform they were last drawn with, and a flipped parent transform would stay
        // in that cache, leaving the scene drawn upside down on screen. Setting the scale back
        // marks the scene dirty, so the next frame recomputes every transform.
        const float scaleY = scene->getScaleY();
        scene->setScaleY(-scaleY);
        ax::Camera* previous = VisitingCamera::swap(scene->getDefaultCamera());
        rt->beginWithClear(0, 0, 0, 1);
        scene->visit(director->getRenderer(), ax::Mat4::IDENTITY, 0);
        rt->end();
        VisitingCamera::swap(previous);
        scene->setScaleY(scaleY);
        scene->retain();
        if (s_drawn)
            s_drawn->release();
        s_drawn = scene;
        if (!s_listening)
        {
            s_listening = true;
            director->getEventDispatcher()->addCustomEventListener(ax::Director::EVENT_AFTER_DRAW,
                                                                   [](ax::EventCustom*) {
                if (s_drawn)
                    s_drawn->release();
                s_drawn = nullptr;
            });
        }
    }
    rt->retain();
    if (s_last)
        s_last->release();
    s_last = rt;
    return rt->getSprite()->getTexture();
}
}  // namespace mm
