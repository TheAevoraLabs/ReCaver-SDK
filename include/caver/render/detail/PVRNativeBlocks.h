#pragma once
// PVR is a container. Keep valid source texture-compression blocks unchanged;
// no Vulkan objects, graphics calls, or engine lifetime dependencies here.
#include "BasisTexture.h"
#include <algorithm>
#include <array>
#include <cstring>
#include <limits>
#include <utility>

namespace Caver {
namespace NativePVR {
using Format = BasisTexture::BlockFormat;
using Mask = uint32_t;
constexpr Mask ETC1 = 1u, PVRTC2 = 2u, PVRTC4 = 4u;

inline Mask FormatMask(Format format) {
    switch (format) {
    case Format::ETC2RGB: return ETC1;
    case Format::PVRTC1_2BPP: return PVRTC2;
    case Format::PVRTC1_4BPP: return PVRTC4;
    default: return 0;
    }
}
inline bool IsPVRTC(Format f) {
    return f == Format::PVRTC1_2BPP || f == Format::PVRTC1_4BPP;
}
inline bool IsPowerOfTwo(uint32_t n) { return n && !(n & (n-1)); }
inline uint32_t BlockWidth(Format format) { return format == Format::PVRTC1_2BPP ? 8 : 4; }

// Matches the existing software decoder's ETC1 and PVRTC minimum sizes.
inline size_t BlockLevelBytes(Format format, uint32_t w, uint32_t h) {
    if (!w || !h || w > 0x7fffffffu || h > 0x7fffffffu) return 0;
    const uint64_t bw = (uint64_t(w) + BlockWidth(format) - 1) / BlockWidth(format);
    const uint64_t bh = (uint64_t(h) + 3) / 4;
    uint64_t bytes=0;
    switch (format) {
    case Format::BC7: case Format::ASTC4x4: case Format::ETC2RGBA:
        bytes=bw * bh * 16; break;
    case Format::ETC2RGB:
        bytes=bw * bh * 8; break;
    case Format::PVRTC1_2BPP: case Format::PVRTC1_4BPP:
        bytes=std::max<uint64_t>(2,bw) * std::max<uint64_t>(2,bh) * 8; break;
    default: return 0;
    }
    return bytes<=std::numeric_limits<size_t>::max()?static_cast<size_t>(bytes):0;
}
inline bool NativeCopyExtent(Format format, uint32_t w, uint32_t h) {
    if (!BlockLevelBytes(format,w,h)) return false;
    // Conservative PVRTC gate: only full legal 2x2-or-larger block extents.
    // The legacy file stores a minimum padded 2x2 block footprint even for
    // tiny levels; do not speculate about an unqualified driver's copy
    // layout for these levels. Existing Vulkan PVR sampling is LOD 0.
    return !IsPVRTC(format) ||
        (IsPowerOfTwo(w) && IsPowerOfTwo(h) && w >= 2*BlockWidth(format) && h >= 8);
}

struct MipSpan { size_t offset = 0, bytes = 0; };
struct Plan {
    Format format = Format::None;
    uint32_t width = 0, height = 0, v2Flags = 0;
    uint32_t fileLevels = 0, uploadLevels = 0;
    std::array<MipSpan,14> mips{};
};
inline uint32_t ReadU32(const uint8_t* p) {
    return uint32_t(p[0]) | uint32_t(p[1])<<8 | uint32_t(p[2])<<16 | uint32_t(p[3])<<24;
}
inline bool ValidETC1(const uint8_t* p, size_t bytes) {
    // ETC2 is a superset of valid ETC1. Differential overflow would select
    // a different ETC2 mode; the old decoder instead treats it as malformed.
    for (size_t i=0;i<bytes;i+=8) {
        if (!(p[i+3]&2)) continue;
        for (unsigned c=0;c<3;++c) {
            const int d=p[i+c]&7;
            const int sum=(p[i+c]>>3)+(d>=4?d-8:d);
            if (sum<0 || sum>31) return false;
        }
    }
    return true;
}

inline bool Parse(const void* data, size_t size, Mask caps, Plan& out) {
    out = {};
    if (!data || size < 44 || !caps) return false;
    const auto* p=static_cast<const uint8_t*>(data);
    Plan parsed;
    uint32_t levels=0;
    size_t pos=0, available=0;
    const uint32_t tag=ReadU32(p);
    if (tag == 0x03525650u) {
        if (size < 52 || ReadU32(p+12) != 0 ||
            ReadU32(p+32)!=1 || ReadU32(p+36)!=1 || ReadU32(p+40)!=1)
            return false;
        const uint32_t pix=ReadU32(p+8), metadata=ReadU32(p+48);
        if (metadata > size-52 || ReadU32(p+16)>1) return false;
        pos=52u+size_t(metadata);
        parsed.height=ReadU32(p+24); parsed.width=ReadU32(p+28);
        levels=ReadU32(p+44);
        // Preserve the current Vulkan PVR decoder's UNORM color treatment
        // and its normalized v2 flags, including for declared sRGB PVR.
        switch (pix) {
        case 6: parsed.format=Format::ETC2RGB; parsed.v2Flags=0x10036; break;
        case 0: case 1: parsed.format=Format::PVRTC1_2BPP; parsed.v2Flags=0x1000c; break;
        case 2: case 3: parsed.format=Format::PVRTC1_4BPP; parsed.v2Flags=0x1000d; break;
        default: return false;
        }
        available=size-pos;
    } else {
        if ((tag!=44 && tag!=52) || size<tag) return false;
        parsed.height=ReadU32(p+4); parsed.width=ReadU32(p+8);
        const uint32_t mips=ReadU32(p+12), flags=ReadU32(p+16);
        parsed.v2Flags=flags;
        if ((flags&0x5000u) || ((flags&0x200u) && (flags&0xfeu)!=0x18u))
            return false;
        if (tag==52 && (std::memcmp(p+44,"PVR!",4)!=0 || ReadU32(p+48)>1))
            return false;
        if ((flags&0x100u) && mips>=14) return false;
        levels=(flags&0x100u)?mips+1u:1;
        switch (flags&0xffu) {
        case 0x36: case 0x06: parsed.format=Format::ETC2RGB; break;
        case 0x0c: case 0x18: parsed.format=Format::PVRTC1_2BPP; break;
        case 0x0d: case 0x19: parsed.format=Format::PVRTC1_4BPP; break;
        default: return false;
        }
        pos=tag; available=size-pos;
        const uint32_t declared=ReadU32(p+20);
        if (declared>available) return false;
        if (declared) available=declared;
    }
    if (parsed.width>8192 || parsed.height>8192 || !(caps&FormatMask(parsed.format)) || !NativeCopyExtent(parsed.format,parsed.width,parsed.height) ||
        !levels || levels>parsed.mips.size()) return false;
    uint32_t maxLevels=1;
    for (uint32_t dim=std::max(parsed.width,parsed.height);dim>1;dim>>=1) ++maxLevels;
    if (levels>maxLevels) return false;
    uint32_t w=parsed.width,h=parsed.height;
    for (uint32_t i=0;i<levels;++i) {
        const size_t bytes=BlockLevelBytes(parsed.format,w,h);
        if (!bytes || bytes>available || bytes>size-pos) return false;
        if (parsed.format==Format::ETC2RGB && !ValidETC1(p+pos,bytes)) return false;
        parsed.mips[i]={pos,bytes};
        if (parsed.uploadLevels==i && NativeCopyExtent(parsed.format,w,h))
            ++parsed.uploadLevels;
        pos+=bytes;available-=bytes;
        w=std::max(1u,w>>1);h=std::max(1u,h>>1);
    }
    parsed.fileLevels=levels;
    out=parsed;
    return true;
}

inline bool MakeBlocks(const void* raw, size_t size, const Plan& plan, BasisTexture::Blocks& output) {
    output={};
    if (!raw || !plan.uploadLevels || plan.uploadLevels>plan.mips.size() ||
        plan.uploadLevels>plan.fileLevels || !FormatMask(plan.format)) return false;
    BasisTexture::Blocks blocks;
    blocks.width=plan.width;blocks.height=plan.height;blocks.format=plan.format;
    const auto* p=static_cast<const uint8_t*>(raw);
    uint32_t w=plan.width,h=plan.height;
    for(uint32_t i=0;i<plan.uploadLevels;++i) {
        const auto& span=plan.mips[i];
        if (!NativeCopyExtent(plan.format,w,h) || span.bytes!=BlockLevelBytes(plan.format,w,h) ||
            span.offset>size || span.bytes>size-span.offset) return false;
        blocks.mips.emplace_back(p+span.offset,p+span.offset+span.bytes);
        w=std::max(1u,w>>1);h=std::max(1u,h>>1);
    }
    output=std::move(blocks);
    return true;
}
} // namespace NativePVR

class RenderingContext;
// Internal owner-thread capability query; no GPU calls in the CPU worker.
#if defined(CAVER_VULKAN) && defined(CAVER_VULKAN_MOBILE) && !defined(CAVER_ORIGINAL)
struct VulkanDevice;
NativePVR::Mask VulkanDeviceNativePVRMask(const VulkanDevice* device);
NativePVR::Mask VulkanBackendNativePVRMask(RenderingContext* context);
#else
inline NativePVR::Mask VulkanBackendNativePVRMask(RenderingContext*) { return 0; }
#endif
} // namespace Caver
