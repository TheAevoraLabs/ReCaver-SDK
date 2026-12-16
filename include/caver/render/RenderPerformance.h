#ifndef CAVER_RENDER_RENDERPERFORMANCE_H
#define CAVER_RENDER_RENDERPERFORMANCE_H

#if defined(CAVER_DESKTOP) && defined(CAVER_VULKAN)
#include "DesktopPerformance.h"
#endif
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>

namespace Caver {

enum class RenderQuality { Performance, Balanced, High };

inline const char* RenderQualityName(RenderQuality quality) {
    switch (quality) {
    case RenderQuality::Performance: return "performance";
    case RenderQuality::Balanced: return "balanced";
    case RenderQuality::High: return "high";
    }
    return "balanced";
}

struct VulkanQualityConfiguration {
    RenderQuality initial;
    bool automatic;
    bool logEveryWindow;
    bool forced;
    bool proVanilla;
    float targetFps;
};

inline const VulkanQualityConfiguration& VulkanQualityConfig() {
    static const auto config = [] {
        VulkanQualityConfiguration result{RenderQuality::Balanced, true, false, false, false, 60.0f};
        const char* quality = std::getenv("CAVER_VULKAN_QUALITY");
        result.proVanilla = quality && std::strcmp(quality, "pro_vanilla") == 0;
        result.forced = result.proVanilla || (quality && std::strcmp(quality, "auto") == 0);
        if (quality && !result.forced) {
            for (auto tier : {RenderQuality::Performance, RenderQuality::Balanced, RenderQuality::High}) {
                if (std::strcmp(quality, RenderQualityName(tier)) == 0) {
                    result.initial = tier;
                    result.automatic = false;
                    result.forced = true;
                    break;
                }
            }
        }
        if (const char* target = std::getenv("CAVER_VULKAN_TARGET_FPS")) {
            char* end = nullptr;
            const float fps = std::strtof(target, &end);
            if (end != target && *end == '\0' && fps >= 24.0f && fps <= 240.0f)
                result.targetFps = fps;
        }
        result.logEveryWindow = std::getenv("CAVER_VULKAN_PERF_LOG") != nullptr;
        return result;
    }();
    return config;
}

class RenderPerformanceMonitor {
public:
#if defined(CAVER_DESKTOP) && defined(CAVER_VULKAN)
    DesktopPerf::Budget desktop;
    unsigned busy = 0;
    float busyFraction = 0;
    float passTotal[3]{};
    float passMean[3]{};
#endif
    using Clock = std::chrono::steady_clock;
    struct Sample {
        float meanMs = 0.0f;
        float worstMs = 0.0f;
        float fps = 0.0f;
        float missedBudgetPercent = 0.0f;
        float meanGpuMs = 0.0f;
        unsigned int gpuSamples = 0;
    };

    explicit RenderPerformanceMonitor(RenderQuality quality = RenderQuality::Balanced)
        : m_quality(quality) {}

    RenderQuality Quality() const { return m_quality; }
    const Sample& Latest() const { return m_latest; }

    // Call after each successful frame. Long gaps such as app suspension
    // restart the window. Cadence includes presentation and CPU waits.
    bool RecordFrame(Clock::time_point now, float targetFps, bool automatic, float gpuMs = -1.0f) {
        const float ms = std::chrono::duration<float, std::milli>(now - m_previous).count();
        const bool first = !m_havePrevious;
        m_havePrevious = true;
        m_previous = now;
        if (first || ms <= 0.0f || ms > 500.0f) {
            ClearWindow();
#if defined(CAVER_DESKTOP) && defined(CAVER_VULKAN)
            desktop.slow = desktop.fast = 0;
#endif
            m_slowWindows = m_fastWindows = 0;
            return false;
        }

        const float budget = 1000.0f / targetFps;
        m_totalMs += ms;
        m_worstMs = std::max(m_worstMs, ms);
        ++m_frames;
        if (gpuMs >= 0.0f && std::isfinite(gpuMs)) {
            m_gpuTotalMs += gpuMs;
            ++m_gpuSamples;
#if defined(CAVER_DESKTOP) && defined(CAVER_VULKAN)
            if (gpuMs > budget) ++busy;
            for (int i=0;i<3;++i)
                passTotal[i] += std::max(0.f, DesktopPerf::Diagnostics().current.ms[DesktopPerf::Atlas+i]);
#endif
        }
        if (ms > budget * 1.25f)
            ++m_missed;
        if (m_totalMs < 1500.0f)
            return false;

        m_latest = {m_totalMs / m_frames, m_worstMs, m_frames * 1000.0f / m_totalMs,
                    m_missed * 100.0f / m_frames,
                    m_gpuSamples ? m_gpuTotalMs / m_gpuSamples : 0.0f, m_gpuSamples};
        ClearWindow();
        if (!automatic)
            return true;

        const bool slow = m_latest.meanMs > budget * 1.15f || m_latest.missedBudgetPercent > 20.0f;
        const bool fast = m_latest.meanMs < budget * 1.035f && m_latest.missedBudgetPercent < 4.0f;
        m_slowWindows = slow ? m_slowWindows + 1 : 0;
        m_fastWindows = fast ? m_fastWindows + 1 : 0;
        if (m_slowWindows >= 2 && m_quality != RenderQuality::Performance) {
            m_quality = static_cast<RenderQuality>(static_cast<int>(m_quality) - 1);
            m_slowWindows = m_fastWindows = 0;
            // Avoid repeatedly retrying a tier the device could not sustain.
            m_upgradeWindows = std::min(40, m_upgradeWindows * 2);
        } else if (m_fastWindows >= m_upgradeWindows && m_quality != RenderQuality::High) {
            m_quality = static_cast<RenderQuality>(static_cast<int>(m_quality) + 1);
            m_slowWindows = m_fastWindows = 0;
        }
        return true;
    }

private:
    void ClearWindow() {
#if defined(CAVER_DESKTOP) && defined(CAVER_VULKAN)
        for (int i=0;i<3;++i) {
            passMean[i] = m_gpuSamples ? passTotal[i]/m_gpuSamples : 0.f;
            passTotal[i] = 0;
        }
        busyFraction = m_gpuSamples ? float(busy)/m_gpuSamples : 0;
        busy = 0;
#endif
        m_totalMs = m_worstMs = 0.0f;
        m_frames = m_missed = 0;
        m_gpuTotalMs = 0.0f;
        m_gpuSamples = 0;
    }

    RenderQuality m_quality;
    Sample m_latest;
    Clock::time_point m_previous{};
    bool m_havePrevious = false;
    float m_totalMs = 0.0f;
    float m_worstMs = 0.0f;
    float m_gpuTotalMs = 0.0f;
    unsigned int m_gpuSamples = 0;
    int m_frames = 0;
    int m_missed = 0;
    int m_slowWindows = 0;
    int m_fastWindows = 0;
    int m_upgradeWindows = 8;
};

} // namespace Caver

#endif
