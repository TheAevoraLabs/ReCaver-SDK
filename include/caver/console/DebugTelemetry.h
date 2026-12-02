// ReCaver Modular F3 Debug Telemetry Registry & Subsystem Providers
// Credit: Quantum Creeper / Aevora Labs

#ifndef CAVER_CONSOLE_DEBUGTELEMETRY_H
#define CAVER_CONSOLE_DEBUGTELEMETRY_H

#if !defined(CAVER_ORIGINAL)

#include "../core/Color.h"
#include "../render/RenderPerformance.h"

#include <deque>
#include <functional>
#include <mutex>
#include <string>
#include <vector>

namespace Caver {

class GameSceneView;

namespace Console {

enum class DebugColumn {
    Left = 0,
    Right = 1
};

enum class DebugDetailLevel {
    Compact = 0,
    Expanded = 1
};

struct DebugEntry {
    std::string label;
    std::string value;
    Color color;

    DebugEntry() {
        color.r = 235;
        color.g = 240;
        color.b = 248;
        color.a = 255;
    }

    DebugEntry(const std::string& l, const std::string& v, const Color& c)
        : label(l), value(v), color(c) {}
};

struct DebugSection {
    std::string id;
    std::string title;
    DebugColumn column;
    DebugDetailLevel minLevel;
    int priority;
    std::vector<DebugEntry> entries;

    DebugSection()
        : column(DebugColumn::Left),
          minLevel(DebugDetailLevel::Compact),
          priority(100) {}

    DebugSection(const std::string& sectionId,
                 const std::string& sectionTitle,
                 DebugColumn col,
                 DebugDetailLevel level,
                 int prio)
        : id(sectionId),
          title(sectionTitle),
          column(col),
          minLevel(level),
          priority(prio) {}
};

struct FrameSample {
    float cpuMs;
    float gpuMs;
};

struct PerfSummary {
    float fps;
    float cpuMs;
    float gpuMs;
    float meanMs;
    float worstMs;
    float missedBudgetPercent;
    bool hasGpu;
};

typedef std::function<void(GameSceneView*, DebugDetailLevel, std::vector<DebugSection>&)>
    DebugProviderFn;

class DebugTelemetry {
public:
    static const size_t kMaxFrameSamples = 120;

    static DebugTelemetry& Get();

    void RegisterProvider(const std::string& id, DebugProviderFn callback);
    void UnregisterProvider(const std::string& id);

    std::vector<DebugSection> CollectSections(GameSceneView* view,
                                              DebugDetailLevel level);

    void PushFrameSample(float cpuMs, float gpuMs = -1.0f);
    void GetFrameSamples(std::vector<FrameSample>& outSamples) const;
    PerfSummary GetPerfSummary() const;

private:
    struct ProviderEntry {
        std::string id;
        DebugProviderFn callback;
    };

    DebugTelemetry();
    DebugTelemetry(const DebugTelemetry&) = delete;
    DebugTelemetry& operator=(const DebugTelemetry&) = delete;

    void EnsureBuiltinProviders();

    mutable std::mutex m_mutex;
    std::vector<ProviderEntry> m_providers;
    std::deque<FrameSample> m_frameSamples;
    RenderPerformanceMonitor m_perfMonitor;
    float m_smoothedFps;
    float m_lastCpuMs;
    float m_lastGpuMs;
    bool m_hasGpuSample;
    bool m_builtinsRegistered;
};

} // namespace Console
} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)

#endif // CAVER_CONSOLE_DEBUGTELEMETRY_H
