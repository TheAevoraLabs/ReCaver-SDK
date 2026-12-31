#ifndef CAVER_ENTITYACTIONCOMPONENT_H
#define CAVER_ENTITYACTIONCOMPONENT_H

#include "caver/core/NativeLayout.h"
#include "Component.h"
#include "../scripting/Program.h"
#include <boost/shared_ptr.hpp>

namespace Caver {

class EntityActionComponent : public Component {
public:
    static std::string ClassName();
    EntityActionComponent();
    virtual ~EntityActionComponent();

    static EntityActionComponent* Create();
    static long Interface();

    virtual Component* Clone() const;
    void InitWithComponent(const EntityActionComponent* other);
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
    virtual int componentCategories() const;
    virtual bool ImplementsInterface(long interfaceId);
    virtual void RegisterInterfaces(ComponentManager* manager);
    virtual void Update(float deltaTime);
    virtual bool HandleMessage(int message, void* data);
    virtual std::string className() const;

    void Perform();
    bool IsFinished();

    Program m_onActivate;                              // +104
    boost::shared_ptr<ProgramState> m_programState;   // +160
    float m_elapsed;                                  // +176
};

// Golden aarch64 NDK-libc++ layout anchor; MSVC STL member sizes differ,
// so this assert is Android/Linux-only (the Windows build is self-consistent
// under MSVC STL and does not claim golden byte-layout parity).
#if defined(CAVER_ORIGINAL)
static_assert(sizeof(EntityActionComponent) == CAVER_LAYOUT_VALUE(0xB8, 96),
              "EntityActionComponent size must be 184 bytes");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(EntityActionComponent) == CAVER_LAYOUT_VALUE(0xB8, 96),
              "EntityActionComponent size must be 184 bytes");
#endif

} // namespace Caver

#endif
