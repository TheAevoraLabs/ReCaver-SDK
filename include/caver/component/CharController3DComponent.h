#ifndef CAVER_CHARCONTROLLER3DCOMPONENT_H
#define CAVER_CHARCONTROLLER3DCOMPONENT_H

#include "Component.h"
#include "Body3DComponent.h"
#include "../core/Vector3.h"

#include <boost/intrusive_ptr.hpp>
#include <string>
#include <vector>

namespace Caver {

class CameraController;
class AnimKeysNode;
class CharControllerComponent;
class CharAnimControllerComponent;
class DamageComponent;
class ModelComponent;
class SceneObject;
class SwingableWeaponComponent;

struct CharController3DInput {
    float moveX = 0.0f;
    float moveY = 0.0f;
    float lookX = 0.0f;
    float lookY = 0.0f;
    bool jump = false;
    bool attack = false;
    bool magic = false;
};

class CharController3DComponent : public Component {
public:
    CharController3DComponent();
    virtual ~CharController3DComponent();

    static CharController3DComponent* Create();
    static long Interface();

    virtual CharController3DComponent* Clone() const override;
    void InitWithComponent(const CharController3DComponent* other);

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
    virtual bool HandleMessage(int message, void* data) override;
    virtual std::string className() const override;

    // Input fallback when PlayerInput is not driving directly
    void SetInputState(const CharController3DInput& input) { m_fallbackInput = input; m_useFallbackInput = true; }
    void ClearInputOverride() { m_useFallbackInput = false; }

    // Configuration
    void SetMoveSpeed(float speed) { m_moveSpeed = speed; }
    float GetMoveSpeed() const { return m_moveSpeed; }

    void SetFastRunSpeed(float speed) { m_fastRunSpeed = speed; }
    float GetFastRunSpeed() const { return m_fastRunSpeed; }

    void SetFastRunAcceleration(float accel) { m_fastRunAcceleration = accel; }
    float GetFastRunAcceleration() const { return m_fastRunAcceleration; }

    void SetFastRunDragThreshold(float threshold) { m_fastRunDragThreshold = threshold; }
    float GetFastRunDragThreshold() const { return m_fastRunDragThreshold; }

    bool IsFastRunning() const { return m_isFastRunning; }
    bool IsGrounded() const { return m_grounded; }

    void SetAcceleration(float accel) { m_acceleration = accel; }
    float GetAcceleration() const { return m_acceleration; }

    void SetDeceleration(float decel) { m_deceleration = decel; }
    float GetDeceleration() const { return m_deceleration; }

    void SetGravity(float gravity) { m_gravity = gravity; }
    float GetGravity() const { return m_gravity; }

    void SetJumpSpeed(float jumpSpeed) { m_jumpSpeed = jumpSpeed; }
    float GetJumpSpeed() const { return m_jumpSpeed; }

    void SetTurnSpeed(float turnSpeed) { m_turnSpeed = turnSpeed; }
    float GetTurnSpeed() const { return m_turnSpeed; }

    void SetLookSensitivity(float sens) { m_lookSensitivity = sens; }
    float GetLookSensitivity() const { return m_lookSensitivity; }

    void SetAttackConfig(float rangeOffset, float radius, int damage, float cooldown);
    void SetYaw(float yaw) { m_yaw = yaw; }
    float GetYaw() const { return m_yaw; }
    Vector3 GetVelocity() const { return m_velocity; }

    void PerformAttack();
    void RequestAttack();
    void ResetMovement();

private:
    enum class AirPose { Grounded, Jump, AirJump, Fall };

    CameraController* ResolveCameraController() const;
    Body3DComponent* ResolveBody3D();
    ModelComponent* ResolveModelComponent();
    void ApplyYawToModel();
    bool BeginAttack(CharControllerComponent& character, CharAnimControllerComponent& animation);
    void UpdateAttackCollision(float previousTime);
    void ClearAttack(bool interrupted);
    void ApplyAttackHits(const std::vector<OverlapHit3D>& hits, DamageComponent* damage);
    Character3DResult StepMovement(Body3DComponent& body, float targetX, float targetZ,
                                   bool heldJump, bool canJump, bool canAirJump, float dt);
    void UpdateLocomotionPose(CharAnimControllerComponent& animation, float speed);

    boost::intrusive_ptr<Body3DComponent> m_body;
    boost::intrusive_ptr<ModelComponent> m_model;
    boost::intrusive_ptr<AnimKeysNode> m_attackClip;
    boost::intrusive_ptr<SwingableWeaponComponent> m_attackWeapon;
    std::vector<boost::intrusive_ptr<SceneObject>> m_hitObjects;
    Vector3 m_previousBladeTip;

    Vector3 m_velocity;
    float m_yaw;
    float m_moveSpeed;
    float m_fastRunSpeed = 320.0f;
    float m_fastRunAcceleration = 2400.0f;
    float m_fastRunDragThreshold = 0.84f;
    bool m_isFastRunning = false;
    float m_acceleration;
    float m_deceleration;
    float m_gravity;
    float m_jumpSpeed;
    float m_turnSpeed;
    float m_lookSensitivity;

    float m_attackOffset;
    float m_attackHeightOffset;
    float m_attackRadius;
    float m_attackCooldown;
    float m_attackTimer;
    int m_attackDamage;

    float m_magicCooldown;
    float m_magicTimer;
    float m_attackBuffer = 0.0f;
    float m_comboTimeout = 0.0f;
    float m_hitStart = 0.0f;
    float m_hitEnd = 0.0f;
    unsigned m_nextAttack = 0;
    bool m_hasPreviousBladeTip = false;
    float m_jumpBuffer = 0.0f;
    float m_jumpHoldRemaining = 0.0f;
    float m_airTime = 0.0f;
    bool m_grounded = false;
    bool m_groundJumpAvailable = false;
    bool m_usedAirJump = false;
    AirPose m_airPose = AirPose::Grounded;
    AirPose m_appliedAirPose = AirPose::Grounded;
    CharAnimControllerComponent* m_poseController = nullptr;

    bool m_prevJump;
    bool m_prevAttack;
    bool m_prevMagic;

    bool m_useFallbackInput;
    CharController3DInput m_fallbackInput;
};

} // namespace Caver

#endif // CAVER_CHARCONTROLLER3DCOMPONENT_H
