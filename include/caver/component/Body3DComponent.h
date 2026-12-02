#ifndef CAVER_BODY3DCOMPONENT_H
#define CAVER_BODY3DCOMPONENT_H

#include "Component.h"
#include "../physics/World3DSession.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace Caver {

enum class Body3DMode {
    Static = 0,
    Dynamic = 1,
    Kinematic = 2,
    Character = 3
};

class Body3DComponent : public Component {
public:
    Body3DComponent();
    virtual ~Body3DComponent();

    static Body3DComponent* Create();
    static long Interface();

    virtual Body3DComponent* Clone() const override;
    void InitWithComponent(const Body3DComponent* other);

    virtual void LoadFromProtobufMessage(const Proto::Component& message) override;
    virtual void SaveToProtobufMessage(Proto::Component* message) const override;
    virtual bool ShouldSave() override;

    virtual void Prepare() override;
    virtual void FinishLoad() override;

    virtual void GetBindings(std::vector<Binding>* bindings) override;
    virtual void GetEnumValuesForBindedProperty(int property, std::vector<BindingValue>* values) override;
    virtual BindingValue ValueForBindedProperty(int property) override;
    virtual void SetValueForBindedProperty(int property, const BindingValue& value) override;
    virtual void PerformBindedAction(int action) override;

    virtual bool ImplementsInterface(long interfaceId) override;
    virtual void RegisterInterfaces(ComponentManager* manager) override;
    virtual bool RequiresUpdate() const override;
    virtual void Update(float deltaTime) override;
    virtual std::string className() const override;

    // World session binding
    void SetWorldSession(World3DSession* session);
    World3DSession* GetWorldSession() const { return m_worldSession; }

    // Mode & shape configuration
    void SetMode(Body3DMode mode);
    Body3DMode GetMode() const { return m_mode; }

    void SetShapeBox(const Vector3& halfExtents);
    void SetShapeCapsule(float radius, float halfHeight);
    void SetShapeSphere(float radius);
    void SetShapeMesh(const float* vertices, size_t vertexCount,
                      const uint32_t* indices, size_t indexCount);

    Body3DShapeType GetShapeType() const { return m_shapeType; }

    void AnchorCharacterToBounds(bool fitCapsule);
    Vector3 CharacterFootPosition() const;
    void SetCharacterUnitScale(float scale);
    float CharacterRadius() const;
    float CharacterStepHeight() const { return m_characterSettings.stepHeight * m_characterUnitScale; }
    Vector3 CharacterCenterPosition() const;
    void SetRuntimeOnly() { m_runtimeOnly = true; }

    // Physics parameters
    void SetGravity(const Vector3& gravity);
    Vector3 GetGravity() const { return m_gravity; }

    void SetGravityEnabled(bool enabled) { m_gravityEnabled = enabled; }
    bool IsGravityEnabled() const { return m_gravityEnabled; }

    void SetAutoUpdate(bool autoUpdate) { m_autoUpdate = autoUpdate; }
    bool IsAutoUpdate() const { return m_autoUpdate; }

    void SetVelocity(const Vector3& velocity);
    Vector3 GetVelocity() const { return m_velocity; }

    void SetMass(float mass);
    float GetMass() const { return m_mass; }

    void SetCollisionLayer(uint32_t layer);
    uint32_t GetCollisionLayer() const { return m_collisionLayer; }

    void SetCollisionMask(uint32_t mask);
    uint32_t GetCollisionMask() const { return m_collisionMask; }

    Character3DSettings& CharacterSettings() { return m_characterSettings; }
    const Character3DSettings& CharacterSettings() const { return m_characterSettings; }

    // Character movement (Godot CharacterBody3D::move_and_slide semantics)
    Character3DResult MoveAndSlide(float dt);
    Character3DResult MoveAndSlide(const Vector3& velocity, float dt);

    bool IsOnFloor() const { return m_lastResult.onFloor; }
    Vector3 GetFloorNormal() const { return m_lastResult.floorNormal; }
    bool IsOnWall() const { return m_lastResult.onWall; }
    Vector3 GetWallNormal() const { return m_lastResult.wallNormal; }
    bool IsOnCeiling() const { return m_lastResult.onCeiling; }
    Vector3 GetCeilingNormal() const { return m_lastResult.ceilingNormal; }
    Vector3 GetPlatformDelta() const { return m_lastResult.platformDelta; }
    Vector3 GetRealVelocity() const { return m_lastResult.realVelocity; }

    // Direct body handle & sync
    uint64_t GetBodyId() const { return m_handleId; }
    void RebuildBody();
    void DestroyBody();
    void SyncFromSceneObject();
    void SyncToSceneObject();

private:
    float CharacterHalfHeight() const;
    void ResolveCharacterSpawnContact();
    void ApplyScenePosition(const Vector3& position);

    World3DSession* m_worldSession;
    uint64_t m_handleId;
    Body3DMode m_mode;
    Body3DShapeType m_shapeType;

    Vector3 m_halfExtents;
    float m_radius;
    float m_halfHeight;
    std::vector<Vector3> m_meshVertices;
    std::vector<uint32_t> m_meshIndices;

    Vector3 m_gravity;
    Vector3 m_velocity;
    float m_mass;
    uint32_t m_collisionLayer;
    uint32_t m_collisionMask;
    bool m_gravityEnabled;
    bool m_autoUpdate;
    bool m_anchorToBounds = false;
    bool m_fitCapsuleToBounds = false;
    bool m_runtimeOnly = false;
    bool m_resolveSpawnContact = false;
    float m_characterOffsetY = 0.0f;
    float m_characterUnitScale = 1.0f;

    Character3DSettings m_characterSettings;
    Character3DResult m_lastResult;
};

} // namespace Caver

#endif // CAVER_BODY3DCOMPONENT_H
