#ifndef CAVER_RUNTIMEENVIRONMENTINTERNAL_H
#define CAVER_RUNTIMEENVIRONMENTINTERNAL_H
#if !defined(CAVER_ORIGINAL)
#include "../core/FloatColor.h"
#include "../core/Vector3.h"
namespace Caver {
class LightComponent;
class Scene;
namespace RuntimeEnvironment {
void Update(Scene&, float dt);
void ReadLight(const LightComponent&, FloatColor& color, float& intensity);
bool ReadDirection(const LightComponent&, Vector3& direction);
bool ReadBackgroundTint(const Scene&, FloatColor&);
}
}
#endif
#endif
