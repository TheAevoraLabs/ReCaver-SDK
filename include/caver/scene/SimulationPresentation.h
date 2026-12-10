#pragma once

#include "caver/core/Vector3.h"

namespace Caver {

class Camera;
class Scene;
class SceneObject;
struct Matrix4;

// Previous simulation poses used only for gameplay rendering.
namespace SimulationPresentation {
void Capture(const Scene& scene);
void Release(const Scene& scene);
bool InterpolateCamera(const Scene& scene, Camera& view);
Vector3 ObjectOffset(const Scene& scene, const SceneObject& object);
Matrix4 ObjectView(const Scene& scene, const SceneObject& object, const Matrix4& view);
bool LinkedWorldMatrix(const Scene& scene, const SceneObject& object, Matrix4& world);
}

} // namespace Caver
