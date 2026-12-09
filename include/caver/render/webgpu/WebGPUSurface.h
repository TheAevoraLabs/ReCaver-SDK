// WebGPU surface, swapchain replacement, and frame attachment management.
// Credit: Quantum Creeper / Aevora Labs.
//
// Replaces VulkanSwapchain.h/.cpp/SDL.cpp (~2,678 LOC) with WebGPU's
// WGPUSurface + WGPUTexture attachments. WebGPU handles swapchain image
// acquisition, synchronization, and memory barriers internally, so no
// VkSemaphore/VkFence ring, VkFramebuffer cache, or VkRenderPass
// compatibility variants are required.
#ifndef CAVER_RENDER_WEBGPUSURFACE_H
#define CAVER_RENDER_WEBGPUSURFACE_H

#ifdef CAVER_WEBGPU

#include <webgpu/webgpu.h>
#include <cstdint>

namespace Caver {

// Dark slate clear colour (#14100D), matching kVulkanClearColor.
extern const float kWebGPUClearColor[4];

struct WebGPUSurface {
    WGPUInstance instance;
    WGPUAdapter adapter;
    WGPUDevice device;
    WGPUQueue queue;
    WGPUSurface surface; // borrowed or canvas-created

    WGPUTextureFormat colorFormat;
    WGPUTextureFormat hdrFormat;
    WGPUTextureFormat depthFormat;

    uint32_t width;
    uint32_t height;
    uint32_t sampleCount; // 1 or 4 (MSAA)
    bool postEnabled;
    bool initialized;
    bool hosted;

    // Transient per-frame swapchain texture + view (released on Present).
    WGPUTexture currentSwapTexture;
    WGPUTextureView currentSwapView;

    // Offscreen MSAA color, depth-stencil, and optional HDR resolve targets.
    WGPUTexture msaaColorTexture;
    WGPUTextureView msaaColorView;
    WGPUTexture depthTexture;
    WGPUTextureView depthView;
    WGPUTexture hdrTexture;
    WGPUTextureView hdrView;

    float clearColor[4];
};

bool WebGPUSurfaceInit(WebGPUSurface* state,
                       WGPUInstance instance,
                       WGPUAdapter adapter,
                       WGPUDevice device,
                       WGPUQueue queue,
                       WGPUSurface surface,
                       uint32_t width,
                       uint32_t height,
                       uint32_t sampleCount,
                       bool enablePost);

bool WebGPUSurfaceResize(WebGPUSurface* state, uint32_t width, uint32_t height);

bool WebGPUSurfaceAcquireFrame(WebGPUSurface* state);
void WebGPUSurfacePresent(WebGPUSurface* state);
void WebGPUSurfaceDestroyAttachments(WebGPUSurface* state);
void WebGPUSurfaceDestroy(WebGPUSurface* state);

void WebGPUSurfaceSetClearColor(WebGPUSurface* state,
                                float r, float g, float b, float a);

WGPUTextureView WebGPUSurfaceActiveColorTarget(const WebGPUSurface* state);
WGPUTextureView WebGPUSurfaceActiveResolveTarget(const WebGPUSurface* state);

} // namespace Caver

#endif // CAVER_WEBGPU
#endif // CAVER_RENDER_WEBGPUSURFACE_H
