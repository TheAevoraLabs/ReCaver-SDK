#ifndef CAVER_MONSTERAI3DCOMPONENT_H
#define CAVER_MONSTERAI3DCOMPONENT_H

#include "Component.h"
#include "Body3DComponent.h"
#include "../core/Vector3.h"
#include "../scripting/Program.h"

#include <boost/intrusive_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <string>
#include <vector>

namespace Caver {

class ModelComponent;
class SceneObject;
class ProgramState;
class AnimationControllerComponent;
class KeyframeAnimationComponent;

enum class MonsterAI3DState {
    Idle = 0,
    Chase = 1,
    Strafe = 2,
    Attack = 3,
    Leap = 4,
    Dead = 5,
    Windup = 6,
    Charge = 7,
    Stunned = 8,
    Swoop = 9,
    Hop = 10,
    Retreat = 11
};

enum class MonsterAI3DArchetype {
    GroundWalker = 0,
    FlyingBat = 1,
    Bouncer = 2,
    Charger = 3,
    Shooter = 4,
    Snapping = 5,
    Static = 6,
    Skelly = 7,
    Generic = 8,
    LuaDriven = 9,
    Turret = 10
};

class MonsterAI3DComponent : public Component {
public:
    MonsterAI3DComponent();
    virtual ~MonsterAI3DComponent();

    static MonsterAI3DComponent* Create();
    static long Interface();

    virtual MonsterAI3DComponent* Clone() const override;
    void InitWithComponent(const MonsterAI3DComponent* other);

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

    // Facing & targeting
    void LookAt(const Vector3& targetPos, float turnRate = 0.0f);
    void LookAtObject(SceneObject* target, float turnRate = 0.0f);
    void SetTargetTag(const std::string& tag) { m_targetTag = tag; }
    SceneObject* FindTarget() const;
    SceneObject* DetectedTarget() const;
    void SetTargetIdentifier(const std::string& identifier);
    bool CanSee(const SceneObject& target) const;
    bool TryAttack(SceneObject& target);
    bool SetMoveIntent(const Vector3& velocity);
    bool MoveToward(const Vector3& goal, float speed);
    bool Jump(float impulse);
    float UnitScale() const { return m_unitScale; }
    float ChaseSpeed() const { return m_chaseSpeed; }
    float DetectRange() const { return m_detectRange; }
    float AttackRange() const { return m_attackRange; }

    // 3D abilities
    void TriggerVoidBlink(const Vector3& destination);
    void TriggerLeap(const Vector3& targetPos, float horizontalSpeed = 10.0f, float verticalImpulse = 9.0f);
    void PerformSlam(float radius, int damage);

    // Configuration
    void SetArchetype(MonsterAI3DArchetype archetype) { m_archetype = archetype; }
    void SetArchetypeInt(int archetype) { m_archetype = static_cast<MonsterAI3DArchetype>(archetype); }
    MonsterAI3DArchetype GetArchetype() const { return m_archetype; }
    void SetDetectRange(float range) { m_detectRange = range; }
    void SetAttackRange(float range) { m_attackRange = range; }
    void SetPreferredRange(float range) { m_preferredRange = range; }
    void SetBackAwayRange(float range) { m_backAwayRange = range; }
    void SetChaseSpeed(float speed) { m_chaseSpeed = speed; }
    void SetStrafeSpeed(float speed) { m_strafeSpeed = speed; }
    void SetTurnSpeed(float speed) { m_turnSpeed = speed; }
    void SetAttackDamage(int damage) { m_attackDamage = damage; }
    void SetAttackCooldown(float cooldown) { m_attackCooldown = cooldown; }
    void SetGravity(float gravity) { m_gravity = gravity; }
    void SetProjectileTemplate(const std::string& templateName) { m_projectileTemplate = templateName; }
    void SetProjectileSpeed(float speed) { m_projectileSpeed = speed; }
    void SetChargeSpeed(float speed) { m_chargeSpeed = speed; }
    void SetChargeWindup(float seconds) { m_chargeWindup = seconds; }
    void SetChargeStunDuration(float seconds) { m_chargeStunDuration = seconds; }
    void SetHoverHeight(float height) { m_hoverHeight = height; }
    void SetHoverAmplitude(float amp) { m_hoverAmplitude = amp; }
    void SetHoverFrequency(float freq) { m_hoverFrequency = freq; }
    void SetHopSpeed(float speed) { m_hopSpeed = speed; }
    void SetHopVerticalImpulse(float impulse) { m_hopImpulse = impulse; }
    void SetHopInterval(float interval) { m_hopInterval = interval; }
    void SetLeapInterval(float interval) { m_leapInterval = interval; }

    MonsterAI3DState GetState() const { return m_state; }
    void SetScriptAnimationOverride(bool enabled) { m_scriptAnimationOverride = enabled; }
    float GetYaw() const { return m_yaw; }

#if defined(RUBY_CAVER) && RUBY_CAVER
    struct RuntimeNavigation {
        Vector3 moveIntent;
        Vector3 moveGoal;
        std::size_t nextWaypoint;
        std::size_t waypointCount;
        bool hasMoveGoal;
        bool luaStarted;
    };
    RuntimeNavigation GetRuntimeNavigation() const {
        return {m_moveIntent, m_moveGoal, m_nextWaypoint, m_path.size(), m_hasMoveGoal, m_behaviorStarted};
    }
#endif

    // Lua callback hooks
    Program m_onAggro;
    Program m_onAttack;
    Program m_onSlam;
    Program m_onHurt;
    Program m_onDeath;

private:
    Body3DComponent* ResolveBody3D();
    ModelComponent* ResolveModelComponent();
    void ApplyYawToModel();
    boost::shared_ptr<ProgramState> ExecuteProgram(const Program& prog);
    void ApplyDamageToObject(SceneObject* target, int damage);
    void SteerGround(const Vector3& goal, float speed, bool route);
    void UpdateAnimation(float deltaTime);
    void UpdateIdle3D(float deltaTime);
    GroundNavigationSettings3D NavigationSettings() const;
    void SpawnProjectileToward(const Vector3& targetPos);
    void UpdateFlyingBat(float deltaTime, SceneObject* target, Body3DComponent* body);
    void UpdateGroundArchetype(float deltaTime, SceneObject* target, bool onFloor, bool onWall);
    void UpdateCharger(float deltaTime, SceneObject* target, bool onWall);
    void UpdateBouncer(float deltaTime, SceneObject* target, bool onFloor);
    void UpdateShooter(float deltaTime, SceneObject* target);
    void UpdateStationary(float deltaTime, SceneObject* target);

    boost::intrusive_ptr<Body3DComponent> m_body;
    boost::intrusive_ptr<ModelComponent> m_model;

    MonsterAI3DState m_state;
    MonsterAI3DArchetype m_archetype;
    std::string m_targetTag;
    std::string m_projectileTemplate;
    Vector3 m_velocity;
    Vector3 m_chargeDir;
    float m_yaw;
    float m_pitch;
    float m_turnSpeed;
    float m_gravity;

    float m_detectRange;
    float m_attackRange;
    float m_preferredRange;
    float m_backAwayRange;
    float m_chaseSpeed;
    float m_strafeSpeed;
    float m_strafeTimer;
    int m_strafeDir;

    int m_attackDamage;
    float m_attackCooldown;
    float m_attackTimer;
    float m_stateTimer;
    float m_leapTimer;
    float m_leapInterval;
    float m_phaseOffset;
    float m_elapsedTime;
    float m_baseHoverY;
    bool m_hoverYInitialized;

    float m_projectileSpeed;
    float m_chargeSpeed;
    float m_chargeWindup;
    float m_chargeStunDuration;
    float m_hoverHeight;
    float m_hoverAmplitude;
    float m_hoverFrequency;
    float m_hopSpeed;
    float m_hopImpulse;
    float m_hopInterval;

    bool m_aggroFired;
    bool m_deathFired;
    float m_unitScale = 1.0f;
    bool m_canLeap = false;
    Program m_behavior;
    boost::weak_ptr<ProgramState> m_behaviorState;
    bool m_behaviorStarted = false;
    Vector3 m_moveIntent{0, 0, 0};
    bool m_hasMoveGoal = false;
    Vector3 m_moveGoal{0, 0, 0};
    float m_moveGoalSpeed = 0.0f;
    float m_repathTimer = 0.0f;
    uint64_t m_navigationRevision = 0;
    int m_idleStyle = 0;
    float m_idleRadius = 0;
    float m_idleSpeed = 0;
    float m_idleInterval = 2.5f;
    float m_idleTimer = 0;
    float m_seenTimer = 0;
    unsigned m_idleStep = 0;
    bool m_idleInitialized = false;
    Vector3 m_idleHome{0, 0, 0};
    Vector3 m_idleGoal{0, 0, 0};
    Vector3 m_pathGoal{0, 0, 0};
    std::vector<Vector3> m_path;
    size_t m_nextWaypoint = 0;
    boost::intrusive_ptr<AnimationControllerComponent> m_animationController;
    std::vector<boost::intrusive_ptr<KeyframeAnimationComponent>> m_animations;
    bool m_scriptAnimationOverride = false;
};

} // namespace Caver

#endif // CAVER_MONSTERAI3DCOMPONENT_H
