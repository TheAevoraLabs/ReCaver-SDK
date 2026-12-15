// Tiled depth atlas for directional and local light projections.
// Credit: Quantum Creeper / Aevora Labs.
// One render pass, one clear, independent viewports and scissors.
// Set 1 exposes both hardware depth comparisons and raw depth.
// Layout discipline: the atlas image starts UNDEFINED and is cleared
// by the shadow pass (load CLEAR); the shadow render pass ends in
// SHADER_READ_ONLY_OPTIMAL (via its 0 -> EXTERNAL dependency), so the
// main pass samples it with no extra barrier. During the shadow pass
// itself the backend binds the dummy shadow set, never the atlas set
// (sampling the image being written would be a feedback loop).
#ifndef CAVER_RENDER_VULKANSHADOWATLAS_H
#define CAVER_RENDER_VULKANSHADOWATLAS_H

#ifdef CAVER_VULKAN

#include "VulkanPlatform.h"
#include "VulkanLighting.h"
#include <vulkan/vulkan.h>
#include <vk_mem_alloc.h>
#include <map>

namespace Caver {

struct VulkanDevice;
struct VulkanPipelines;

struct VulkanShadowAtlas {
    bool initialized;
    int size;
    VulkanShadowLayout layout;
    VkFormat depthFormat;
    VkImage depthImage;
    VmaAllocation depthAlloc;
    VkImageView depthView;
    VkRenderPass renderPass;
    VkFramebuffer framebuffer;
    // Depth pipelines, lazily created per (stride, colour format,
    // cull) — the shadow pass draws the same VAOs as the main pass,
    // so the vertex input must match the world pipeline's.
    std::map<int, VkPipeline> pipelines;
    // Sampling parameters for the sun tile.
    float texelWorld;
    float depthRangeWorld;
    // One-shot debug dump (env CAVER_VULKAN_SHADOW_DUMP=<path>):
    // host staging for a depth readback after the shadow pass.
    // dumpSupported is set at init when the depth format allows
    // TRANSFER_SRC; the staging buffer is created lazily on the
    // first dump request and freed after the write.
    VkBuffer dumpBuffer;
    VmaAllocation dumpAlloc;
    void* dumpMapped;
    bool dumpSupported;
    bool dumpRequested;
    int dumpWidth = 0, dumpHeight = 0;

    VulkanShadowAtlas();
};

// Creates the atlas depth image, the depth-only render pass +
// framebuffer, and the sampling descriptor set
// (pipelines->atlasShadowSet). `requestedSize` falls back by halves
// to 1024. Contact shadows remain available if allocation fails.
bool VulkanShadowAtlasInit(VulkanShadowAtlas* atlas, VulkanDevice* device,
                           VulkanPipelines* pipelines, int requestedSize);
void VulkanShadowAtlasDestroy(VulkanShadowAtlas* atlas,
                              VulkanDevice* device,
                              VulkanPipelines* pipelines);

// Snap the sun projection to its texels, then begin a single depth pass
// over the populated rectangle. The caller supplies world-space light travel.
bool VulkanShadowAtlasBeginPass(VulkanShadowAtlas* atlas,
                                VulkanDevice* device, VkCommandBuffer cmd,
                                const float* lightDir, float minX,
                                float minY, float maxX, float maxY);
// Ends the depth render pass. No-op when not in a pass.
void VulkanShadowAtlasEndPass(VulkanShadowAtlas* atlas, VkCommandBuffer cmd);

// Depth pipeline for the VAO vertex layout (stride, colour format,
// cull). Created lazily against the atlas render pass; null on
// failure (the caller must skip the draw).
VkPipeline VulkanShadowAtlasPipeline(VulkanShadowAtlas* atlas,
                                     VulkanDevice* device,
                                     VulkanPipelines* pipelines,
                                     int stride, int colorFormat,
                                     bool cullEnabled);

// Debug dump: records a depth readback of the just-finished shadow
// pass into a host staging buffer (call after EndPass, before the
// main pass resumes). Returns false when the format cannot be
// copied, the staging buffer could not be created, or a dump was
// already requested this run. The caller waits for the frame's
// fence, then calls VulkanShadowAtlasWriteDump.
bool VulkanShadowAtlasRequestDump(VulkanShadowAtlas* atlas,
                                  VulkanDevice* device, VkCommandBuffer cmd);
// Writes the requested dump as a P5 grayscale PGM (depth 1.0 =
// white = unshadowed, 0.0 = black) to `path`, then frees the staging
// buffer. Call only after the frame's fence has signalled.
bool VulkanShadowAtlasWriteDump(VulkanShadowAtlas* atlas, const char* path);

} // namespace Caver

#endif // CAVER_VULKAN

#endif // CAVER_RENDER_VULKANSHADOWATLAS_H
