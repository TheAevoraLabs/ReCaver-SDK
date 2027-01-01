// Compile-only: check the actual SDK declaration under each Android ABI.
// Private access is confined to this test translation unit; not plugin code.
#include <string>
#include <vector>
#include <boost/intrusive_ptr.hpp>
#include <cstddef>
#define private public
#include <caver/render/Texture.h>
#undef private

#if !defined(__ANDROID__) || !defined(_LIBCPP_VERSION)
#error "Use the matching Android NDK libc++ compiler"
#endif

using Caver::Texture;
#if defined(__aarch64__)
static_assert(offsetof(Texture, m_state)==56, "ARM64 state");
static_assert(offsetof(Texture, m_glTexture)==88, "ARM64 GL name");
static_assert(offsetof(Texture, m_scale)==140, "ARM64 scale");
static_assert(offsetof(Texture, m_parent)==144, "ARM64 parent");
#elif defined(__arm__)
static_assert(offsetof(Texture, m_state)==28, "ARMv7 state");
#if defined(CAVER_SDK_STOCK_1413_ARMV7_TEXTURE_LAYOUT)
static_assert(offsetof(Texture, m_glTexture)==44, "stock ARMv7 GL name");
static_assert(offsetof(Texture, m_scale)==96, "stock ARMv7 scale");
static_assert(offsetof(Texture, m_parent)==100, "stock ARMv7 parent");
#else
// The shipped ReCaver 4763 disassembly proves the GL-name anchor;
// remaining prefix positions are declaration-level guardrails.
static_assert(offsetof(Texture, m_glTexture)==48, "ReCaver ARMv7 GL name");
static_assert(offsetof(Texture, m_scale)==100, "ReCaver ARMv7 scale");
static_assert(offsetof(Texture, m_parent)==104, "ReCaver ARMv7 parent");
#endif
#else
#error "Only Android ARM64/ARMv7 are covered by this test"
#endif

#if defined(__aarch64__)
constexpr size_t atlasOffset = 124;
#elif defined(CAVER_SDK_STOCK_1413_ARMV7_TEXTURE_LAYOUT)
constexpr size_t atlasOffset = 80;
#else
constexpr size_t atlasOffset = 84;
#endif
static_assert(offsetof(Texture, m_uvTransform) == atlasOffset, "atlas transform");
static_assert(offsetof(Texture, m_subRect) + sizeof(Caver::Rectangle) == atlasOffset, "pixel rectangle");
static_assert(std::is_same<decltype(std::declval<const Texture&>().UVRect()), Caver::Rectangle>::value,
              "UV rectangle returned by value");
