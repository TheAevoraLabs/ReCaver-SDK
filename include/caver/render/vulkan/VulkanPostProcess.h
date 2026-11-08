// Multi-pass HDR post-process (CaverVulkan Phase 7). Credit: Quantum
// Creeper / Aevora Labs.
//
// GLSL 450 port of the GL3 PostProcessPipeline chain
// (PostProcessPipeline.cpp / PostProcessShaders.h), with one deliberate
// omission: SSAO/GTAO is COMPILED OUT (the composite's AO is a constant
// 1.0). The main pass's MSAA depth is a transient attachment with
// DONT_CARE store, and a depth resolve needs VK_KHR_depth_stencil_resolve
// (a Vulkan 1.2 feature), outside this renderer's 1.0 baseline. Bloom +
// filmic composite + FXAA are the implemented gate items.
//
// Chain (all RGBA16F except the LDR target), run lazily by the backend
// the first time a GUI draw / screenshot / EndFrame needs the swapchain
// image after the world has drawn into the HDR resolve target:
//   prefilter (HDR -> down[0], 13-tap Karis + soft-knee threshold)
//   down x5    (down[i-1] -> down[i], 13-tap; 1/4 .. 1/64)
//   up x5      (low + high -> up[i], 3x3 tent, scatter 0.68; up[0] = 1/2)
//   composite  (HDR + up[0] -> LDR, filmic shoulder/desat tonemap +
//               colour grade, exposure 0.72, bloom 0.24)
//   final      (LDR -> swapchain, FXAA 3.x + sharpen + vignette +
//               grain + triangular dither)
// The final pass is LEFT OPEN: the GUI draws into it through the
// display-variant GUI pipelines, and the backend ends it before
// EndFrame / screenshot. The world pass is NOT resumed after the GUI
// in a normal frame; if a world draw does resume it, the chain re-runs
// at the next GUI draw / EndFrame and the final quad overwrites the
// earlier GUI (documented limitation; GL3 has the same ordering
// assumption).
//
// The bloom/LDR images are per-frame-in-flight (2 frames). The
// descriptor sets are fixed per slot (13 per frame): 0 prefilter,
// 1..5 down, 6..10 up, 11 composite, 12 final. Push constants are one
// 76-byte block (texel size + all post params + time + biome/debug).
// The composite's unused AO/depth samplers (bindings 2/3) are bound to
// the HDR view — the shader never samples them (AO compiled out), so
// no white dummy image is needed.
//
// Post on/off is chosen once at backend init from CAVER_VULKAN_POST
// (default on; =0 disables). With post off the swapchain's direct
// pass resolves MSAA straight into the swapchain image, exactly as
// before Phase 7. Post images are created at init with the swapchain
// extent; no recreation on resize (same limitation as the swapchain;
// Phase 8 job).
#ifndef CAVER_RENDER_VULKANPOSTPROCESS_H
#define CAVER_RENDER_VULKANPOSTPROCESS_H

#ifdef CAVER_VULKAN

#include "VulkanPlatform.h"
#include <vulkan/vulkan.h>
#include <vk_mem_alloc.h>
#include <chrono>

namespace Caver {

struct VulkanDevice;
struct VulkanSwapchain;

// Bloom pyramid: 6 down levels (1/2 .. 1/64 of the frame), 5 up
// levels (up[i] is the same size as down[i]; up[0] = 1/2 is the
// bloom fed to the composite).
struct VulkanPostProcess {
    static const int kBloomLevels = 6;
    static const int kUpLevels = 5;
    // Descriptor slots per frame: 0 prefilter, 1..5 down, 6..10 up,
    // 11 composite, 12 final.
    static const int kSetsPerFrame = 13;

    bool initialized;
    VulkanDevice* device; // borrowed
    int width;
    int height;
    VkFormat colorFormat; // RGBA16F (HDR / bloom)
    VkFormat swapchainFormat;
    int levelWidth[kBloomLevels];
    int levelHeight[kBloomLevels];
    VkImage hdrImages[2]; // borrowed from the swapchain
    VkImageView hdrViews[2]; // borrowed from the swapchain

    VkImage downImages[kBloomLevels][2];
    VmaAllocation downAllocs[kBloomLevels][2];
    VkImageView downViews[kBloomLevels][2];
    VkImage upImages[kUpLevels][2];
    VmaAllocation upAllocs[kUpLevels][2];
    VkImageView upViews[kUpLevels][2];
    VkImage ldrImages[2];
    VmaAllocation ldrAllocs[2];
    VkImageView ldrViews[2];

    VkRenderPass bloomPass;   // 1 RGBA16F attachment (prefilter/down/up)
    VkRenderPass ldrPass;     // 1 R8G8B8A8 attachment (composite)
    VkRenderPass displayPass; // 1 swapchain attachment (final + GUI)
    // The display pass again, with LOAD instead of DONT_CARE and the
    // swapchain image already in PRESENT_SRC_KHR: a thumbnail scope that
    // suspends the display pass mid-GUI resumes it with this one so the
    // GUI drawn before the preview survives the round trip.
    VkRenderPass displayResumePass;
    VkFramebuffer downFramebuffers[kBloomLevels][2];
    VkFramebuffer upFramebuffers[kUpLevels][2];
    VkFramebuffer ldrFramebuffers[2];
    VkFramebuffer displayFramebuffers[4]; // per swapchain image

    VkDescriptorSetLayout setLayout;
    VkDescriptorPool descriptorPool;
    VkSampler sampler; // linear, clamp-to-edge
    VkPipelineLayout pipelineLayout;
    // 0 prefilter, 1 down, 2 up, 3 composite, 4 final.
    VkPipeline pipelines[5];
    VkDescriptorSet sets[2][kSetsPerFrame];

    bool displayPassOpen;
    int biomeId;
    std::chrono::steady_clock::time_point startTime;

    VulkanPostProcess();
};

// Push constants (76 bytes, std430): must match the PostPush block
// in the post shaders exactly (same order, same types).
struct VulkanPostPush {
    float texelSize[2];
    float threshold;
    float knee;
    float scatter;
    float bloomIntensity;
    float exposure;
    float vibrance;
    float saturation;
    float contrast;
    float chroma;
    float fxaa;
    float sharpen;
    float vignette;
    float grain;
    float time;
    int biomeId;
    int debugView;
    float aoEnabled; // always 0.0 (SSAO compiled out, see the header)
};

// Creates the bloom/LDR images, the three post render passes +
// framebuffers, the descriptor pool/sets and the five post pipelines.
// False on any failure (partial state torn down; the caller falls
// back to post-off rendering).
bool VulkanPostProcessInit(VulkanPostProcess* post, VulkanDevice* device,
                           VulkanSwapchain* swapchain);
void VulkanPostProcessDestroy(VulkanPostProcess* post,
                              VulkanDevice* device);

// Resizes the whole chain to the swapchain's current extent after a
// swapchain recreation. Waits the device idle, drops the bloom/LDR
// images, their framebuffers and the per-image display framebuffers,
// rebuilds them at the new extent, re-points the borrowed HDR views (the
// swapchain recreates them on every rebuild) and rewrites the 13
// descriptor sets per frame. The render passes, sampler, pool and
// pipelines survive (they are extent independent). A surface format
// change cannot be absorbed here: the display pass and the final
// pipeline bake that format, so it returns false and the caller turns
// post off for the new chain. False on any other failure too (the chain
// is then unusable and must not be sampled).
bool VulkanPostProcessResize(VulkanPostProcess* post,
                             VulkanSwapchain* swapchain);

// Runs the whole chain on `cmd` for `frame` (0/1) into swapchain
// image `imageIndex`: transitions the HDR image to sampled, runs
// prefilter -> down -> up -> composite -> final, and LEAVES the
// display pass open for the GUI. The caller must have ended the
// main pass first. False when not initialized or a pass fails.
bool VulkanPostProcessRun(VulkanPostProcess* post, VkCommandBuffer cmd,
                          int frame, unsigned int imageIndex);

// Ends the display pass if it is open (no-op otherwise). Call
// before EndFrame / screenshot.
void VulkanPostProcessEndDisplayPass(VulkanPostProcess* post,
                                     VkCommandBuffer cmd);
// Re-opens the display pass on the same swapchain image with its contents
// preserved (initialLayout PRESENT_SRC_KHR, loadOp LOAD), for a caller
// that had to close it mid-frame (an offscreen thumbnail scope). No-op
// when the pass is already open or the image has no framebuffer.
void VulkanPostProcessResumeDisplayPass(VulkanPostProcess* post,
                                        VkCommandBuffer cmd,
                                        unsigned int imageIndex);
bool VulkanPostProcessDisplayPassOpen(VulkanPostProcess* post);

// Biome id for the composite's split-tone grade (0 = default).
// The backend does not track the scene biome yet; defaults to 0.
void VulkanPostProcessSetBiome(VulkanPostProcess* post, int biomeId);

// The display pass, for the pipelines init (GUI display variants).
VkRenderPass VulkanPostProcessDisplayPass(VulkanPostProcess* post);

} // namespace Caver

#endif // CAVER_VULKAN

#endif // CAVER_RENDER_VULKANPOSTPROCESS_H
