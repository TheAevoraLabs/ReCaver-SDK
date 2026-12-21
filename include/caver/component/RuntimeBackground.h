#ifndef CAVER_RUNTIMEBACKGROUND_H
#define CAVER_RUNTIMEBACKGROUND_H

#if !defined(CAVER_ORIGINAL)
#include <boost/intrusive_ptr.hpp>
#include <string>

namespace Caver {
class BackgroundComponent;
class Scene;
class SceneObject;

namespace RuntimeBackground {
// These APIs manage native side-on parallax layers (Classic and World 2.5D).
// Returned objects belong to the scene. An optional live reference copies
// the authored layer's parallax ray without changing that layer.
boost::intrusive_ptr<SceneObject> Create(Scene&, const std::string& texture,
                                      BackgroundComponent* reference, float opacity = 1.f);
// Crossfade keeps the source under the incoming layer. Once the incoming
// layer is opaque, it retires runtime sources and hides authored sources.
boost::intrusive_ptr<SceneObject> Crossfade(Scene&, BackgroundComponent& source,
                                         const std::string& texture, float seconds);
bool Remove(Scene&, SceneObject&); // Only removes layers created by Create.
bool SetTexture(BackgroundComponent&, const std::string&);
float Opacity(const BackgroundComponent&);
// Horizontal native repetitions. "period" is camera travel in world units
// per tile. Existing tiles keep their sprite when SetFutureTexture succeeds.
// Mirror repeats only when requested; parity is anchored to the tile index.
bool SetRepetition(BackgroundComponent&, float period, bool mirrorAlternate = false);
bool SetFutureTexture(BackgroundComponent&, const std::string&);
bool ClearRepetition(BackgroundComponent&);
bool FadeTo(BackgroundComponent&, float opacity, float seconds);
}
}
#endif
#endif
