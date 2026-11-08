// One-shot staging uploads (CaverVulkan Phase 4). Credit: Quantum
// Creeper / Aevora Labs.
//
// Texture and static-mesh uploads happen at load time, outside any
// frame, so they use a transient command buffer + fence and wait for
// completion before returning. Per-frame dynamic updates (skinned
// mesh VBO refreshes) do NOT use these — the backend stages those
// through the ring buffer into the frame's own command buffer.
#ifndef CAVER_RENDER_VULKANUPLOAD_H
#define CAVER_RENDER_VULKANUPLOAD_H

#ifdef CAVER_VULKAN

#include "VulkanPlatform.h"
#include <vulkan/vulkan.h>
#include <vk_mem_alloc.h>
#include <cstddef>

namespace Caver {

struct VulkanDevice;

// Uploads `data` (size bytes) into a new device-local buffer with
// `usage`. The staging buffer is transient; the destination buffer
// is returned (owned by the caller). False on any failure.
bool VulkanUploadBuffer(VulkanDevice* device, const void* data,
                        size_t size, VkBufferUsageFlags usage,
                        VkBuffer* outBuffer, VmaAllocation* outAlloc);

// Uploads RGBA8 pixel data (width x height, tightly packed rows)
// into a new optimally-tiled VkImage + view, in
// SHADER_READ_ONLY_OPTIMAL layout. `format` is the destination
// image format (R8G8B8A8_UNORM for RGBA8 data); `swizzle` maps the
// image channels for luminance/alpha source formats. The image is
// owned by the caller (destroy image + view + allocation together).
// False on any failure.
bool VulkanUploadImage(VulkanDevice* device, const void* rgbaData,
                       int width, int height, VkFormat format,
                       VkComponentMapping swizzle, VkImage* outImage,
                       VmaAllocation* outAlloc, VkImageView* outView);

// Creates a 1x1 image of `format`, cleared to `clearValue`
// (depth+stencil when the format has a depth aspect), in
// SHADER_READ_ONLY_OPTIMAL layout. Used for the dummy shadow depth
// image (clear depth 1.0) until Phase 5 provides the atlas.
bool VulkanCreateClearedImage(VulkanDevice* device, VkFormat format,
                              const VkClearValue& clearValue,
                              VkImage* outImage, VmaAllocation* outAlloc,
                              VkImageView* outView);

// Copies `size` bytes from `data` into an existing device-local
// buffer at `dstOffset`, via a staging buffer + one-shot submit that
// waits for completion. Used for dynamic VBO refreshes outside a
// frame (inside a frame the backend stages through the ring
// instead). False on any failure.
bool VulkanUploadBufferRegion(VulkanDevice* device, VkBuffer dst,
                              VkDeviceSize dstOffset, const void* data,
                              size_t size);

} // namespace Caver

#endif // CAVER_VULKAN

#endif // CAVER_RENDER_VULKANUPLOAD_H
