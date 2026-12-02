// Vulkan dynamic loader (CaverVulkan Phases 1-2). Credit: Quantum
// Creeper / Aevora Labs.
//
// The plan's ALTERNATIVE loader, implemented instead of volk: dlopen the
// system Vulkan loader at runtime and resolve every entry point through
// vkGetInstanceProcAddr. Nothing in the fork links -lvulkan at build
// time (desktop has no libvulkan.so link symlink at all) and nothing
// depends on volk, so a device without Vulkan support fails the loader
// probe cleanly and the engine falls back to ES1 instead of failing to
// load. Every function the backend uses lives in the table below; later
// phases extend the X-macro lists, they never add a static link.
#ifndef CAVER_RENDER_VULKANLOADER_H
#define CAVER_RENDER_VULKANLOADER_H

#ifdef CAVER_VULKAN

#include "VulkanPlatform.h"
#include <vulkan/vulkan.h>

namespace Caver {

// Global functions: resolved from the dlopen handle via dlsym (loaded
// with a NULL instance through vkGetInstanceProcAddr where the spec
// requires it).
#define CAVER_VK_GLOBAL_FUNCTIONS(X) \
    X(vkCreateInstance, PFN_vkCreateInstance) \
    X(vkEnumerateInstanceExtensionProperties, \
      PFN_vkEnumerateInstanceExtensionProperties) \
    X(vkEnumerateInstanceLayerProperties, \
      PFN_vkEnumerateInstanceLayerProperties) \
    X(vkEnumerateInstanceVersion, PFN_vkEnumerateInstanceVersion)

// Instance functions: resolved with vkGetInstanceProcAddr(instance, name)
// after vkCreateInstance. Every entry here is required: a loader that
// cannot resolve one cannot run the backend.
#define CAVER_VK_INSTANCE_FUNCTIONS(X) \
    X(vkDestroyInstance, PFN_vkDestroyInstance) \
    X(vkEnumeratePhysicalDevices, PFN_vkEnumeratePhysicalDevices) \
    X(vkGetPhysicalDeviceProperties, PFN_vkGetPhysicalDeviceProperties) \
    X(vkGetPhysicalDeviceFeatures, PFN_vkGetPhysicalDeviceFeatures) \
    X(vkGetPhysicalDeviceQueueFamilyProperties, \
      PFN_vkGetPhysicalDeviceQueueFamilyProperties) \
    X(vkGetPhysicalDeviceMemoryProperties, \
      PFN_vkGetPhysicalDeviceMemoryProperties) \
    X(vkGetPhysicalDeviceSurfaceSupportKHR, \
      PFN_vkGetPhysicalDeviceSurfaceSupportKHR) \
    X(vkGetPhysicalDeviceSurfaceCapabilitiesKHR, \
      PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR) \
    X(vkGetPhysicalDeviceSurfaceFormatsKHR, \
      PFN_vkGetPhysicalDeviceSurfaceFormatsKHR) \
    X(vkGetPhysicalDeviceSurfacePresentModesKHR, \
      PFN_vkGetPhysicalDeviceSurfacePresentModesKHR) \
    X(vkEnumerateDeviceExtensionProperties, \
      PFN_vkEnumerateDeviceExtensionProperties) \
    X(vkGetPhysicalDeviceFormatProperties, \
      PFN_vkGetPhysicalDeviceFormatProperties) \
    X(vkCreateDevice, PFN_vkCreateDevice) \
    X(vkDestroySurfaceKHR, PFN_vkDestroySurfaceKHR) \
    X(vkGetDeviceProcAddr, PFN_vkGetDeviceProcAddr)

// Optional instance functions: the platform surface constructors.
// Only the current platform's constructor is listed: vulkan.h
// includes <windows.h> for the Win32 platform and <xcb/xcb.h> for
// XCB, so a TU cannot name another platform's PFN type. Each entry
// is null when the matching extension is absent; callers must
// null-check them.
#if defined(__ANDROID__)
#define CAVER_VK_PLATFORM_SURFACE_FUNCTION(X) \
    X(vkCreateAndroidSurfaceKHR, PFN_vkCreateAndroidSurfaceKHR)
#elif defined(_WIN32)
#define CAVER_VK_PLATFORM_SURFACE_FUNCTION(X) \
    X(vkCreateWin32SurfaceKHR, PFN_vkCreateWin32SurfaceKHR)
#elif defined(__linux__)
#define CAVER_VK_PLATFORM_SURFACE_FUNCTION(X) \
    X(vkCreateXcbSurfaceKHR, PFN_vkCreateXcbSurfaceKHR) \
    X(vkCreateWaylandSurfaceKHR, PFN_vkCreateWaylandSurfaceKHR)
#else
#define CAVER_VK_PLATFORM_SURFACE_FUNCTION(X)
#endif
#define CAVER_VK_INSTANCE_OPTIONAL_FUNCTIONS(X) \
    CAVER_VK_PLATFORM_SURFACE_FUNCTION(X) \
    X(vkCreateHeadlessSurfaceEXT, PFN_vkCreateHeadlessSurfaceEXT)

// Device functions: resolved with vkGetDeviceProcAddr(device, name)
// after vkCreateDevice. The first block is the Phase 1-2 core set
// (device, sync, clear pass); VMA's dynamic table is filled from the
// same pointers (see VulkanDevice.cpp). The second block is the
// Phase 3-4 set (shaders, descriptors, pipelines, draw commands,
// image uploads). All are core Vulkan 1.0, so every entry is
// required, exactly like the first block.
#define CAVER_VK_DEVICE_FUNCTIONS(X) \
    X(vkDestroyDevice, PFN_vkDestroyDevice) \
    X(vkGetDeviceQueue, PFN_vkGetDeviceQueue) \
    X(vkDeviceWaitIdle, PFN_vkDeviceWaitIdle) \
    X(vkQueueSubmit, PFN_vkQueueSubmit) \
    X(vkQueueWaitIdle, PFN_vkQueueWaitIdle) \
    X(vkCreateSemaphore, PFN_vkCreateSemaphore) \
    X(vkDestroySemaphore, PFN_vkDestroySemaphore) \
    X(vkCreateFence, PFN_vkCreateFence) \
    X(vkDestroyFence, PFN_vkDestroyFence) \
    X(vkWaitForFences, PFN_vkWaitForFences) \
    X(vkResetFences, PFN_vkResetFences) \
    X(vkCreateCommandPool, PFN_vkCreateCommandPool) \
    X(vkDestroyCommandPool, PFN_vkDestroyCommandPool) \
    X(vkAllocateCommandBuffers, PFN_vkAllocateCommandBuffers) \
    X(vkFreeCommandBuffers, PFN_vkFreeCommandBuffers) \
    X(vkBeginCommandBuffer, PFN_vkBeginCommandBuffer) \
    X(vkEndCommandBuffer, PFN_vkEndCommandBuffer) \
    X(vkResetCommandBuffer, PFN_vkResetCommandBuffer) \
    X(vkCmdBeginRenderPass, PFN_vkCmdBeginRenderPass) \
    X(vkCmdEndRenderPass, PFN_vkCmdEndRenderPass) \
    X(vkCreateImageView, PFN_vkCreateImageView) \
    X(vkDestroyImageView, PFN_vkDestroyImageView) \
    X(vkCreateRenderPass, PFN_vkCreateRenderPass) \
    X(vkDestroyRenderPass, PFN_vkDestroyRenderPass) \
    X(vkCreateFramebuffer, PFN_vkCreateFramebuffer) \
    X(vkDestroyFramebuffer, PFN_vkDestroyFramebuffer) \
    X(vkCreateBuffer, PFN_vkCreateBuffer) \
    X(vkDestroyBuffer, PFN_vkDestroyBuffer) \
    X(vkCreateImage, PFN_vkCreateImage) \
    X(vkDestroyImage, PFN_vkDestroyImage) \
    X(vkAllocateMemory, PFN_vkAllocateMemory) \
    X(vkFreeMemory, PFN_vkFreeMemory) \
    X(vkMapMemory, PFN_vkMapMemory) \
    X(vkUnmapMemory, PFN_vkUnmapMemory) \
    X(vkBindBufferMemory, PFN_vkBindBufferMemory) \
    X(vkBindImageMemory, PFN_vkBindImageMemory) \
    X(vkGetBufferMemoryRequirements, PFN_vkGetBufferMemoryRequirements) \
    X(vkGetImageMemoryRequirements, PFN_vkGetImageMemoryRequirements) \
    X(vkFlushMappedMemoryRanges, PFN_vkFlushMappedMemoryRanges) \
    X(vkInvalidateMappedMemoryRanges, PFN_vkInvalidateMappedMemoryRanges) \
    X(vkCmdCopyBuffer, PFN_vkCmdCopyBuffer) \
    X(vkCreateShaderModule, PFN_vkCreateShaderModule) \
    X(vkDestroyShaderModule, PFN_vkDestroyShaderModule) \
    X(vkCreateDescriptorSetLayout, PFN_vkCreateDescriptorSetLayout) \
    X(vkDestroyDescriptorSetLayout, PFN_vkDestroyDescriptorSetLayout) \
    X(vkCreateDescriptorPool, PFN_vkCreateDescriptorPool) \
    X(vkDestroyDescriptorPool, PFN_vkDestroyDescriptorPool) \
    X(vkAllocateDescriptorSets, PFN_vkAllocateDescriptorSets) \
    X(vkFreeDescriptorSets, PFN_vkFreeDescriptorSets) \
    X(vkUpdateDescriptorSets, PFN_vkUpdateDescriptorSets) \
    X(vkCreatePipelineLayout, PFN_vkCreatePipelineLayout) \
    X(vkDestroyPipelineLayout, PFN_vkDestroyPipelineLayout) \
    X(vkCreatePipelineCache, PFN_vkCreatePipelineCache) \
    X(vkDestroyPipelineCache, PFN_vkDestroyPipelineCache) \
    X(vkCreateQueryPool, PFN_vkCreateQueryPool) \
    X(vkDestroyQueryPool, PFN_vkDestroyQueryPool) \
    X(vkGetQueryPoolResults, PFN_vkGetQueryPoolResults) \
    X(vkCmdResetQueryPool, PFN_vkCmdResetQueryPool) \
    X(vkCmdWriteTimestamp, PFN_vkCmdWriteTimestamp) \
    X(vkCreateGraphicsPipelines, PFN_vkCreateGraphicsPipelines) \
    X(vkDestroyPipeline, PFN_vkDestroyPipeline) \
    X(vkCreateSampler, PFN_vkCreateSampler) \
    X(vkDestroySampler, PFN_vkDestroySampler) \
    X(vkCmdBindPipeline, PFN_vkCmdBindPipeline) \
    X(vkCmdBindVertexBuffers, PFN_vkCmdBindVertexBuffers) \
    X(vkCmdBindIndexBuffer, PFN_vkCmdBindIndexBuffer) \
    X(vkCmdBindDescriptorSets, PFN_vkCmdBindDescriptorSets) \
    X(vkCmdPushConstants, PFN_vkCmdPushConstants) \
    X(vkCmdDraw, PFN_vkCmdDraw) \
    X(vkCmdDrawIndexed, PFN_vkCmdDrawIndexed) \
    X(vkCmdSetViewport, PFN_vkCmdSetViewport) \
    X(vkCmdSetScissor, PFN_vkCmdSetScissor) \
    X(vkCmdPipelineBarrier, PFN_vkCmdPipelineBarrier) \
    X(vkCmdCopyBufferToImage, PFN_vkCmdCopyBufferToImage) \
    X(vkCmdCopyImageToBuffer, PFN_vkCmdCopyImageToBuffer) \
    X(vkCmdClearColorImage, PFN_vkCmdClearColorImage) \
    X(vkCmdClearDepthStencilImage, PFN_vkCmdClearDepthStencilImage)

// Optional device functions: the VK_KHR_swapchain entry points and
// the 1.1/1.3 helpers VMA uses when they exist.
//
// Swapchain entries are lenient ON PURPOSE: vkGetDeviceProcAddr
// returns null for an extension function whose extension was not
// enabled at vkCreateDevice, and a device-only init (no surface yet)
// enables VK_KHR_swapchain only when the device supports it — a
// swapchain-less device must still pass device init. Callers that
// need a swapchain (VulkanSwapchainInit/Begin/EndFrame) null-check
// these entries and fail loudly instead of calling through null.
#define CAVER_VK_DEVICE_SWAPCHAIN_FUNCTIONS(X) \
    X(vkQueuePresentKHR, PFN_vkQueuePresentKHR) \
    X(vkCreateSwapchainKHR, PFN_vkCreateSwapchainKHR) \
    X(vkDestroySwapchainKHR, PFN_vkDestroySwapchainKHR) \
    X(vkGetSwapchainImagesKHR, PFN_vkGetSwapchainImagesKHR) \
    X(vkAcquireNextImageKHR, PFN_vkAcquireNextImageKHR)

// Optional device functions: the 1.1/1.3 helpers VMA uses when they
// exist. Null on a 1.0 device; VMA only calls them when non-null, so
// their absence must not fail device setup.
#define CAVER_VK_DEVICE_OPTIONAL_FUNCTIONS(X) \
    X(vkGetBufferMemoryRequirements2KHR, \
      PFN_vkGetBufferMemoryRequirements2KHR) \
    X(vkGetImageMemoryRequirements2KHR, \
      PFN_vkGetImageMemoryRequirements2KHR) \
    X(vkBindBufferMemory2KHR, PFN_vkBindBufferMemory2KHR) \
    X(vkBindImageMemory2KHR, PFN_vkBindImageMemory2KHR) \
    X(vkGetPhysicalDeviceMemoryProperties2KHR, \
      PFN_vkGetPhysicalDeviceMemoryProperties2KHR) \
    X(vkGetPhysicalDeviceProperties2KHR, \
      PFN_vkGetPhysicalDeviceProperties2KHR) \
    X(vkGetDeviceBufferMemoryRequirements, \
      PFN_vkGetDeviceBufferMemoryRequirements) \
    X(vkGetDeviceImageMemoryRequirements, \
      PFN_vkGetDeviceImageMemoryRequirements)

struct VulkanFunctions {
#define CAVER_VK_DECLARE_MEMBER(name, type) type name;
    PFN_vkGetInstanceProcAddr vkGetInstanceProcAddr;
    CAVER_VK_GLOBAL_FUNCTIONS(CAVER_VK_DECLARE_MEMBER)
    CAVER_VK_INSTANCE_FUNCTIONS(CAVER_VK_DECLARE_MEMBER)
    CAVER_VK_INSTANCE_OPTIONAL_FUNCTIONS(CAVER_VK_DECLARE_MEMBER)
    CAVER_VK_DEVICE_FUNCTIONS(CAVER_VK_DECLARE_MEMBER)
    CAVER_VK_DEVICE_SWAPCHAIN_FUNCTIONS(CAVER_VK_DECLARE_MEMBER)
    CAVER_VK_DEVICE_OPTIONAL_FUNCTIONS(CAVER_VK_DECLARE_MEMBER)
#undef CAVER_VK_DECLARE_MEMBER
};

// dlopen libvulkan.so.1, fall back to libvulkan.so (Android has no
// versioned name), and resolve vkGetInstanceProcAddr + the global
// functions. Safe to call more than once (second call is a no-op true).
// False when no Vulkan loader library exists on the device: the caller
// must fall back to ES1, never crash.
bool VulkanLoaderLoad();

// True once VulkanLoaderLoad has succeeded.
bool VulkanLoaderIsLoaded();

// The resolved table. Valid only after VulkanLoaderLoad returns true.
// The instance/device members are null until VulkanLoaderLoadInstance /
// VulkanLoaderLoadDeviceFunctions have run for a live instance/device.
const VulkanFunctions& VulkanLoaderFunctions();

// Resolve the instance-level table for a live VkInstance. The optional
// surface-creation entries stay null when their extension is absent.
bool VulkanLoaderLoadInstanceFunctions(VkInstance instance);

// Resolve the device-level table for a live VkDevice.
bool VulkanLoaderLoadDeviceFunctions(VkDevice device);

// Unload the library. Only call after every instance/device is
// destroyed; the backend shutdown path owns this.
void VulkanLoaderUnload();

} // namespace Caver

#endif // CAVER_VULKAN

#endif // CAVER_RENDER_VULKANLOADER_H
