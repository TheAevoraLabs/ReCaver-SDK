#ifndef CAVER_RUNTIMERIGIDBODY_H
#define CAVER_RUNTIMERIGIDBODY_H
#if !defined(CAVER_ORIGINAL)
#include "World3DSession.h"
namespace Caver {
class SceneObject;
namespace RuntimeRigidBody {
// Scene/world-thread API. The object must already belong to a Jolt scene;
// the native Body3DComponent owns the resulting body, not the caller.
struct Spec {
    Body3DShapeType shape = Body3DShapeType::Sphere;
    Vector3 halfExtents{15.f, 15.f, 15.f};
    float radius = 15.f;
    float capsuleHalfHeight = 15.f; // half-length of cylinder, excludes caps
    float mass = 1.f;
    float gravityFactor = 1.f;
};
bool Attach(SceneObject&, const Spec&);
// Runtime-only native kinematic box and ping-pong Platform3D controller.
// The supplied visual must not already own physics or a static collision mesh.
struct MovingPlatformSpec {
    Vector3 halfExtents{50.f,10.f,40.f};
    Vector3 endOffset{100.f,0.f,0.f};
    float speed = 30.f, pause = 1.f, initialPause = 0.f;
};
bool AttachMovingPlatform(SceneObject&, const MovingPlatformSpec&);
bool SetVelocity(SceneObject&, const Vector3&);
bool GetVelocity(SceneObject&, Vector3&);
bool AddImpulse(SceneObject&, const Vector3&);
bool SetGravityFactor(SceneObject&, float);
}
}
#endif
#endif
