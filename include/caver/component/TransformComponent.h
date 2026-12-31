#ifndef CAVER_TRANSFORMCOMPONENT_H
#define CAVER_TRANSFORMCOMPONENT_H

#include "caver/core/NativeLayout.h"
#include "Component.h"
#include "../core/Matrix4.h"

namespace Caver {

// Recovered from libswordigo.so (1.4.13) evidence — vtable _ZTVN5Caver18TransformComponentE
// at 0x61BC28 (sizeof 0xA8 = 168 bytes).
class TransformComponent : public Component {
public:
    static std::string ClassName();
    TransformComponent();
    virtual ~TransformComponent();

    static TransformComponent* Create();
    static long Interface();

    virtual TransformComponent* Clone() const override;
    void InitWithComponent(const TransformComponent* other);

    virtual void LoadFromProtobufMessage(const Proto::Component& message) override;
    virtual void SaveToProtobufMessage(Proto::Component* message) const override;
    virtual bool ShouldSave() override;

    virtual void GetBindings(std::vector<Binding>* bindings) override;
    virtual void GetEnumValuesForBindedProperty(int property, std::vector<BindingValue>* values) override;
    virtual BindingValue ValueForBindedProperty(int property) override;
    virtual void SetValueForBindedProperty(int property, const BindingValue& value) override;
    virtual void PerformBindedAction(int action) override;

    virtual bool ImplementsInterface(long interfaceId) override;
    virtual void RegisterInterfaces(ComponentManager* manager) override;
    virtual std::string className() const override;

    Matrix4 WorldMatrix();

    Matrix4 m_matrix; // +104 (0x68..0xA7)
};

#if defined(CAVER_ORIGINAL)
static_assert(sizeof(TransformComponent) == CAVER_LAYOUT_VALUE(168, 120), "TransformComponent size must be 168 bytes");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(TransformComponent) == CAVER_LAYOUT_VALUE(168, 120), "TransformComponent size must be 168 bytes");
#endif

} // namespace Caver

#endif // CAVER_TRANSFORMCOMPONENT_H
