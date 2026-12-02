// Offscreen thumbnail render target (CaverVulkan Phase 8). Credit:
// Quantum Creeper / Aevora Labs.
//
// The Vulkan twin of the GL3 thumbnail FBO (GL3BackendBeginThumbnail /
// GL3BackendEndThumbnail): a small transient colour+depth target the
// backend renders a preview scene into so the GUI can then draw the
// result as a texture. The GL3 path is used for the profile panel's
// miniature 3D previews; there is no save-slot thumbnail capture in
// this tree (RenderSaveSlotThumbnail does not exist), so this target
// serves the same preview scope.
//
// Why it is a separate pass rather than a subregion of the frame:
//   - The main pass resolves into the swapchain image (or the per-frame
//     HDR image), so anything drawn into it lands on screen. An
//     offscreen capture has to be its own render pass with its own
//     attachments; switching framebuffers inside the main pass is a
//     validation error, and layout-transitioning the swapchain image
//     mid-pass is worse.
//   - The target is 1x sampled and R8G8B8A8_UNORM (a texture the GUI
//     can sample), so it is NOT render-pass compatible with the MSAA
//     world/GUI pipelines. The backend therefore suspends the main pass
//     for the scope and refuses to record world/GUI draws into it (see
//     the gates in VulkanBackend.cpp); those need thumbnail-compatible
//     pipelines, which arrive with the first real consumer.
//
// The colour attachment is left in SHADER_READ_ONLY_OPTIMAL by the pass,
// ready to be sampled with VulkanThumbnailView(). Created lazily at the
// requested size and kept for reuse; a size change reallocates.
#ifndef CAVER_RENDER_VULKANTHUMBNAIL_H
#define CAVER_RENDER_VULKANTHUMBNAIL_H

#ifdef CAVER_VULKAN

#include "VulkanPlatform.h"
#include <vulkan/vulkan.h>
#include <vk_mem_alloc.h>

namespace Caver {

struct VulkanDevice;

struct VulkanThumbnail {
    bool initialized;
    VulkanDevice* device; // borrowed
    int width;
    int height;
    int usedWidth;
    int usedHeight;
    VkFormat colorFormat; // R8G8B8A8_UNORM
    VkFormat depthFormat; // D32_SFLOAT (fallbacks at init)
    VkImage colorImage;
    VmaAllocation colorAlloc;
    VkImageView colorView;
    VkImage depthImage;
    VmaAllocation depthAlloc;
    VkImageView depthView;
    VkRenderPass renderPass;
    VkFramebuffer framebuffer;
    // True between VulkanThumbnailBegin and VulkanThumbnailEnd.
    bool passOpen;

    VulkanThumbnail();
};

// Creates (or re-creates, when the size changed) the target. False on
// any failure (partial state left for Destroy).
bool VulkanThumbnailInit(VulkanThumbnail* thumbnail, VulkanDevice* device,
                         int width, int height);

// Destroys the pass, framebuffer, images and views. Safe on a
// default-constructed target.
void VulkanThumbnailDestroy(VulkanThumbnail* thumbnail,
                            VulkanDevice* device);

// Begins the offscreen pass on `cmd`, clearing colour to `clearColor`
// (RGBA) and depth to 1.0, and sets the viewport/scissor to the target
// size. `cmd` must be outside any other render pass. False when no
// target exists or the pass is already open.
bool VulkanThumbnailBegin(VulkanThumbnail* thumbnail, VkCommandBuffer cmd,
                          const VkClearValue& clearColor);

// Ends the pass begun by VulkanThumbnailBegin. False when none is open.
bool VulkanThumbnailEnd(VulkanThumbnail* thumbnail, VkCommandBuffer cmd);

// The colour view (SHADER_READ_ONLY_OPTIMAL once a pass has ended).
// Null when not initialized.
VkImageView VulkanThumbnailView(VulkanThumbnail* thumbnail);

// The target's render pass, for the pipeline sets baked against it
// (VulkanPipelinesSetThumbnailPass). Null when not initialized.
VkRenderPass VulkanThumbnailRenderPass(VulkanThumbnail* thumbnail);

// Backend accessor (implemented in VulkanBackend.cpp; declared here so
// the GL-shaped VulkanBackend.h stays free of Vulkan types). The view of
// the target the last thumbnail scope rendered into, or VK_NULL_HANDLE
// when none exists or a scope is still open.
struct RenderingContext;
VkImageView VulkanBackendGetThumbnailView(RenderingContext* context);

} // namespace Caver

#endif // CAVER_VULKAN

#endif // CAVER_RENDER_VULKANTHUMBNAIL_H
