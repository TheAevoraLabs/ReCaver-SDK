#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace Caver {
namespace BasisTexture {

struct Image {
    uint32_t width = 0;
    uint32_t height = 0;
    std::vector<uint8_t> rgba;
};

enum class BlockFormat { None, BC7, ASTC4x4, ETC2RGBA };
struct Blocks {
    BlockFormat format = BlockFormat::None;
    uint32_t width = 0;
    uint32_t height = 0;
    std::vector<std::vector<uint8_t>> mips;
};

void Initialize();
bool ReadSize(const uint8_t* data, size_t size, uint32_t& width, uint32_t& height);
Image Decode(const uint8_t* data, size_t size, uint32_t mip = 0);

Blocks Transcode(const uint8_t* data, size_t size, BlockFormat format, bool mipmaps);
} // namespace BasisTexture
} // namespace Caver
