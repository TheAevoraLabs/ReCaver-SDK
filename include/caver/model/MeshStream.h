#pragma once

#include "MeshData.h"
#include <cstdint>
#include <cstring>

namespace Caver {
namespace MeshStream {

// A stream can begin partway through an interleaved owned buffer.
inline size_t Available(const MeshData& stream, const unsigned char* buffer, int size)
{
    const auto start = reinterpret_cast<uintptr_t>(buffer);
    const auto address = reinterpret_cast<uintptr_t>(stream.m_data);
    if (!buffer || size <= 0 || address < start || address - start >= size_t(size))
        return 0;
    return size_t(size) - (address - start);
}

inline bool Contains(size_t bytes, int stride, size_t width, size_t index)
{
    return stride > 0 && size_t(stride) >= width && bytes >= width &&
           index <= (bytes - width) / size_t(stride);
}

inline uint32_t Index(const MeshData& stream, size_t bytes, size_t index)
{
    const size_t width = stream.m_type == DataTypeUnsignedByte ? 1 :
                         stream.m_type == DataTypeUnsignedShort ? 2 :
                         stream.m_type == DataTypeUnsignedInt ? 4 : 0;
    if (!width || !Contains(bytes, stream.m_stride, width, index))
        return UINT32_MAX;
    const auto* source = stream.m_data + index * stream.m_stride;
    if (width == 1)
        return *source;
    if (width == 2) {
        uint16_t value;
        std::memcpy(&value, source, sizeof value);
        return value;
    }
    uint32_t value;
    std::memcpy(&value, source, sizeof value);
    return value;
}

} // namespace MeshStream
} // namespace Caver
