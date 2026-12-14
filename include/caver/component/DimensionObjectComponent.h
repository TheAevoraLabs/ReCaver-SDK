// Recovered from libswordigo.so (1.4.13) evidence — vtable
// _ZTVN5Caver24DimensionObjectComponentE at 0x61F5C0 (address point 0x61F5D0).
// sizeof 0x68 (104 bytes, identical to Component).
#ifndef CAVER_DIMENSIONOBJECTCOMPONENT_H
#define CAVER_DIMENSIONOBJECTCOMPONENT_H

#include "caver/core/NativeLayout.h"
#include <string>
#include "Component.h"

namespace Caver {

class DimensionObjectComponent : public Component {
public:
    static std::string ClassName();
    DimensionObjectComponent();
    virtual ~DimensionObjectComponent();

    static DimensionObjectComponent* Create();
    static long Interface();

    virtual Component* Clone() const;
    void InitWithComponent(const DimensionObjectComponent* other);

    virtual void Prepare();
    virtual void LoadFromProtobufMessage(const Proto::Component& message);
    // 0x378F28: thunk to Component::SaveToProtobufMessage — this class
    // saves nothing of its own.
    virtual void SaveToProtobufMessage(Proto::Component* message) const;
    virtual void GetBindings(std::vector<Binding>* bindings);
    virtual void GetEnumValuesForBindedProperty(int property, std::vector<BindingValue>* values);
    virtual BindingValue ValueForBindedProperty(int property);
    virtual void SetValueForBindedProperty(int property, const BindingValue& value);
    virtual void PerformBindedAction(int action);
    virtual bool ShouldSave();

    virtual bool ImplementsInterface(long interfaceId);
    virtual void RegisterInterfaces(ComponentManager* manager);
    virtual std::string className() const;
};

#if defined(CAVER_ORIGINAL)
static_assert(sizeof(DimensionObjectComponent) == 0x68,
              "DimensionObjectComponent sizeof must be 104 bytes");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(DimensionObjectComponent) == CAVER_LAYOUT_VALUE(0x68, 56),
              "DimensionObjectComponent sizeof must be 104 bytes");
#endif

} // namespace Caver

#endif // CAVER_DIMENSIONOBJECTCOMPONENT_H
