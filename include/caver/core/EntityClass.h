#ifndef CAVER_ENTITYCLASS_H
#define CAVER_ENTITYCLASS_H

#include "caver/core/NativeLayout.h"
#include <string>

namespace Caver {

namespace Proto { class EntityClass; }

class EntityClass {
public:
    EntityClass();
    void LoadFromProtobufMessage(const Proto::EntityClass& message);
    void SaveToProtobufMessage(Proto::EntityClass* message) const;

    std::string m_name;               // +0
    std::string m_title;              // +24
    bool m_levelHidden;               // +48
    bool m_freezable;                 // +49
    bool m_stunnable;                 // +50
    bool m_grabbable;                 // +51
    float m_magicResistance;          // +52
    float m_physicalResistance;       // +56
    int _pad60;                       // +60
};

// Measured with clang 19, Microsoft STL 143, x64 release iterator ABI.
#if defined(_MSC_VER) && defined(_WIN64) && defined(_MSVC_STL_VERSION) && _MSVC_STL_VERSION == 143 && _ITERATOR_DEBUG_LEVEL == 0
static_assert(sizeof(EntityClass) == 80, "Microsoft STL x64 release EntityClass layout");
#elif defined(CAVER_ORIGINAL)
static_assert(sizeof(EntityClass) == CAVER_LAYOUT_VALUE(0x40, 40),
              "EntityClass declaration size must match the target ABI");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(EntityClass) == CAVER_LAYOUT_VALUE(0x40, 40), "EntityClass sizeof must be 0x40");
#endif

} // namespace Caver

#endif // CAVER_ENTITYCLASS_H
