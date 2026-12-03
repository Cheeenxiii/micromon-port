#pragma once
// Port of AWScreenshot (+takeAsTexture): grabs the running scene into a texture.
// The original read back the GL framebuffer synchronously. Here the scene is drawn
// into a RenderTexture; its commands run with the current frame, so the texture is
// filled by the time the next scene draws it (menus use it as a frozen background).

#include "axmol.h"

namespace mm
{
// Returns the screenshot texture (upright, window size). It stays valid until the
// next call; callers that keep it across screenshots must retain it.
ax::Texture2D* takeScreenshotTexture();
}  // namespace mm
