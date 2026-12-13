// Private CaverEngine authoring subsystem. No Blender, Python, GL or engine ABI hooks.
#pragma once

#include <array>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace Caver {

class LegacyAssetError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class LegacyAssetSystem final {
public:
    using Bytes = std::vector<std::uint8_t>;
    // POD file-space channel order. No coordinate/handedness conversion.
    enum class Channel { Position, RotationXYZW, Scale, Matrix };
    enum class PvrVersion { V2, V3 };
    enum class PvrFormat { RGBA8888, RGB565, RGBA4444 };
    struct Limits {
        std::size_t fileBytes = 128u * 1024u * 1024u;
        std::size_t chunks = 250000;
        std::uint32_t frames = 100000;
        std::uint32_t pixels = 16u * 1024u * 1024u;
    };
    struct Image {
        std::uint32_t width{}, height{};
        bool srgb{true};
        Bytes rgba; // tightly packed top-to-bottom RGBA8
    };
    // Lossless for unmodified little-endian POD files; unknown chunks retain order.
    struct PodChunk {
        std::uint32_t id{};
        Bytes payload;
        std::vector<PodChunk> children;
        bool block{};
    };
    struct Node {
        std::string name;
        std::int32_t parent{-1}, mesh{-1}, material{-1};
    };
    class Pod {
    public:
        const std::vector<PodChunk>& Chunks() const noexcept { return chunks_; }
        std::uint32_t FrameCount() const;
        std::uint32_t FrameRate() const;
        double DurationSeconds() const;
        std::vector<Node> Nodes() const;
        // Raw file-space floats: position 3, rotation 4, scale 7, matrix 16.
        // Empty if missing. Resolves indexed tracks using native POD float offsets.
        std::vector<float> Sample(std::size_t node, Channel channel,
                                                 std::uint32_t frame) const;
        // Replaces the entire track. Dense vector: 1 (constant) or FrameCount() keys.
        void SetTrack(std::size_t node, Channel channel, const std::vector<float>& keys);
        void SetFrameRate(std::uint32_t fps);
        // Transfers animation across matching named hierarchies, ignoring static extras.
        // Destination geometry, materials, skin batches and textures stay intact.
        void ReplaceAnimation(const Pod& clip);
        void RenameNode(std::size_t node, const std::string& name);
        void SetTextureName(std::size_t texture, const std::string& name);
    private:
        friend class LegacyAssetSystem;
        std::vector<PodChunk> chunks_;
        Limits limits_;
        const PodChunk& Scene() const;
        PodChunk& Scene();
    };

    LegacyAssetSystem() = default;
    explicit LegacyAssetSystem(Limits limits) : limits_(limits) {}
    Pod ReadPod(const Bytes&) const;
    Pod LoadPod(const std::string&) const;
    // Authoring seam for native editor/mesh builders. Revalidates the document.
    Pod BuildPod(std::vector<PodChunk> chunks) const;
    Bytes WritePod(const Pod&) const;
    void SavePod(const std::string&, const Pod&) const;
    Image ReadPvr(const Bytes&) const;
    Image LoadPvr(const std::string&) const;
    Bytes WritePvr(const Image&, PvrVersion, PvrFormat, bool flip = false) const;
    void SavePvr(const std::string&, const Image&, PvrVersion,
                 PvrFormat, bool flip = false) const;
private:
    Limits limits_;
};

} // namespace Caver
