// Vulkan ring buffer (CaverVulkan Phase 3). Credit: Quantum Creeper /
// Aevora Labs.
//
// A single 4MB persistently-mapped host-visible buffer (the plan's
// size; GL3's is 2MB — the 4MB choice is deliberate, GUI + immediate
// + staging geometry share one buffer). It is split into one slot per
// frame in flight (kMaxFramesInFlight = 2, so 2MB per slot): the slot
// for the frame being recorded is reset when its fence is waited at
// acquire time, so a slot is never overwritten while its frame is
// still in flight. Allocations are 256-byte aligned (the plan's
// alignment; also the minUniformBufferOffsetAlignment-safe choice for
// any future UBO use of the ring).
#ifndef CAVER_RENDER_VULKANRINGBUFFER_H
#define CAVER_RENDER_VULKANRINGBUFFER_H

#ifdef CAVER_VULKAN

#include "VulkanPlatform.h"
#include <vulkan/vulkan.h>
#include <vk_mem_alloc.h>
#include <cstddef>

namespace Caver {

struct VulkanDevice;

class VulkanRingBuffer {
public:
    // Total size (plan value) and per-frame slot size.
    static const size_t kRingSize = 4 * 1024 * 1024;
    static const int kMaxFramesInFlight = 2;
    static const size_t kSlotSize = kRingSize / kMaxFramesInFlight;
    static const size_t kAlignment = 256;

    VulkanRingBuffer();
    ~VulkanRingBuffer();

    bool Init(VulkanDevice* device);
    void Destroy(VulkanDevice* device);
    bool IsInitialized() const { return m_buffer != VK_NULL_HANDLE; }

    // Resets the slot for `frameIndex` (0..kMaxFramesInFlight-1).
    // Called once per frame, after the frame's fence was waited, so
    // the slot's previous contents are no longer in flight.
    void BeginFrame(int frameIndex);

    // Bump-allocates `size` bytes from the current frame's slot,
    // 256-byte aligned. Returns false (offset untouched) when the
    // slot is full; the caller must drop the draw and log once.
    bool Allocate(size_t size, size_t* outOffset);
#if UINTPTR_MAX == 0xffffffffu
    bool Allocate(size_t size, VkDeviceSize* outOffset) {
        size_t off = 0;
        if (!Allocate(size, &off)) return false;
        *outOffset = static_cast<VkDeviceSize>(off);
        return true;
    }
#endif

    // Copies `size` bytes into the ring at `offset` (from Allocate).
    // The memory is host-coherent, so no flush is needed.
    void Write(size_t offset, const void* data, size_t size);

    VkBuffer Buffer() const { return m_buffer; }
    unsigned char* Mapped() const { return m_mapped; }
    size_t SlotBase(int frameIndex) const {
        return static_cast<size_t>(frameIndex) * kSlotSize;
    }
    size_t CurrentOffset() const { return m_offset; }

private:
    VkBuffer m_buffer;
    VmaAllocation m_allocation;
    unsigned char* m_mapped;
    int m_frameIndex;
    size_t m_offset;
};

} // namespace Caver

#endif // CAVER_VULKAN

#endif // CAVER_RENDER_VULKANRINGBUFFER_H
