#ifndef CAVER_PARTICLECOMPONENT_H
#define CAVER_PARTICLECOMPONENT_H

#include "caver/core/NativeLayout.h"
#include "Component.h"
#include "../core/SizedString.h"
#include "../render/Texture.h"
#include "../animation/ParticleSystem.h"
#include <boost/intrusive_ptr.hpp>
#include <string>

namespace Caver {

class ParticleComponent : public Component {
public:
    static std::string ClassName();
    ParticleComponent();
    virtual ~ParticleComponent();

    static ParticleComponent* Create();
    static long Interface();

    virtual Component* Clone() const;
    void InitWithComponent(const ParticleComponent* other);
    virtual void LoadFromProtobufMessage(const Proto::Component& message);
    virtual void SaveToProtobufMessage(Proto::Component* message) const;
    virtual bool ShouldSave();
    virtual void Prepare();
    const boost::intrusive_ptr<Texture>& texture();
    virtual void GetBindings(std::vector<Binding>* bindings);
    virtual void GetEnumValuesForBindedProperty(
        int property, std::vector<BindingValue>* values);
    virtual BindingValue ValueForBindedProperty(int property);
    virtual void SetValueForBindedProperty(
        int property, const BindingValue& value);
    virtual void PerformBindedAction(int action);
    virtual bool ImplementsInterface(long interfaceId);
    virtual void RegisterInterfaces(ComponentManager* manager);
    virtual std::string className() const;

    void UpdateDimensions();
    void SetSize(float size);
    void AddTypeToParticleSystem(ParticleSystem* particleSystem);

#if defined(CAVER_EXPT)
    SizedString m_textureName;                    // +104
#else
    std::string m_textureName;                    // +104
#endif
    boost::intrusive_ptr<Texture> m_texture;      // +128
    float m_size;                                 // +136
    float m_width;                                // +140
    float m_height;                               // +144
    int m_field148;                               // +148
};

// Golden aarch64 NDK-libc++ layout anchor; MSVC STL member sizes differ,
// so this assert is Android/Linux-only (the Windows build is self-consistent
// under MSVC STL and does not claim golden byte-layout parity).
#if defined(CAVER_ORIGINAL) || defined(CAVER_EXPT) || !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(ParticleComponent) == CAVER_LAYOUT_VALUE(0x98, 88),
              "ParticleComponent size must be 152 bytes");
#if defined(__clang__)
// Clang supports these ABI checks on the polymorphic component.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
#endif
static_assert(offsetof(ParticleComponent, m_texture) == CAVER_LAYOUT_VALUE(128, 68), "m_texture offset must be 128");
static_assert(offsetof(ParticleComponent, m_size) == CAVER_LAYOUT_VALUE(136, 72), "m_size offset must be 136");
static_assert(offsetof(ParticleComponent, m_width) == CAVER_LAYOUT_VALUE(140, 76), "m_width offset must be 140");
static_assert(offsetof(ParticleComponent, m_height) == CAVER_LAYOUT_VALUE(144, 80), "m_height offset must be 144");
static_assert(offsetof(ParticleComponent, m_field148) == CAVER_LAYOUT_VALUE(148, 84), "m_field148 offset must be 148");
#if defined(__clang__)
#pragma clang diagnostic pop
#endif
#endif

} // namespace Caver

#endif
