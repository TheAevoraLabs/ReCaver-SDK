#pragma once

#if defined(__ANDROID__) && !defined(CAVER_ORIGINAL)
#include <cstdint>
#include <memory>
#include <string>
#include "detail/PVRNativeBlocks.h"
#if defined(CAVER_VULKAN_MOBILE)
#include "../../desktop/AevoraPVRT.h"
#endif

namespace Caver {
namespace AndroidPVRPrefetch {

// CPU data only. No Texture*, backend handle, or GL/Vulkan operation is
// owned by the worker. The renderer consumes the same old upload paths.
struct Prepared {
    std::unique_ptr<char[]> raw;
    unsigned int rawSize = 0;
#if defined(CAVER_VULKAN_MOBILE)
    Desktop::AevoraPVRT::DecodedPVR decoded;
    NativePVR::Plan nativePlan;
#endif
};

void Prefetch(const std::string& path, bool decodeForVulkan);
void Prefetch(const std::string& path, bool decodeForVulkan, NativePVR::Mask nativeCaps);
bool HasReady(bool decodeForVulkan = false);
bool HasReady(bool decodeForVulkan, NativePVR::Mask nativeCaps);
bool Has(const std::string& path, bool decodeForVulkan);
bool Has(const std::string& path, bool decodeForVulkan, NativePVR::Mask nativeCaps);
Prepared Take(const std::string& path, bool decodeForVulkan);
void Clear();

// Used only while draining ready uploads. If a candidate was invalidated,
// leave it lazy instead of falling through to a synchronous disk/decode.
class ReadyOnlyScope {
public:
    ReadyOnlyScope();
    ~ReadyOnlyScope();
    ReadyOnlyScope(const ReadyOnlyScope&) = delete;
    ReadyOnlyScope& operator=(const ReadyOnlyScope&) = delete;
private:
    bool previous_;
};
bool ReadyOnly();

// Android AssetManager replacement owns the old Java global reference until
// this barrier has drained readers and the resource owner installs the new
// manager. Ordinary scene transitions use nonblocking Clear(), NOT a join.
class AssetManagerChangeGuard {
public:
    AssetManagerChangeGuard();
    ~AssetManagerChangeGuard();
    AssetManagerChangeGuard(const AssetManagerChangeGuard&) = delete;
    AssetManagerChangeGuard& operator=(const AssetManagerChangeGuard&) = delete;
};

} // namespace AndroidPVRPrefetch
} // namespace Caver
#endif
