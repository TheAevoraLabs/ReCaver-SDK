#ifndef CAVER_MONSTERDEATHCONTROLLERCOMPONENT_H
#define CAVER_MONSTERDEATHCONTROLLERCOMPONENT_H

#include "caver/core/NativeLayout.h"
#include <string>
#include <boost/intrusive_ptr.hpp>
#include <boost/shared_ptr.hpp>

#include "Component.h"
#include "ComponentOutlet.h"
#include "ModelComponent.h"
#include "ParticleEmitterComponent.h"

namespace Caver {

class CollisionShapeComponent;
class SceneObject;
class Vector2;
class Vector3;
struct Vector4;

// Forward-declared here only; the full definition lives in the .cpp
// translation unit that needs it. This component does not expose a
// public Model or MeshClipper type in the header.
class Model;

// Death dissolution controller. Attached to a monster SceneObject; on
// KillMonster() it slices the monster's mesh along a plane derived from
// the killing weapon's world position, launches the two slice fragments
// as independent physics objects, and dissolves the particle emitter.
//
// Primary vtable: _ZTVN5Caver31MonsterDeathControllerComponentE @0x605340
// IBindable secondary:    @0x6218A8
// IUpdateable secondary:  @0x6218E8
class MonsterDeathControllerComponent : public Component {
public:
    ParticleEmitterComponent* particleEmitter();

    static std::string ClassName();
    MonsterDeathControllerComponent();
    virtual ~MonsterDeathControllerComponent();

    // Factory (operator new(0xC0) + ctor, proven by Create() @0x350C88).
    static MonsterDeathControllerComponent* Create();
    // Interface token (self-referential function pointer, @0x376270).
    static long Interface();

    // vtable slot 2 — proven by Clone() @0x38DCD0.
    virtual MonsterDeathControllerComponent* Clone() const;
    // Non-virtual overload; vtable slot 3 keeps Component's base.
    void InitWithComponent(const MonsterDeathControllerComponent* other);

    virtual void LoadFromProtobufMessage(const Proto::Component& message);       // slot 4
    virtual void SaveToProtobufMessage(Proto::Component* message) const;         // slot 5
    virtual bool ShouldSave();                                                   // slot 6 — returns true
    virtual void Prepare();                                                      // slot 8 — empty body

    // IBindable slots: the golden does override these five, each with a
    // body that is a single tail branch into Component (0x38C7E4,
    // 0x38C7F0, 0x38C7FC, 0x38C808) except PerformBindedAction, which is
    // empty (0x38C814).
    virtual void GetBindings(std::vector<Binding>* bindings);
    virtual void GetEnumValuesForBindedProperty(int property,
                                                std::vector<BindingValue>* values);
    virtual BindingValue ValueForBindedProperty(int property);
    virtual void SetValueForBindedProperty(int property,
                                           const BindingValue& value);
    virtual void PerformBindedAction(int action);

    virtual bool ImplementsInterface(long interfaceId);                          // slot 20
    virtual void RegisterInterfaces(ComponentManager* manager);                  // slot 21
    virtual bool RequiresUpdate() const;                                         // slot 23 — returns true
    virtual void Update(float deltaTime);                                        // slot 25
    virtual bool HandleMessage(int message, void* data);                         // slot 26 — returns false
    virtual std::string className() const;                                       // slot 32

    // Public actions.
    void KillMonster(const boost::intrusive_ptr<SceneObject>& victim);
    void SliceMonster(const boost::intrusive_ptr<SceneObject>& victim,
                      const Vector4& plane);
    void Explode();

private:
    // Internal helpers.
    void FindOriginAndRadius();
    SceneObject* CreateSliceObject(const boost::shared_ptr<Model>& model,
                                   const Vector3& velocity);

    ComponentOutlet<ParticleEmitterComponent> m_particleEmitter;
    float m_localOriginX;
    float m_localOriginY;
    float m_localOriginZ;
    float m_sliceCenterX;
    float m_sliceCenterY;
    float m_worldOriginX;
    float m_worldOriginY;
    float m_worldOriginZ;
    float m_radius;
    float m_elapsedTime;
    float m_dissolveAlpha;
    char _pad172[4];  // Constructor clears the first byte. Meaning unresolved.
    boost::intrusive_ptr<SceneObject> m_victim;
    int m_state;      // 0 tracks the victim, 1 explodes, 2 dissolves.
};

#if defined(__ANDROID__) && defined(__arm__)
extern "C" __attribute__((visibility("default"))) unsigned recaver_armv7_monster_death_size();
#endif

#if defined(CAVER_ORIGINAL)
static_assert(sizeof(MonsterDeathControllerComponent) == CAVER_LAYOUT_VALUE(0xC0, 124),
              "monster death controller layout");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(MonsterDeathControllerComponent) == CAVER_LAYOUT_VALUE(0xC0, 124),
              "monster death controller layout");
#endif

} // namespace Caver

#endif // CAVER_MONSTERDEATHCONTROLLERCOMPONENT_H
