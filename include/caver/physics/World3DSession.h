#ifndef CAVER_PHYSICS_WORLD3DSESSION_H
#define CAVER_PHYSICS_WORLD3DSESSION_H

#include "../core/Vector3.h"
#include "../core/Quaternion.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace Caver {

class Navigation3D;
#ifdef CAVER_NAVIGATION_BAKER
struct NavigationGeometry3D;
#endif


enum class Body3DMotionType {
    Static = 0,
    Dynamic = 1,
    Kinematic = 2
};

enum class Body3DShapeType {
    Box = 0,
    Capsule = 1,
    Sphere = 2,
    Mesh = 3
};

struct RaycastHit3D {
    bool hit = false;
    Vector3 point;
    Vector3 normal;
    float distance = 0.0f;
    float fraction = 1.0f;
    uint64_t bodyId = 0;
    void* userData = nullptr;
};

struct OverlapHit3D {
    uint64_t bodyId = 0;
    void* userData = nullptr;
    Vector3 contactPoint;
    Vector3 normal;
    float penetrationDepth = 0.0f;
};

struct GroundNavigationSettings3D {
    float radius = 12.0f;
    float stepHeight = 8.0f;
    float maxDrop = 18.0f;
    float minFloorNormalY = 0.7071f;
    uint32_t mask = 0xFFFFFFFFu;
};

struct Character3DSettings {
    Body3DShapeType shapeType = Body3DShapeType::Capsule;
    float radius = 0.4f;
    float halfHeight = 0.5f;
    Vector3 halfExtents{0.4f, 0.9f, 0.4f};
    float mass = 70.0f;
    float maxSlopeAngleDeg = 45.0f;
    float stepHeight = 0.35f;
    float floorSnapLength = 0.2f;
    float wallMinSlideAngleDeg = 15.0f;
    int maxSlides = 4;
    bool floorStopOnSlope = true;
    bool floorBlockOnWall = true;
    bool slideOnCeiling = true;
    uint32_t layer = 2;
    uint32_t mask = 0xFFFFFFFFu;
    void* userData = nullptr;
};

struct Character3DResult {
    bool collided = false;
    bool onFloor = false;
    bool onWall = false;
    bool onCeiling = false;
    Vector3 position;
    Vector3 velocity;
    Vector3 realVelocity;
    Vector3 floorNormal{0.0f, 1.0f, 0.0f};
    Vector3 wallNormal{0.0f, 0.0f, 0.0f};
    Vector3 ceilingNormal{0.0f, -1.0f, 0.0f};
    Vector3 platformDelta{0.0f, 0.0f, 0.0f};
    uint64_t floorBodyId = 0;
};

class World3DSession {
public:
    World3DSession();
    ~World3DSession();

    World3DSession(const World3DSession&) = delete;
    World3DSession& operator=(const World3DSession&) = delete;

    // World configuration & stepping
    void SetGravity(const Vector3& gravity);
    Vector3 GetGravity() const;
#if !defined(CAVER_ORIGINAL)
    struct RuntimeCounts {
        std::size_t rigidBodies;
        std::size_t characters;
    };
    RuntimeCounts GetRuntimeCounts() const;
#endif
    void Step(float dt);
    void OptimizeBroadPhase();

    // Body creation & destruction (returns opaque non-zero handle, 0 on failure)
    uint64_t CreateStaticMeshBody(const float* vertices,
                                  size_t vertexCount,
                                  const uint32_t* indices,
                                  size_t indexCount,
                                  const Vector3& position = Vector3(0.0f, 0.0f, 0.0f),
                                  uint32_t layer = 1,
                                  void* userData = nullptr);

    uint64_t CreateStaticMeshBody(const std::vector<Vector3>& vertices,
                                  const std::vector<uint32_t>& indices,
                                  const Vector3& position = Vector3(0.0f, 0.0f, 0.0f),
                                  uint32_t layer = 1,
                                  void* userData = nullptr);

    uint64_t CreateBoxBody(const Vector3& halfExtents,
                           const Vector3& position,
                           const Quaternion& rotation,
                           Body3DMotionType motionType,
                           float mass = 1.0f,
                           uint32_t layer = 2,
                           void* userData = nullptr);

    uint64_t CreateCapsuleBody(float radius,
                               float halfHeight,
                               const Vector3& position,
                               const Quaternion& rotation,
                               Body3DMotionType motionType,
                               float mass = 1.0f,
                               uint32_t layer = 2,
                               void* userData = nullptr);

    uint64_t CreateSphereBody(float radius,
                              const Vector3& position,
                              const Quaternion& rotation,
                              Body3DMotionType motionType,
                              float mass = 1.0f,
                              uint32_t layer = 2,
                              void* userData = nullptr);

    void DestroyBody(uint64_t bodyId);
    bool HasBody(uint64_t bodyId) const;

    // Body state
    void SetBodyTransform(uint64_t bodyId, const Vector3& position, const Quaternion& rotation);
    void GetBodyTransform(uint64_t bodyId, Vector3* outPosition, Quaternion* outRotation) const;
    void SetBodyVelocity(uint64_t bodyId, const Vector3& linearVel, const Vector3& angularVel = Vector3(0.0f, 0.0f, 0.0f));
    void GetBodyVelocity(uint64_t bodyId, Vector3* outLinearVel, Vector3* outAngularVel = nullptr) const;
    void AddForce(uint64_t bodyId, const Vector3& force);
    void AddImpulse(uint64_t bodyId, const Vector3& impulse);
    void SetBodyGravityFactor(uint64_t bodyId, float factor);
    void SetBodyLayer(uint64_t bodyId, uint32_t layer);
    uint32_t GetBodyLayer(uint64_t bodyId) const;
    void* GetBodyUserData(uint64_t bodyId) const;

    // Spatial queries
    RaycastHit3D Raycast3D(const Vector3& origin,
                           const Vector3& dir,
                           float maxDist,
                           uint32_t mask = 0xFFFFFFFFu,
                           uint64_t ignoreBodyId = 0) const;

    std::vector<OverlapHit3D> OverlapSphere(const Vector3& center,
                                            float radius,
                                            uint32_t mask = 0xFFFFFFFFu,
                                            uint64_t ignoreBodyId = 0) const;
    float SweepStaticSphere(const Vector3& origin, const Vector3& motion,
                            float radius, uint64_t ignoreBodyId = 0) const;
    bool ProbeGroundStep(const Vector3& foot, float x, float z,
                         const GroundNavigationSettings3D& settings, Vector3& next) const;
    std::vector<Vector3> FindGroundPath(const Vector3& foot, const Vector3& goal,
                                       const GroundNavigationSettings3D& settings) const;
    Navigation3D* Navigation(bool create = false);
    const Navigation3D* Navigation() const;
#ifdef CAVER_NAVIGATION_BAKER
    NavigationGeometry3D CaptureNavigationGeometry() const;
#endif
    void AppendCapsuleHits(const Vector3& start, const Vector3& end, float radius,
                           const void* ignoredCharacter, std::vector<OverlapHit3D>& hits) const;

    // Character controller (JPH::CharacterVirtual + Godot MoveAndSlide semantics)
    uint64_t CreateCharacter(const Vector3& position, const Character3DSettings& settings);
    void DestroyCharacter(uint64_t charId);
    bool HasCharacter(uint64_t charId) const;

    // Scene/world thread only. Exclude a particular live rigid body from
    // a character's locomotion contacts (not damage/spatial queries or other
    // bodies' rigid collisions). Exclusions expire with either participant.
    bool SetCharacterBodyCollisionIgnored(uint64_t charId, uint64_t bodyId, bool ignored);


    void SetCharacterPosition(uint64_t charId, const Vector3& position);
    Vector3 GetCharacterPosition(uint64_t charId) const;
    void SetCharacterVelocity(uint64_t charId, const Vector3& velocity);
    Vector3 GetCharacterVelocity(uint64_t charId) const;

    Character3DResult MoveAndSlide(uint64_t charId, const Vector3& velocity, float dt);

    bool IsCharacterOnFloor(uint64_t charId) const;
    Vector3 GetCharacterFloorNormal(uint64_t charId) const;
    bool IsCharacterOnWall(uint64_t charId) const;
    Vector3 GetCharacterWallNormal(uint64_t charId) const;
    bool IsCharacterOnCeiling(uint64_t charId) const;
    Vector3 GetCharacterPlatformDelta(uint64_t charId) const;

private:
    struct Impl;
    Impl* m_impl;
};

} // namespace Caver

#endif // CAVER_PHYSICS_WORLD3DSESSION_H
