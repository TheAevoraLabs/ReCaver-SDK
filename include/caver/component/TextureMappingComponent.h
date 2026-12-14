#ifndef CAVER_TEXTUREMAPPINGCOMPONENT_H
#define CAVER_TEXTUREMAPPINGCOMPONENT_H

#include "caver/core/NativeLayout.h"
#include "Component.h"
#include "../core/Vector2.h"
#include "../core/SizedString.h"
#include "../render/TextureMapping.h"
#include <boost/intrusive_ptr.hpp>
#include <string>
#include <vector>

namespace Caver {

class Texture;

// Recovered from libswordigo.so (1.4.13) evidence — vtable _ZTVN5Caver23TextureMappingComponentE
// at 0x61B8E8 (sizeof 0x98 = 152 bytes).
class TextureMappingComponent : public Component {
public:
    static std::string ClassName();
    TextureMappingComponent();
    virtual ~TextureMappingComponent();

    static TextureMappingComponent* Create();
    static long Interface();

    virtual TextureMappingComponent* Clone() const override;
    void InitWithComponent(const TextureMappingComponent* other);

    virtual void LoadFromProtobufMessage(const Proto::Component& message) override;
    virtual void SaveToProtobufMessage(Proto::Component* message) const override;
    virtual bool ShouldSave() override;
    virtual void Prepare() override;

    virtual void GetBindings(std::vector<Binding>* bindings) override;
    virtual BindingValue ValueForBindedProperty(int property) override;
    virtual void SetValueForBindedProperty(int property, const BindingValue& value) override;

    virtual bool ImplementsInterface(long interfaceId) override;
    virtual void RegisterInterfaces(ComponentManager* manager) override;
    virtual std::string className() const override;

    const TextureMapping* mapping() const {
        return reinterpret_cast<const TextureMapping*>(&m_texture);
    }

#if defined(CAVER_EXPT)
    SizedString m_textureName;                          // +104 (24 bytes in libc++)
#else
    std::string m_textureName;                          // +104
#endif
    boost::intrusive_ptr<Texture> m_texture;            // +128
    float m_scale;                                      // +136 (default 250.0f)
    Vector2 m_offset;                                   // +140 (default {0, 0})
    char _pad148[4];                                    // +148
};

// Golden aarch64 NDK-libc++ layout anchor; MSVC STL member sizes differ,
// so this assert is Android/Linux-only (the Windows build is self-consistent
// under MSVC STL and does not claim golden byte-layout parity).
#if defined(CAVER_ORIGINAL) || defined(CAVER_EXPT) || !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(TextureMappingComponent) == CAVER_LAYOUT_VALUE(152, 88), "TextureMappingComponent size must be 152 bytes");
static_assert(offsetof(TextureMappingComponent, m_texture) == CAVER_LAYOUT_VALUE(128, 68), "m_texture offset must be 128");
static_assert(offsetof(TextureMappingComponent, m_scale) == CAVER_LAYOUT_VALUE(136, 72), "m_scale offset must be 136");
static_assert(offsetof(TextureMappingComponent, m_offset) == CAVER_LAYOUT_VALUE(140, 76), "m_offset offset must be 140");
#endif

} // namespace Caver

#endif // CAVER_TEXTUREMAPPINGCOMPONENT_H
