// Frame-local Vulkan lighting and shadow policy. No device objects here.
#pragma once
#include "../RenderPerformance.h"
#include <array>
#include <cstdint>

namespace Caver {

enum class VulkanShadowTier { Off, Low, Balanced, High };
enum class VulkanOption { Shadows, Lights, Effects, Sky, Glows, Count };
constexpr int kVulkanOptions = static_cast<int>(VulkanOption::Count);

// Zero follows the frame's base quality. Values 1..3 pin a budget.
// Shadow value 4 explicitly disables all enhanced shadow passes.
struct VulkanOverrides {
    int value[kVulkanOptions] = {};
    bool GlowLighting() const { return value[static_cast<int>(VulkanOption::Glows)] == 0; }
    bool Valid() const {
        constexpr int maximum[kVulkanOptions] = {4, 3, 3, 2, 1};
        for (int i = 0; i < kVulkanOptions; ++i)
            if (value[i] < 0 || value[i] > maximum[i]) return false;
        return true;
    }
};

struct VulkanLightingPlan {
    VulkanShadowTier shadows;
    RenderQuality lights;
    RenderQuality effects;
    bool fullSky;

    int LightLimit() const {
        return lights == RenderQuality::High ? 16 : lights == RenderQuality::Balanced ? 8 : 4;
    }
    int LocalLimit() const {
        return shadows == VulkanShadowTier::High ? 2 : shadows == VulkanShadowTier::Balanced ? 1 : 0;
    }
};

inline VulkanLightingPlan ResolveVulkanLighting(RenderQuality base, const VulkanOverrides& settings) {
    const auto tier = [&](int i) {
        return settings.value[i] ? static_cast<RenderQuality>(settings.value[i] - 1) : base;
    };
    return {settings.value[0] == 4 ? VulkanShadowTier::Off :
                static_cast<VulkanShadowTier>(1 + static_cast<int>(tier(0))),
            tier(1), tier(2), settings.value[3] ? settings.value[3] == 2 : base == RenderQuality::High};
}

// A separate, bounded set of unshadowed sources. Neither a collectible
// nor a group of particles may evict an authored lamp or take an atlas tile.
struct VulkanGlow {
    std::uintptr_t owner = 0;
    float position[4] = {}; // world xyz and radius
    float color[4] = {};    // authored RGB and gain
    float score = 0;
};

struct VulkanGlowPool {
    static constexpr int Capacity = 4;
    VulkanGlow live[Capacity] = {};
    VulkanGlow next[Capacity] = {};

    void Offer(VulkanGlow item) {
        if (!item.owner || !(item.color[3] > 0.0f) || !(item.position[3] > 0.0f)) return;
        for (const auto& old : live)
            if (old.owner == item.owner) item.score *= 1.25f;
        // One representative per owner, including multi-emitter wisps.
        for (auto& pick : next) {
            if (pick.owner != item.owner) continue;
            if (item.score <= pick.score) return;
            pick = {};
            break;
        }
        for (auto& pick : next)
            if (item.score > pick.score) std::swap(item, pick);
    }

    void Advance(float dt) {
        const float rise = 1.0f - std::exp(-20.0f * dt);
        const float decay = std::exp(-9.0f * dt);
        for (auto& pick : next) {
            if (!pick.owner) continue;
            float previous = 0;
            for (auto& old : live) {
                if (old.owner != pick.owner) continue;
                previous = old.color[3];
                old = {};
                break;
            }
            pick.color[3] = previous + rise * (pick.color[3] - previous);
        }
        for (auto old : live) {
            old.color[3] *= decay;
            if (old.color[3] < 0.005f) continue;
            for (auto& pick : next) {
                if (pick.owner) continue;
                pick = old;
                break;
            }
        }
        for (int i = 0; i < Capacity; ++i) {
            live[i] = next[i];
            next[i] = {};
        }
    }
};

struct VulkanLightSelection {
    int glowCount = 0;
    float glowPosition[4][4] = {}; // eye xyz and radius
    float glowColor[4][4] = {};    // normalized linear RGB and gain
    int slots[16] = {};
    bool attached[16] = {};
    bool sideView = false;
};

struct VulkanLight {
    float position[4]; // eye xyz, radius
    float color[4];    // tint and independent intensity
    int slot;
    float score;
    bool attached;
};

// Keep authored brightness separate from hue. Convert once per selected
// lamp so all receiving pixels and contact shadows use identical chroma.
inline void VulkanLinearLamp(const float* rgba, float* result) {
    const float peak = std::max({0.0f, rgba[0], rgba[1], rgba[2]});
    for (int i = 0; i < 3; ++i) {
        const float c = peak > 0.0f ? std::max(rgba[i], 0.0f) / peak : 0.0f;
        result[i] = c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f);
    }
    result[3] = peak * std::max(rgba[3], 0.0f);
}

// Rank the already faded scene lights. Keep a small hysteresis band for
// existing tiles so two similarly bright flickering torches do not alternate.
inline float VulkanLightScore(const float* p, const float* c, bool retained, bool attached = false) {
    const float r = std::max(1.0f, p[3]);
    const float brightness = 0.26f*c[0] + 0.56f*c[1] + 0.18f*c[2];
    const float distance = (p[0]*p[0] + p[1]*p[1]) / (r*r);
    // A small moving light should survive the four-light cut alongside
    // larger static sources. Its contribution still fades with the emitter.
    const float importance = attached ? 4.0f : 1.0f;
    return importance * brightness * c[3] * (retained ? 1.25f : 1.0f) / (1.0f + 0.35f*distance);
}

struct VulkanShadowTile {
    int x = 0, y = 0, size = 0;
    int light = -1;
    float matrix[16] = {};
};

struct VulkanShadowLayout {
    VulkanShadowTile tiles[3];
    int count = 0;
    int current = 0;
    int width = 0, height = 0;

    void Begin(int edge, VulkanShadowTier tier) {
        *this = VulkanShadowLayout{};
        if (tier == VulkanShadowTier::Off) return;
        count = 1;
        width = height = tiles[0].size = edge * static_cast<int>(tier) / 4;
    }

    // A small perspective frustum facing into the gameplay plane. Offset
    // the virtual source in depth to bound the projection near the emitter.
    void AddLocal(int edge, int light, const float* world, float radius) {
        if (!count || count >= 3) return;
        auto& tile = tiles[count];
        tile.light = light;
        tile.size = edge / 4;
        tile.x = tiles[0].size;
        tile.y = (count - 1) * tile.size;
        width = tile.x + tile.size;
        height = std::max(height, tile.y + tile.size);
        const float r = std::max(radius, 16.0f);
        const float depth = 2.4f * r;
        float* m = tile.matrix;
        m[0] = m[5] = 1.0f / r;
        m[12] = -world[0] / r;
        m[13] = -world[1] / r;
        m[10] = -1.0f / r;
        m[14] = world[2] / r;
        m[11] = -1.0f / depth;
        m[15] = 1.0f + world[2] / depth;
        ++count;
    }
};

// Bias the key toward the viewer. Even a horizontal light can only move
// its silhouette 0.38 world units per unit of caster/receiver separation.
inline std::array<float, 2> VulkanSunShear(float dx, float dy, float dz) {
    const float len = std::sqrt(dx*dx + dy*dy + dz*dz);
    if (!(len > 0.0001f)) return {{0.0f, -0.2f}};
    const float scale = 0.38f / (len + 0.35f * std::fabs(dz));
    return {{dx * scale, dy * scale}};
}

} // namespace Caver
