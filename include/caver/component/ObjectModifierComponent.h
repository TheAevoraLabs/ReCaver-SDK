#ifndef CAVER_OBJECTMODIFIERCOMPONENT_H
#define CAVER_OBJECTMODIFIERCOMPONENT_H

#include "caver/core/NativeLayout.h"
#include "Component.h"
#include "ModelComponent.h"
#include <boost/intrusive_ptr.hpp>

namespace Caver {

class ComponentManager;
class EntityInfoComponent;

enum ObjectModifierType {
    ObjectModifierTypeNone = 0,
    ObjectModifierTypeFreeze = 1
};

class ObjectModifierComponent : public Component {
public:
    static std::string ClassName();
    ObjectModifierComponent();
    virtual ~ObjectModifierComponent();
    static ObjectModifierComponent* Create();
    static long Interface();
    virtual ObjectModifierComponent* Clone() const;
    void InitWithComponent(const ObjectModifierComponent* other);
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

    float ApplyModifier(ObjectModifierType type, float value, float duration);

    int m_modifierType; // +104
    float m_elapsed; // +108
    float m_duration; // +112
    float m_value; // +116
    boost::intrusive_ptr<ModelComponent> m_model; // +120
};

#if defined(CAVER_ORIGINAL)
static_assert(sizeof(ObjectModifierComponent) == CAVER_LAYOUT_VALUE(0x80, 76),
              "ObjectModifierComponent size must be 128 bytes");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(ObjectModifierComponent) == CAVER_LAYOUT_VALUE(0x80, 76),
              "ObjectModifierComponent size must be 128 bytes");
#endif

} // namespace Caver

#endif
