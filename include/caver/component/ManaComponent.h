#ifndef CAVER_MANACOMPONENT_H
#define CAVER_MANACOMPONENT_H

#include "caver/core/NativeLayout.h"
#include "Component.h"

namespace Caver {

class ManaComponent : public Component {
public:
    static std::string ClassName();
    ManaComponent();
    virtual ~ManaComponent();

    static long Interface();
    virtual Component* Clone() const;
    using Component::InitWithComponent;
    void InitWithComponent(const ManaComponent* other);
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
    virtual void Update(float deltaTime);
    virtual int componentCategories() const;
    virtual bool ImplementsInterface(long interfaceId);
    virtual void RegisterInterfaces(ComponentManager* manager);
    virtual std::string className() const;

    void GainMana(int amount);

    int m_maxMana;          // +104
    int m_mana;             // +108
    int m_regenerationRate; // +112
    float m_regenerationTimer; // +116
    float m_eventTimer;     // +120
};

#if defined(CAVER_ORIGINAL)
static_assert(sizeof(ManaComponent) == CAVER_LAYOUT_VALUE(0x80, 76),
              "ManaComponent size must be 128 bytes");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(ManaComponent) == CAVER_LAYOUT_VALUE(0x80, 76),
              "ManaComponent size must be 128 bytes");
#endif

} // namespace Caver

#endif
