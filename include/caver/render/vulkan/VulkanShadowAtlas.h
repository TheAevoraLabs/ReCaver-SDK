// Sun shadow atlas (CaverVulkan Phase 5). Credit: Quantum Creeper /
// Aevora Labs.
//
// One depth-only render target (4096 desktop / 2048 mobile, Depth32F
// with the swapchain's D32F -> D24S8 -> D16 fallback discipline, plus
// SAMPLED_IMAGE_BIT so the main pass can sample it) rendered from the
// sun direction once per frame, before the main pass. The light-space
// matrix is the GL3 ShadowAtlas::BeginPass oblique-shear ortho
// (texel-snapped centre, kDepthHalfRange 1000), so cast shadows agree
// with the shader's key-light direction. The main pass samples the
// atlas through set 1 (hardware-PCF compare sampler + raw depth
// sampler); the depth pipeline is the world vertex shader + a
// cut-out-only fragment shader (shadow.frag), created lazily per
// (stride, colour format, cull) like the world pipeline.
//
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
#include <vulkan/vulkan.h>
#include <vk_mem_alloc.h>
#include <map>

namespace Caver {

struct VulkanDevice;
struct VulkanPipelines;

struct VulkanShadowAtlas {
    bool initialized;
    int size; // atlas edge in texels (4096 desktop / 2048 mobile)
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
    // Light-space matrix + sampling params from the last BeginPass.
    float lightVPMatrix[16];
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

    VulkanShadowAtlas();
};

// Creates the atlas depth image, the depth-only render pass +
// framebuffer, and the sampling descriptor set
// (pipelines->atlasShadowSet). `requestedSize` falls back by halves
// to 2048. False on any failure (the caller keeps rendering with
// shadows disabled); partial state is torn down.
bool VulkanShadowAtlasInit(VulkanShadowAtlas* atlas, VulkanDevice* device,
                           VulkanPipelines* pipelines, int requestedSize);
void VulkanShadowAtlasDestroy(VulkanShadowAtlas* atlas,
                              VulkanDevice* device,
                              VulkanPipelines* pipelines);

// Builds the oblique-shear light-space matrix for `lightDir` (the
// direction the light TRAVELS in world space) + `bounds` (GL3
// ShadowAtlas::BeginPass math) and begins the depth render pass
// (clear 1.0) on `cmd`. The caller must have ended any open render
// pass first. False when not initialized.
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
