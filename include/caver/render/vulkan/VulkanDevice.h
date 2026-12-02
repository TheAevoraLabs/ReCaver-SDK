// Vulkan physical/logical device (CaverVulkan Phase 1). Credit:
// Quantum Creeper / Aevora Labs.
//
// Owns the VkInstance, the scored VkPhysicalDevice, the VkDevice with
// its graphics/present/transfer queues, and the VMA allocator. Device
// selection follows VULKAN_BACKEND_ARCHITECTURE.md section 2A.2:
// Discrete > Integrated, samplerAnisotropy + depthClamp mandatory.
// Everything is resolved through the dlopen loader (VulkanLoader.h);
// nothing here links libvulkan.
#ifndef CAVER_RENDER_VULKANDEVICE_H
#define CAVER_RENDER_VULKANDEVICE_H

#ifdef CAVER_VULKAN

// VMA must use the dynamic function table (resolved at runtime from
// the loader), never static vk* symbols: the fork does not link
// libvulkan, so a static reference would be an undefined symbol at
// link time. These defines must precede every vk_mem_alloc.h inclusion
// in every TU (VulkanDevice.cpp and VulkanVMA.cpp).
#define VMA_STATIC_VULKAN_FUNCTIONS 0
#define VMA_DYNAMIC_VULKAN_FUNCTIONS 1
// VMA's aligned allocator: its own posix_memalign branch is taken on
// Android, and on Linux only when compiling against libstdc++
// (__GLIBCXX__); a libc++ build at gnu++14 falls through to a
// VMA_ASSERT(0) stub that returns null and then segfaults inside
// vmaCreateAllocator (proven by the SwiftShader probe 2026-11-05).
// Provide the POSIX pair explicitly so the allocator works at gnu++14
// on every STL and platform; identical behaviour to VMA's own branch.
#include "../../../platform/OS.h"
#include <cstddef>
namespace {
inline void* CaverVmaAlignedAlloc(size_t size, size_t alignment) {
    return Caver::OS::AlignedAlloc(size, alignment);
}
inline void CaverVmaAlignedFree(void* ptr) { Caver::OS::AlignedFree(ptr); }
} // namespace
#define VMA_SYSTEM_ALIGNED_MALLOC(size, alignment) \
    CaverVmaAlignedAlloc((size), (alignment))
#define VMA_SYSTEM_ALIGNED_FREE(ptr) CaverVmaAlignedFree(ptr)
#include "VulkanPlatform.h"
#include <vk_mem_alloc.h>
#include <vulkan/vulkan.h>

namespace Caver {

struct VulkanDevice {
    VkInstance instance;
    VkPhysicalDevice physicalDevice;
    VkDevice device;
    VkQueue graphicsQueue;
    VkQueue presentQueue;
    VkQueue transferQueue;
    unsigned int graphicsQueueFamily;
    unsigned int presentQueueFamily;
    unsigned int transferQueueFamily;
    VkPhysicalDeviceProperties properties;
    VkPhysicalDeviceFeatures features;
    VkPhysicalDeviceMemoryProperties memoryProperties;
    VmaAllocator allocator;
    VkPipelineCache pipelineCache = VK_NULL_HANDLE;
    // True when a surface was supplied and the present queue was
    // validated against it. False for a device-only (headless) init,
    // where presentQueue aliases the graphics queue.
    bool hasSurface;
    bool initialized;
    bool ownsHandles = true;

    VulkanDevice()
        : instance(VK_NULL_HANDLE),
          physicalDevice(VK_NULL_HANDLE),
          device(VK_NULL_HANDLE),
          graphicsQueue(VK_NULL_HANDLE),
          presentQueue(VK_NULL_HANDLE),
          transferQueue(VK_NULL_HANDLE),
          graphicsQueueFamily(0),
          presentQueueFamily(0),
          transferQueueFamily(0),
          allocator(VK_NULL_HANDLE),
          hasSurface(false),
          initialized(false) {}
};

// Creates the instance, picks the best physical device, creates the
// logical device and the VMA allocator. `surface` may be VK_NULL_HANDLE
// for a device-only (headless) init: the present queue then aliases the
// graphics queue and no swapchain extension is requested. `surface`
// non-null requires VK_KHR_swapchain support on the chosen device and
// a present-capable queue family. Returns false on any failure, with
// the reason logged; a partial init is fully torn down, never left
// half-alive. `enableValidation` requests VK_LAYER_KHRONOS_validation
// when the layer is present; its absence is not an error.
bool VulkanDeviceInit(VulkanDevice* device, VkSurfaceKHR surface,
                      bool enableValidation);

// Uses the host's device and graphics queue. The host retains their ownership.
bool VulkanDeviceAdopt(VulkanDevice* device, VkInstance instance,
                       VkPhysicalDevice physicalDevice, VkDevice logicalDevice,
                       VkQueue queue, unsigned int family);

// Destroys the allocator, device and instance. Safe on a
// default-constructed or partially-initialized device.
void VulkanDeviceShutdown(VulkanDevice* device);

// Phase 1 gate output: physical device name, vendor ID, Vulkan API
// version and memory heap sizes, one block on stderr.
void VulkanDeviceLogInfo(const VulkanDevice* device);

// Device scoring, exposed for the probe: Discrete > Integrated, 0 when
// samplerAnisotropy or depthClamp is missing, plus maxImageDimension2D.
// A surface, when given, must have a present-capable queue family or
// the score is 0.
int VulkanDeviceScore(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface);

} // namespace Caver

#endif // CAVER_VULKAN

#endif // CAVER_RENDER_VULKANDEVICE_H
