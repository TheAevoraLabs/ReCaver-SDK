#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <string>

struct AAsset;

namespace Caver {

// Resolve a source once on the resource owner thread. A retained reader pins
// that source across project switches and supports bounded worker reads.
class AssetRangeReader final {
public:
    static std::shared_ptr<AssetRangeReader> Open(
        const std::string& path, size_t maxBytes = std::numeric_limits<size_t>::max());
    // Explicit disk paths need no resource scope and may be opened on workers.
    static std::shared_ptr<AssetRangeReader> OpenLocal(
        const std::string& path, size_t maxBytes = std::numeric_limits<size_t>::max());

    ~AssetRangeReader();
    AssetRangeReader(const AssetRangeReader&) = delete;
    AssetRangeReader& operator=(const AssetRangeReader&) = delete;

    size_t Size() const;
    const std::string& ResolvedPath() const;
#if defined(__ANDROID__)
#if !defined(CAVER_ORIGINAL)
    // Same source precedence as the Android PVR loader, with no additional
    // loose-file fallback. Used only on the resource owner thread.
    static std::shared_ptr<AssetRangeReader> OpenForAndroidTexture(
        const std::string& path, size_t maxBytes);
    bool IsPackageAsset() const;
#endif

    // Duplicate a seekable loose/uncompressed APK range. The caller owns the
    // descriptor; the range begins at offset and is exactly Size() bytes.
    // Returns -1 for compressed or in-memory assets.
    int DuplicateAndroidDescriptor(int64_t* offset) const;
#endif

    // Fingerprint the open file descriptor, not the pathname. Memory overrides
    // and packaged streams have no disk identity and return false.
    using FileStamp = std::array<uint64_t, 7>;
    bool ReadFileStamp(FileStamp* stamp) const;
    bool Read(size_t offset, void* destination, size_t length) const;

    // Optional, read-only mapped bytes. The returned pointer remains valid as
    // long as the reader is retained. Compressed archives may be range-only.
    // A mapped loose asset must be replaced atomically by writers.
    const uint8_t* Map() const;

private:
    struct Source;
    explicit AssetRangeReader(std::unique_ptr<Source> source);
    static std::shared_ptr<AssetRangeReader> FromFile(const std::string&, size_t maxBytes);
    static std::shared_ptr<AssetRangeReader> FromPackage(AAsset*, const std::string&, size_t maxBytes);
    static std::shared_ptr<AssetRangeReader> FromMemory(std::unique_ptr<char[]>, size_t,
                                                        const std::string&, size_t maxBytes);
    std::unique_ptr<Source> source_;
};

} // namespace Caver
