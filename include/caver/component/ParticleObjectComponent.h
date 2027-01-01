#ifndef CAVER_PARTICLEOBJECTCOMPONENT_H
#define CAVER_PARTICLEOBJECTCOMPONENT_H

#include "caver/core/NativeLayout.h"
#include "Component.h"
#include "ComponentOutlet.h"
#include "ParticleEmitterComponent.h"
#include "../physics/PhysicsObjectState.h"

namespace Caver {

class ParticleObjectComponent : public Component {
public:
    static std::string ClassName();
    ParticleObjectComponent();
    virtual ~ParticleObjectComponent();

    static ParticleObjectComponent* Create();
    static long Interface();

    virtual Component* Clone() const;
    void InitWithComponent(const ParticleObjectComponent* other);
    virtual void LoadFromProtobufMessage(const Proto::Component& message);
    virtual void SaveToProtobufMessage(Proto::Component* message) const;
    virtual bool ShouldSave();
    virtual void Prepare();
    virtual void GetBindings(std::vector<Binding>* bindings);
    virtual void GetEnumValuesForBindedProperty(
        int property, std::vector<BindingValue>* values);
    virtual BindingValue ValueForBindedProperty(int property);
    virtual void SetValueForBindedProperty(
        int property, const BindingValue& value);
    virtual void PerformBindedAction(int action);
    virtual bool ImplementsInterface(long interfaceId);
    virtual void RegisterInterfaces(ComponentManager* manager);
    virtual bool RequiresUpdate() const;
    virtual void Update(float deltaTime);
    virtual bool HandleMessage(int message, void* data);
    virtual std::string className() const;

    void HandleGroundCollision(const CollisionMessageData& data);
    void SetModel(ModelComponent* model);
    void setVelocity(const Vector3& velocity);

    ComponentOutlet<ModelComponent> m_modelOutlet; // +104
    PhysicsObjectState m_physicsState;             // +128
};

#if defined(CAVER_ORIGINAL)
static_assert(sizeof(ParticleObjectComponent) == CAVER_LAYOUT_VALUE(0x118, 212),
              "ParticleObjectComponent size must be 280 bytes");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(ParticleObjectComponent) == CAVER_LAYOUT_VALUE(0x118, 212),
              "ParticleObjectComponent size must be 280 bytes");
#endif

} // namespace Caver

#endif
