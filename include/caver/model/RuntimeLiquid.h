#pragma once
#if !defined(CAVER_ORIGINAL)
#include <boost/intrusive_ptr.hpp>
#include <string>
#include "caver/core/Vector3.h"
namespace Caver {
class Scene;
class SceneObject;
namespace RuntimeLiquid {
// Runtime-only animated liquid visual. Its mean surface is topLeft.y. No
// solid collision is created: the caller owns gameplay effects and the basin.
// Extents are in local Z; the scene owns the spawned object and its mesh.
struct Spec {
    Vector3 topLeft{0.f,0.f,0.f};
    float width = 100.f, depth = 50.f;
    float backZ = -20.f, frontZ = 40.f;
    float period = 250.f;
    float waveAmplitude = 6.f;
    float frontColor[4] = {1.f,1.f,1.f,1.f};
    float surfaceColor[4] = {1.f,1.f,1.f,1.f};
    std::string texture;
};
boost::intrusive_ptr<SceneObject> Spawn(Scene&, const Spec&);
bool Retire(Scene&, SceneObject&);
}
}
#endif
