// ReCaver BUG-006: retire resources only when every frame slot that could
// reference them is completed. Recording frames count as live, even before
// submit; completion is reported only after the slot fence has signalled or an
// explicit lifecycle idle/discard boundary. No time-based delay or new waits.
#pragma once
#include <cstdint>
#include <cstddef>
#include <vector>
#include <utility>

namespace Caver {
template<class Resource> class VulkanFrameRetirement {
    struct Retired { Resource resource; uint32_t slots; };
    uint32_t live_ = 0;
    std::vector<Retired> pending_;
public:
    static uint32_t SlotBit(unsigned slot) { return uint32_t(1) << slot; }
    void BeginRecording(unsigned slot) { live_ |= SlotBit(slot); }

    // Call after a successful real slot fence wait (or explicit device-idle
    // boundary that also abandons any recorded commands).
    template<class Destroy> void Complete(uint32_t slots, Destroy destroy) {
        live_ &= ~slots;
        size_t write = 0;
        for(size_t read=0; read<pending_.size(); ++read) {
            auto& retired=pending_[read];
            retired.slots &= ~slots;
            if(!retired.slots) destroy(retired.resource);
            else {
                if(write!=read)pending_[write]=std::move(retired);
                ++write;
            }
        }
        pending_.resize(write);
    }
    template<class Destroy> void Retire(Resource resource, Destroy destroy) {
        if(live_)pending_.push_back({std::move(resource),live_});
        else destroy(resource);
    }
    size_t PendingCount() const { return pending_.size(); }
    uint32_t LiveSlots() const { return live_; }
};
}
