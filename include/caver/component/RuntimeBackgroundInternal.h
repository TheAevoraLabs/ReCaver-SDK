#ifndef CAVER_RUNTIMEBACKGROUNDINTERNAL_H
#define CAVER_RUNTIMEBACKGROUNDINTERNAL_H
#if !defined(CAVER_ORIGINAL)
#include <cstdint>
namespace Caver {
class BackgroundComponent;
class Scene;
class Camera;
class RenderingContext;
namespace RuntimeBackground {
// Called from the native parallax draw after matching the stock projection.
bool DrawRepeated(const BackgroundComponent&, RenderingContext&, const Camera&,
                  float nativeClipWidth, float nativeOffsetY);
void Forget(const BackgroundComponent&);
void Update(Scene&, float dt);
std::uint64_t DrawOrder(const BackgroundComponent&); // zero: untouched native layer
}
}
#endif
#endif
