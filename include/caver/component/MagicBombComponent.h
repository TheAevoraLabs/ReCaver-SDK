#ifndef CAVER_MAGICBOMBCOMPONENT_H
#define CAVER_MAGICBOMBCOMPONENT_H

#include "caver/core/NativeLayout.h"
#include "SpellComponent.h"
#include "ModelComponent.h"
#include "../core/FloatColor.h"
#include <boost/intrusive_ptr.hpp>

namespace Caver {

class MagicExplosionComponent;

class MagicBombComponent : public SpellComponent {
public:
    static std::string ClassName();
    MagicBombComponent();
    virtual ~MagicBombComponent();
    static MagicBombComponent* Create();
    static long Interface();

    virtual Component* Clone() const;
    void InitWithComponent(const MagicBombComponent* other);
    virtual void LoadFromProtobufMessage(const Proto::Component& message);
    virtual void SaveToProtobufMessage(Proto::Component* message) const;
    virtual bool ShouldSave();
    virtual void GetBindings(std::vector<Binding>* bindings);
    virtual void GetEnumValuesForBindedProperty(int property, std::vector<BindingValue>* values);
    virtual BindingValue ValueForBindedProperty(int property);
    virtual void SetValueForBindedProperty(int property, const BindingValue& value);
    virtual void PerformBindedAction(int action);
    virtual void Prepare();
    virtual bool ImplementsInterface(long interfaceId);
    virtual void RegisterInterfaces(ComponentManager* manager);
    virtual bool RequiresUpdate() const;
    virtual std::string className() const;
    virtual void Cast();
    virtual void Update(float deltaTime);

    void Explode();

    bool m_active;                                     // +192
    char _pad193[3];
    float m_elapsed;                                   // +196
    float m_fuseDuration;                              // +200
    char _pad204[4];
    boost::intrusive_ptr<ModelComponent> m_modelComponent; // +208
    FloatColor m_color;                                // +216
    float m_pulseTimer;                                // +232
    char _pad236[4];
    boost::intrusive_ptr<MagicExplosionComponent> m_explosionComponent; // +240
};

// Golden aarch64 NDK-libc++ layout anchor; MSVC STL member sizes differ,
// so this assert is Android/Linux-only (the Windows build is self-consistent
// under MSVC STL and does not claim golden byte-layout parity).
#if defined(CAVER_ORIGINAL)
static_assert(sizeof(MagicBombComponent) == CAVER_LAYOUT_VALUE(0xF8, 160), "sizeof must be 248 bytes");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(MagicBombComponent) == CAVER_LAYOUT_VALUE(0xF8, 160), "sizeof must be 248 bytes");
#endif

} // namespace Caver

#endif
