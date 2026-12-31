#ifndef CAVER_PROJECTILECONTROLLERCOMPONENT_H
#define CAVER_PROJECTILECONTROLLERCOMPONENT_H

#include "caver/core/NativeLayout.h"
#include "Component.h"
#include "../physics/PhysicsObjectState.h"
#include <boost/intrusive_ptr.hpp>

namespace Caver {

class DamageComponent;
class ComponentManager;

class ProjectileControllerComponent : public Component {
public:
    static std::string ClassName();
    ProjectileControllerComponent();
    virtual ~ProjectileControllerComponent();
    static ProjectileControllerComponent* Create();
    static long Interface();
    virtual ProjectileControllerComponent* Clone() const;
    void InitWithComponent(const ProjectileControllerComponent* other);
    virtual void LoadFromProtobufMessage(const Proto::Component& message);
    virtual void SaveToProtobufMessage(Proto::Component* message) const;
    virtual bool ShouldSave();
    virtual void GetBindings(std::vector<Binding>* bindings);
    virtual void GetEnumValuesForBindedProperty(int property,
                                                std::vector<BindingValue>* values);
    virtual BindingValue ValueForBindedProperty(int property);
    virtual void SetValueForBindedProperty(int property,
                                           const BindingValue& value);
    virtual void PerformBindedAction(int action);
    virtual void Prepare();
    virtual bool RequiresUpdate() const;
    virtual bool ImplementsInterface(long interfaceId);
    virtual void RegisterInterfaces(ComponentManager* manager);
    virtual std::string className() const;
    virtual void Update(float deltaTime);
    virtual bool HandleMessage(int message, void* data);

    void CreateBlast();
    void BreakOnTerrainImpact();

    bool m_alignObjectRotation; // +104
    bool m_breakOnGroundCollision; // +105
    char _pad106[6];
    boost::intrusive_ptr<DamageComponent> m_damage; // +112
};

#if defined(CAVER_ORIGINAL)
static_assert(sizeof(ProjectileControllerComponent) == CAVER_LAYOUT_VALUE(0x78, 68),
              "ProjectileControllerComponent size must be 120 bytes");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(ProjectileControllerComponent) == CAVER_LAYOUT_VALUE(0x78, 68),
              "ProjectileControllerComponent size must be 120 bytes");
#endif

} // namespace Caver

#endif
