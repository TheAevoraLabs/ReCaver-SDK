#pragma once

#include "caver/core/Vector3.h"

namespace Caver {

class AnimNode;
class Camera;
class ModelInstance;
class ParticleSystem;
class Scene;
class SceneObject;
struct Matrix4;

// Previous simulation poses used only for gameplay rendering.
namespace SimulationPresentation {
// Called after a gameplay emitter advances its system. Frame-driven UI
// systems share the particle builders and do not participate.
void RecordParticles(const ParticleSystem& system, float dt);
// Save the previous local channels before replacing an evaluated pose.
// SampleModel returns separate render storage or the unchanged source.
void BeforePose(ModelInstance& model, const AnimNode& node, float dt);
ModelInstance& SampleModel(const SceneObject& owner, ModelInstance& model);
void Capture(const Scene& scene);
void Release(const Scene& scene);
bool InterpolateCamera(const Scene& scene, Camera& view);
Vector3 ObjectOffset(const Scene& scene, const SceneObject& object);
// Use with ObjectView for draws that consume SceneObject::WorldMatrix.
// Translation remains in the view so local offsets rotate about the owner.
Matrix4 ObjectWorld(const SceneObject& object);
Matrix4 ObjectView(const Scene& scene, const SceneObject& object, const Matrix4& view);
bool LinkedWorldMatrix(const Scene& scene, const SceneObject& object, Matrix4& world);
}

} // namespace Caver
