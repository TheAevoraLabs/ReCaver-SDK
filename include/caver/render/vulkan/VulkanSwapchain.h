// Vulkan swapchain, surfaces and frame sync (CaverVulkan Phases 2-4).
// Credit: Quantum Creeper / Aevora Labs.
//
// Double-buffered frame harness (kMaxFramesInFlight = 2, per the plan;
// the architecture doc's "triple buffer" is superseded). Present mode:
// Android FIFO; desktop MAILBOX preferred with FIFO fallback.
//
// Render pass (Phase 3+): the Phase 2 clear-only pass is replaced by
// an MSAA HDR pass — RGBA16F multisampled colour (load CLEAR, store
// DONT_CARE) + D32F depth (load CLEAR 1.0, store DONT_CARE), resolved
// into the swapchain image (load DONT_CARE, store STORE, final
// PRESENT_SRC). MSAA and depth images are per frame-in-flight (2);
// framebuffers are cached per (imageIndex, frameIndex) (up to 8).
// BeginFrame leaves the pass open so the backend records draws into
// it; EndFrame ends the pass, submits and presents. The clear colour
// is stored in the swapchain (default #14100D) and read at BeginFrame
// — a SetClearColor one frame behind is the accepted cost (the engine
// always clears black in practice).
//
// Surfaces: Android via vkCreateAndroidSurfaceKHR from a JNI Surface
// (ANativeWindow_fromSurface); desktop via SDL_Vulkan_CreateSurface
// (VulkanSwapchainSDL.cpp — the tree uses SDL2, not GLFW, so the docs'
// glfwCreateWindowSurface path does not exist here); the probe via
// VK_EXT_headless_surface. The swapchain borrows the VkSurfaceKHR: the
// caller that created the surface destroys it.
//
// Screenshot: BeginScreenshot (called while a frame is begun, after
// all draws) ends the pass and records a copy of the swapchain image
// into a host-visible staging buffer; EndScreenshot (called after
// EndFrame, once the frame's fence has signalled) maps the buffer and
// writes a PPM. The swapchain image carries TRANSFER_SRC usage for
// this. Rows are written top-first: the backend's Y-flip makes row 0
// the top of the screen, which is also PPM's row 0.
#ifndef CAVER_RENDER_VULKANSWAPCHAIN_H
#define CAVER_RENDER_VULKANSWAPCHAIN_H

#ifdef CAVER_VULKAN

#include "VulkanDevice.h"
#include "VulkanPlatform.h"
#include <vulkan/vulkan.h>
#include <array>
#include <vector>

#ifdef CAVER_DESKTOP
#include "../DesktopPerformance.h"
#endif
namespace Caver {

// Dark slate clear colour, #14100D (plan Phase 2), as float RGBA.
extern const float kVulkanClearColor[4];

// Phase 7 post chain, resized when the chain is rebuilt. Borrowed, not
// owned; forward declared so this header stays independent of the post
// module (the swapchain only needs to hand it the new extent).
struct VulkanPostProcess;

struct VulkanSwapchain {
    // Frames in flight (plan value; the arch doc's triple buffer is
    // superseded).
    static const int kMaxFramesInFlight = 2;

    // Presentation resources follow the actual swapchain image count.

    VkSurfaceKHR surface; // borrowed, not owned
    VkSwapchainKHR swapchain;
    VkFormat format;
    VkExtent2D extent;
    // Active HDR render area inside the native-size frame attachment.
    VkExtent2D worldExtent{};
    bool hosted = false;
    VmaAllocation hostedAllocation = VK_NULL_HANDLE;
    unsigned int imageCount;
    std::vector<VkImage> images;
    std::vector<VkImageView> imageViews;
    // MSAA HDR render pass (colour + depth + resolve).
    VkRenderPass renderPass;
    // Phase 5 resume pass: identical attachments, but colour + depth
    // LOAD their previous contents instead of clearing, and start from
    // the attachment-optimal layouts. The shadow pass suspends the
    // main pass (EndMainPass) and resumes it here (BeginResumePass)
    // so the occluder draw does not wipe the frame; nothing has been
    // drawn yet at that point in practice, but LOAD is strictly safe.
    VkRenderPass resumeRenderPass;
    // Phase 7 HDR resolve target: when post-processing is on, the
    // main pass resolves MSAA into this per-frame RGBA16F image
    // (instead of the swapchain image) and the post chain reads it.
    // hdrRenderPass clears and resolves into the HDR image;
    // hdrResumeRenderPass is its LOAD twin (the shadow pass suspends
    // the main pass mid-frame and resumes it here).
    VkRenderPass hdrRenderPass;
    VkRenderPass hdrResumeRenderPass;
    VkImage hdrImages[kMaxFramesInFlight];
    VmaAllocation hdrAllocs[kMaxFramesInFlight];
    VkImageView hdrViews[kMaxFramesInFlight];
    std::vector<std::array<VkFramebuffer, kMaxFramesInFlight>> hdrFramebuffers;
    std::vector<std::array<VkFramebuffer, kMaxFramesInFlight>> hdrResumeFramebuffers;
    // Post on/off, chosen once at backend init (before the first
    // frame) from CAVER_VULKAN_POST. Selects the HDR vs direct pass
    // in BeginFrame/BeginResumePass. False by default.
    bool postEnabled;
    VkFormat colorFormat; // RGBA16F
    bool sampledDepth = false;
    VkFormat depthFormat; // D32_SFLOAT (fallbacks at init)
    VkSampleCountFlagBits msaaSamples;
    // Per-frame MSAA colour + depth images and views.
    VkImage msaaImages[kMaxFramesInFlight];
    VmaAllocation msaaAllocs[kMaxFramesInFlight];
    VkImageView msaaViews[kMaxFramesInFlight];
    VkImage depthImages[kMaxFramesInFlight];
    VmaAllocation depthAllocs[kMaxFramesInFlight];
    VkImageView depthViews[kMaxFramesInFlight];
    // Framebuffers[imageIndex][frameIndex].
    std::vector<std::array<VkFramebuffer, kMaxFramesInFlight>> framebuffers;
    // Resume-pass framebuffers (same attachments, resume render pass).
    std::vector<std::array<VkFramebuffer, kMaxFramesInFlight>> resumeFramebuffers;
    // True while the main pass (initial or resume) is open in the
    // current frame's command buffer. The shadow pass (Phase 5) and
    // the post display pass (Phase 7) suspend/resume it through
    // EndMainPass/BeginResumePass; EndFrame and BeginScreenshot end
    // whichever pass is open.
    bool renderPassOpen;
    VkCommandPool commandPools[kMaxFramesInFlight];
    VkCommandBuffer commandBuffers[kMaxFramesInFlight];
    VkSemaphore imageAvailableSemaphores[kMaxFramesInFlight];
    std::vector<VkSemaphore> renderFinishedSemaphores;
    VkFence inFlightFences[kMaxFramesInFlight];
#ifdef CAVER_DESKTOP
    static constexpr unsigned queryStride = 2 * (DesktopPerf::Count - DesktopPerf::GPU);
    unsigned marks[kMaxFramesInFlight]{};
    void Mark(VkCommandBuffer cmd, DesktopPerf::Metric pass, bool end);
#endif
    VkQueryPool timestampPool = VK_NULL_HANDLE;
    unsigned int timestampBits = 0;
    bool timestampsSubmitted[kMaxFramesInFlight]{};
    float completedGpuMs = -1.0f;
    int currentFrame;
    unsigned int imageIndex;
    bool frameBegun;
    // A present (or acquire) reported VK_ERROR_OUT_OF_DATE_KHR /
    // VK_SUBOPTIMAL_KHR: the chain no longer matches the surface and is
    // rebuilt by VulkanSwapchainRecreate at the next BeginFrame, before
    // the fence wait and the acquire.
    bool recreateRequested;
    // Post chain to resize when the chain is rebuilt (set by the
    // backend once VulkanPostProcessInit succeeded; null when post is
    // off). Borrowed, not owned.
    VulkanPostProcess* postProcess;
    bool initialized;
    // Clear colour read at BeginFrame (default kVulkanClearColor).
    float clearColor[4];
    // Screenshot staging (valid only while screenshotPending).
    VkBuffer screenshotBuffer;
    VmaAllocation screenshotAlloc;
    void* screenshotMapped;
    int screenshotFrame;
    bool screenshotPending;

    VulkanSwapchain()
        : surface(VK_NULL_HANDLE),
          swapchain(VK_NULL_HANDLE),
          format(VK_FORMAT_UNDEFINED),
          imageCount(0),
          renderPass(VK_NULL_HANDLE),
          resumeRenderPass(VK_NULL_HANDLE),
          hdrRenderPass(VK_NULL_HANDLE),
          hdrResumeRenderPass(VK_NULL_HANDLE),
          postEnabled(false),
          colorFormat(VK_FORMAT_UNDEFINED),
          depthFormat(VK_FORMAT_UNDEFINED),
          msaaSamples(VK_SAMPLE_COUNT_1_BIT),
          currentFrame(0),
          imageIndex(0),
          frameBegun(false),
          recreateRequested(false),
          postProcess(0),
          initialized(false),
          renderPassOpen(false),
          screenshotBuffer(VK_NULL_HANDLE),
          screenshotAlloc(VK_NULL_HANDLE),
          screenshotMapped(0),
          screenshotFrame(0),
          screenshotPending(false) {
        extent.width = 0;
        extent.height = 0;
        clearColor[0] = kVulkanClearColor[0];
        clearColor[1] = kVulkanClearColor[1];
        clearColor[2] = kVulkanClearColor[2];
        clearColor[3] = kVulkanClearColor[3];
        for (int i = 0; i < kMaxFramesInFlight; ++i) {
            msaaImages[i] = VK_NULL_HANDLE;
            msaaAllocs[i] = VK_NULL_HANDLE;
            msaaViews[i] = VK_NULL_HANDLE;
            depthImages[i] = VK_NULL_HANDLE;
            depthAllocs[i] = VK_NULL_HANDLE;
            depthViews[i] = VK_NULL_HANDLE;
            hdrImages[i] = VK_NULL_HANDLE;
            hdrAllocs[i] = VK_NULL_HANDLE;
            hdrViews[i] = VK_NULL_HANDLE;
            commandPools[i] = VK_NULL_HANDLE;
            commandBuffers[i] = VK_NULL_HANDLE;
            imageAvailableSemaphores[i] = VK_NULL_HANDLE;
            inFlightFences[i] = VK_NULL_HANDLE;
        }
    }
};

// Android: create a VkSurfaceKHR from a java android.view.Surface
// (the jobject passed from JNI). Acquires an ANativeWindow from the
// Surface; the caller owns the ANativeWindow and must release it after
// the surface is destroyed. Returns VK_NULL_HANDLE on failure.
// Android only; on other platforms returns VK_NULL_HANDLE.
VkSurfaceKHR VulkanSwapchainCreateAndroidSurface(VkInstance instance,
                                                 void* jniEnv,
                                                 void* surfaceObject);

// Android: create a VkSurfaceKHR from an already-acquired
// ANativeWindow* (from ANativeWindow_fromSurface). The window is
// borrowed: the caller keeps owning it and releases it after the
// surface is destroyed. This is the form the backend init uses, since
// the JNI layer acquires the window before any VkInstance exists.
// Android only; on other platforms returns VK_NULL_HANDLE.
VkSurfaceKHR VulkanSwapchainCreateAndroidSurfaceFromNativeWindow(
    VkInstance instance, void* nativeWindow);

// Desktop: create a VkSurfaceKHR for an SDL_Window* (passed as void*
// so this header stays SDL-free). Implemented in VulkanSwapchainSDL.cpp
// via SDL_Vulkan_CreateSurface; returns VK_NULL_HANDLE when SDL Vulkan
// support is unavailable at build time. Desktop only.
VkSurfaceKHR VulkanSwapchainCreateDesktopSurface(VkInstance instance,
                                                 void* sdlWindow);

// Probe: create a headless surface (VK_EXT_headless_surface). No
// window, no presentation target; the swapchain still runs the full
// acquire/clear/submit/present path against it. Returns false when the
// extension is absent.
bool VulkanSwapchainCreateHeadlessSurface(VkInstance instance,
                                          VkSurfaceKHR* outSurface);

// Creates the swapchain for `surface` (borrowed) at `width` x `height`
// plus the MSAA render pass, per-frame MSAA/depth images,
// framebuffers and the per-frame sync harness. Present mode: FIFO on
// Android, MAILBOX preferred with FIFO fallback on desktop. MSAA is
// 4x, clamped down by device support
// (format support + framebuffer sample counts); the chosen count is
// readable via VulkanSwapchainMsaaSamples and is what the pipelines
// must be created with. False on any failure (partial state torn
// down).
inline VkImageLayout VulkanSwapchainOutputLayout(const VulkanSwapchain* swapchain) {
    return swapchain->hosted ? VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL
                             : VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
}
bool VulkanSwapchainInitHosted(VulkanSwapchain* swapchain, const VulkanDevice* device,
                               unsigned int width, unsigned int height, bool enablePost,
                               bool enableDirectMSAA);

bool VulkanSwapchainInit(VulkanSwapchain* swapchain,
                         const VulkanDevice* device, VkSurfaceKHR surface,
                         unsigned int width, unsigned int height, bool enablePost,
                         bool enableDirectMSAA);

// Destroys the swapchain, views, render pass, framebuffers, MSAA and
// depth images, command pools and sync objects. Does NOT destroy the
// borrowed surface. Safe on a default-constructed swapchain.
void VulkanSwapchainDestroy(VulkanSwapchain* swapchain,
                            const VulkanDevice* device);

// Rebuilds the swapchain in place for `width` x `height` (a window
// resize, Android rotation or surface change). Waits for the device to
// go idle, retires the old chain through vkCreateSwapchainKHR's
// oldSwapchain so the surface is never unattached, then recreates the
// swapchain images and views, the per-frame MSAA colour/depth images,
// the HDR resolve images, all four framebuffer sets and the frame-sync
// harness. The render passes, the surface format and the MSAA count are
// carried over (they do not change on a resize, and rebuilding them
// would invalidate every pipeline the backend holds); a surface that no
// longer supports the current format fails here instead. The attached
// post chain (postProcess) is resized to the new extent, and post is
// disabled for the new chain if that fails. Swallows any pending
// screenshot (its staging buffer belongs to the old extent). Frame
// indices restart at 0. Safe to call between frames; false on failure,
// in which case the target generation must be rebuilt; passes remain owned.
// Detach just the WSI generation; retain the compatible render passes and
// device resources. Resume validates the original format and rebuilds targets.
void VulkanSwapchainDetachSurface(VulkanSwapchain* swapchain,
                                  const VulkanDevice* device);
bool VulkanSwapchainAttachSurface(VulkanSwapchain* swapchain,
                                  const VulkanDevice* device, VkSurfaceKHR surface,
                                  unsigned int width, unsigned int height);

bool VulkanSwapchainRecreate(VulkanSwapchain* swapchain,
                             const VulkanDevice* device,
                             unsigned int width, unsigned int height);

// Sets the clear colour read at the next BeginFrame (RGBA floats).
// The pass clears from this stored value, so a SetClearColor lands
// one frame behind — accepted (the engine always clears black).
void VulkanSwapchainSetClearColor(VulkanSwapchain* swapchain,
                                  float r, float g, float b, float a);

// Begins one frame: waits the in-flight fence, acquires the next image
// and begins the MSAA render pass (clearing colour + depth) into the
// frame's command buffer, leaving the pass OPEN for the backend to
// record draws into. VK_ERROR_OUT_OF_DATE_KHR from the acquire rebuilds
// the chain (VulkanSwapchainRecreate) and acquires once more;
// VK_SUBOPTIMAL_KHR presents this frame and retires the chain at the
// next begin. False when acquisition fails for any other reason, or
// when a required rebuild fails. Idempotent: false when a frame is
// already begun.
bool VulkanSwapchainBeginFrame(VulkanSwapchain* swapchain,
                               const VulkanDevice* device);

// Ends the frame begun by BeginFrame: ends the render pass, ends the
// command buffer, submits it and presents. Advances the frame index.
// VK_ERROR_OUT_OF_DATE_KHR / VK_SUBOPTIMAL_KHR from the present count
// as a presented frame and only request a rebuild at the next begin
// (recreateRequested). False when submit or present fails.
bool VulkanSwapchainEndFrame(VulkanSwapchain* swapchain,
                             const VulkanDevice* device);

// Begins the main scene/GUI MSAA pass (clearing colour + depth) into the
// frame's command buffer, leaving the pass OPEN. Called by BeginScene or
// by the first draw of the frame.
bool VulkanSwapchainBeginMainPass(VulkanSwapchain* swapchain,
                                 const VulkanDevice* device);

// Ends the open main pass without submitting (Phase 5 shadow pass /
// Phase 7 display pass suspend it mid-frame and resume it after).
// False when no main pass is open.
bool VulkanSwapchainEndMainPass(VulkanSwapchain* swapchain,
                                const VulkanDevice* device);

// Re-begins the main pass after EndMainPass, preserving the colour +
// depth contents (LOAD). False when no frame is begun or a pass is
// already open.
bool VulkanSwapchainBeginResumePass(VulkanSwapchain* swapchain,
                                    const VulkanDevice* device);

// Waits for one frame slot's fence. Used by the one-shot shadow
// dump: the caller captures the frame index before EndFrame (which
// advances the current frame) and waits after EndFrame.
bool VulkanSwapchainWaitFrame(VulkanSwapchain* swapchain,
                              const VulkanDevice* device, int frame);

// One-shot clear + present without an explicit Begin/End pair (used by
// RenderingContext::Clear under Vulkan when no frame is in flight).
// A no-op returning true when a frame is already begun (the pass
// clears then).
bool VulkanSwapchainClearPresent(VulkanSwapchain* swapchain,
                                 const VulkanDevice* device);

// The frame's command buffer (valid only while a frame is begun).
VkCommandBuffer VulkanSwapchainCommandBuffer(VulkanSwapchain* swapchain);

// The MSAA render pass (valid after init).
VkRenderPass VulkanSwapchainRenderPass(VulkanSwapchain* swapchain);

// Phase 7: the HDR main pass (resolve -> per-frame RGBA16F image),
// valid after init when post is on.
VkRenderPass VulkanSwapchainHdrRenderPass(VulkanSwapchain* swapchain);

// Phase 7: the per-frame HDR resolve image view (post on only).
VkImageView VulkanSwapchainHdrView(VulkanSwapchain* swapchain, int frame);

// Phase 7: the per-frame HDR resolve image itself (for the post
// chain's layout-transition barrier).
VkImage VulkanSwapchainHdrImage(VulkanSwapchain* swapchain, int frame);

// Phase 7: read the post on/off flag (default false).
bool VulkanSwapchainPostEnabled(VulkanSwapchain* swapchain);

// Phase 7: set the post on/off flag. Call once, right after init and
// before the first frame; the pass selection in BeginFrame /
// BeginResumePass follows it.
// Legacy configuration setter; active target graphs cannot change pass families.
void VulkanSwapchainSetPostEnabled(VulkanSwapchain* swapchain, bool enabled);

// Only before creating pipelines, if the optional post graph failed to initialize.
bool VulkanSwapchainFallbackToDirect(VulkanSwapchain* swapchain,
                                     const VulkanDevice* device);

// Swapchain image format / extent / image count / one image view, for
// the post module's display pass (Phase 7).
VkFormat VulkanSwapchainFormat(VulkanSwapchain* swapchain);
VkExtent2D VulkanSwapchainExtent(VulkanSwapchain* swapchain);
unsigned int VulkanSwapchainImageCount(VulkanSwapchain* swapchain);
VkImageView VulkanSwapchainImageView(VulkanSwapchain* swapchain,
                                     unsigned int index);

// The MSAA sample count chosen at init (pipelines must match it).
VkSampleCountFlagBits
VulkanSwapchainMsaaSamples(VulkanSwapchain* swapchain);

// The current frame-in-flight index (0 or 1).
int VulkanSwapchainCurrentFrame(VulkanSwapchain* swapchain);

// Ends the render pass and records a copy of the swapchain image
// into a host-visible staging buffer, in the frame's command buffer.
// Call while a frame is begun, after all draws. The copy is submitted
// by the following EndFrame; call VulkanSwapchainEndScreenshot after
// EndFrame to write the file. False when no frame is begun or a
// screenshot is already pending.
bool VulkanSwapchainBeginScreenshot(VulkanSwapchain* swapchain,
                                    const VulkanDevice* device);

// Phase 7: same staging copy as BeginScreenshot, but assumes NO
// render pass is open (the post display pass was already ended by
// the backend). False when a pass is still open or a screenshot is
// already pending.
bool VulkanSwapchainCopyScreenshot(VulkanSwapchain* swapchain,
                                   const VulkanDevice* device);

// Waits the screenshot frame's fence, maps the staging buffer and
// writes it as a binary PPM (P6, 8-bit RGB, top row first) to `path`.
// The swapchain format may be B8G8R8A8 or R8G8B8A8; the channels are
// un-swizzled here. False when no screenshot is pending.
bool VulkanSwapchainEndScreenshot(VulkanSwapchain* swapchain,
                                  const VulkanDevice* device,
                                  const char* path);

} // namespace Caver

#endif // CAVER_VULKAN

#endif // CAVER_RENDER_VULKANSWAPCHAIN_H
