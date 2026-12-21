#ifndef CAVER_RUNTIMEENVIRONMENT_H
#define CAVER_RUNTIMEENVIRONMENT_H

#if !defined(CAVER_ORIGINAL)
#include "../core/FloatColor.h"
#include "../core/Vector3.h"

namespace Caver {
class LightComponent;
class Scene;
namespace RuntimeEnvironment {
// Per-scene overrides of existing native ambient/directional lights. The
// colour is linear, direction points along the light rays, and fades advance
// on the scene's simulation clock. Never edits the authored components.
bool SetAmbient(Scene&, const FloatColor&, float intensity, float seconds = 0.f);
bool SetDirectional(Scene&, const FloatColor&, float intensity,
                    const Vector3& direction, float seconds = 0.f);
// Background tint applies to the native side-on parallax pass.
bool SetBackgroundTint(Scene&, const FloatColor&, float seconds = 0.f);
// Overrides a native scene overlay light, not a new render pass.
bool SetOverlay(Scene&, const FloatColor&, float intensity, float seconds = 0.f);
void Reset(Scene&);
}
}
#endif
#endif
