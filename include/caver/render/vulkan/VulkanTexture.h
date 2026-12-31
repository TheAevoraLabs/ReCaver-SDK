// Vulkan texture side table (CaverVulkan Phase 4). Credit: Quantum
// Creeper / Aevora Labs.
//
// Texture's layout is golden-pinned (m_glTexture at +88, m_uvTransform
// at +124), so Vulkan images live here, keyed by Texture* — exactly
// like the GL3 VAO side table. The engine's Texture::InitWithData
// already decodes and converts pixels into the texture's own format
// and POT-pads them; this table only maps that final buffer to a
// VkImage + descriptor set (set 0). Packed formats the GL driver used
// to interpret (RGBA4444/5551, RGB565) map to the matching Vulkan
// PACK16 formats when the device supports them, and are expanded to
// RGBA8 in software when it does not. Luminance/alpha formats use an
// R8/RG8 image with a view swizzle matching the desktop GL swizzles.
// No decoders live here: PVR/TEX/PNG decoding stays in Texture::Load
// and the AevoraPVRT hybrid.
#ifndef CAVER_RENDER_VULKANTEXTURE_H
#define CAVER_RENDER_VULKANTEXTURE_H

#ifdef CAVER_VULKAN

#include "VulkanPlatform.h"
#include <vulkan/vulkan.h>
#include <vk_mem_alloc.h>
#include <map>
#include <array>

namespace Caver {

class Texture;
namespace BasisTexture { enum class BlockFormat; struct Blocks; }
struct VulkanDevice;
struct VulkanPipelines;

struct VulkanTextureEntry {
    VkImage image;
    VmaAllocation alloc;
    VkImageView view;
    VkDescriptorSet set;
    VkSampler sampler = VK_NULL_HANDLE;
    VkFormat format = VK_FORMAT_UNDEFINED;
    uint32_t mipLevels = 0;
    int width;
    int height;
    bool initialized;

    VulkanTextureEntry()
        : image(VK_NULL_HANDLE),
          alloc(VK_NULL_HANDLE),
          view(VK_NULL_HANDLE),
          set(VK_NULL_HANDLE),
          width(0),
          height(0),
          initialized(false) {}
};

struct VulkanTextureTable {
    VulkanDevice* device;
    VulkanPipelines* pipelines;
    std::map<Texture*, VulkanTextureEntry> entries;
    std::map<std::array<VkImageView, 4>, VkDescriptorSet> materialSets;
    int uploadCount;
    int fallbackCount;

    VulkanTextureTable() : device(0), pipelines(0), uploadCount(0),
                           fallbackCount(0) {}
};

// Uploads the final converted + POT-padded pixel buffer for
// `texture` (data in the texture's own format `pixelFormat`, codes
// 1-8 as in Texture::InitWithData). Replaces any previous upload
// for the same Texture (reload path). The upload is synchronous
// (one-shot submit waits), so `data` only needs to live for the
// call. False when no backend/table is live (the texture then
// renders as the white fallback, loudly logged once per texture).
bool VulkanTextureUpload(VulkanTextureTable* table, Texture* texture,
                         const void* data, int width, int height,
                         int pixelFormat, const int* gltfSampler = nullptr,
                         const BasisTexture::Blocks* blocks = nullptr);
bool VulkanTextureUpdateRGBA8(VulkanTextureTable* table, Texture* texture,
                              const void* data, int width, int height);
// Video-only path: own latest RGBA frame until the next graphics command
// buffer. Existing synchronous UpdateRGBA8 stays available for cutscenes.
bool VulkanTextureQueueRGBA8(VulkanTextureTable* table, Texture* texture,
                             const void* data, int width, int height);
void VulkanTextureRecordQueuedUpdates(VulkanTextureTable* table,
                                       VkCommandBuffer cmd, unsigned slot);
BasisTexture::BlockFormat VulkanTextureBlockFormat(VulkanTextureTable* table);

// Descriptor set (set 0) for `texture`, or VK_NULL_HANDLE when the
// texture has no upload (the caller falls back to the white set).
VkDescriptorSet VulkanTextureDescriptorSet(VulkanTextureTable* table,
                                           Texture* texture);

VkDescriptorSet VulkanTextureMaterialSet(VulkanTextureTable* table, Texture* const maps[4],
                                         int& mask);

// Drops the entry for `texture` (image + view + descriptor set).
// Safe on a texture with no entry.
// Renderer-thread completion contract; recording frames count before submit.
void VulkanTextureBeginRecording(VulkanTextureTable* table, unsigned slot);
void VulkanTextureCompleteFrames(VulkanTextureTable* table, uint32_t slots);
void VulkanTextureForget(VulkanTextureTable* table, Texture* texture);

// Destroys every entry in the table.
void VulkanTextureDestroyAll(VulkanTextureTable* table);

} // namespace Caver

#endif // CAVER_VULKAN

#endif // CAVER_RENDER_VULKANTEXTURE_H
