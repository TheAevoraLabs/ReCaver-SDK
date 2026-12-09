#pragma once

#include "caver/core/Vector3.h"

namespace Caver {

class Camera;
class Scene;
class SceneObject;

// Previous simulation poses used only for gameplay rendering.
namespace SimulationPresentation {
void Capture(const Scene& scene);
void Release(const Scene& scene);
bool InterpolateCamera(const Scene& scene, Camera& view);
Vector3 ModelOffset(const Scene& scene, const SceneObject& object);
}

} // namespace Caver
