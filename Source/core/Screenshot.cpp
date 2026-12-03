#include "core/Screenshot.h"

namespace mm
{
ax::Texture2D* takeScreenshotTexture()
{
    static ax::RenderTexture* s_last = nullptr;  // keeps the latest texture alive
    auto* director                   = ax::Director::getInstance();
    ax::Scene* scene                 = director->getRunningScene();
    const ax::Size size              = director->getWinSize();
    auto* rt = ax::RenderTexture::create(static_cast<int>(size.width), static_cast<int>(size.height),
                                         ax::backend::PixelFormat::RGBA8, ax::backend::PixelFormat::D24S8);
    if (!rt)
        return nullptr;
    if (scene)
    {
        // Draw upside down: a RenderTexture is bottom-up in GL, and Sprites expect
        // top-down image data, so the texture then displays upright like a normal image.
        ax::Mat4 flip;
        ax::Mat4::createTranslation(0.0f, size.height, 0.0f, &flip);
        flip.scale(1.0f, -1.0f, 1.0f);
        rt->beginWithClear(0, 0, 0, 1);
        scene->visit(director->getRenderer(), flip, 0);
        rt->end();
    }
    rt->retain();
    if (s_last)
        s_last->release();
    s_last = rt;
    return rt->getSprite()->getTexture();
}
}  // namespace mm
