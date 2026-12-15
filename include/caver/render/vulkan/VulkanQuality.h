// Vulkan frame policy shared by Android and desktop.
#pragma once

#ifdef CAVER_VULKAN
#include "../RenderPerformance.h"
#include "VulkanPipelines.h"

namespace Caver {

// Direct reconstructs the world in the display pass. Short and Full can
// consume depth when the independent shadow budget requests contacts.
enum class VulkanPostPath { Direct, Short, Full };

struct VulkanQualityPlan {
    VulkanWorldProfile world;
    VulkanPostPath post;

    float WorldScale(unsigned int width, unsigned int height) const {
        if (post != VulkanPostPath::Direct)
            return 1.0f;
        // Never shrink a 720p scene. Bound the reduction on larger displays
        // so one-pixel outlines remain readable during motion.
        const unsigned int shortEdge = std::max(1u, std::min(width, height));
        return std::max(0.75f, std::min(1.0f, 720.0f / shortEdge));
    }
};

constexpr VulkanQualityPlan VulkanPlan(RenderQuality quality) {
    switch (quality) {
    case RenderQuality::Performance:
        return {VulkanWorldProfilePerformance, VulkanPostPath::Direct};
    case RenderQuality::High:
        return {VulkanWorldProfileHigh, VulkanPostPath::Full};
    default:
        return {VulkanWorldProfileBalanced, VulkanPostPath::Short};
    }
}

} // namespace Caver
#endif
