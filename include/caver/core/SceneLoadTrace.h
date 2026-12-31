// Android development diagnostic; no engine object or public SDK layout changes.
// All phase times are inclusive CPU wall times, not GPU timestamps.
#pragma once
#if (defined(__ANDROID__) || defined(CAVER_SCENE_TRACE_TEST)) && !defined(CAVER_ORIGINAL)
#include <chrono>
#include <cstddef>
#include <cstdio>
#include <cstdint>
#if defined(__ANDROID__)
#include <android/log.h>
#endif

namespace Caver { namespace SceneLoadTrace {

enum PhaseId {
    StateCopy, BackgroundLoad, SceneConstruct, SceneRead, ProtoParse,
    SceneObjects, LibraryImport, WorldTemplates, WorldHook, ObjectBuild,
    GroupBuild, Stencil, ControllerInit, FinishLoad, ProgramLoad, Process,
    OnLoadScript, ObjectFinish, GroupFinish, HeroSpawn, ViewInit,
    ModActivation, SkyPrepare, CacheCleanup, TransitionUI, MusicRequest,
    ProfileSerialize, ProfileIO, ProfileNotify, AudioUpdate, TexturePump, MediaUpdate,
    WindowUpdate, Events, SceneDraw, WindowDraw, TextureLoad, TextureDecode,
    TextureUpload, ModelLoad, GroundBuild, FontLoad, SceneRetire, WavColdLoad, WavUpload, VulkanUploadFence, VulkanRetirementIdle, VulkanFrameFence, VulkanAcquire, Count
};
inline const char* Name(PhaseId id) {
    static const char* names[] = {
        "state-copy", "background-load", "scene-construct", "scene-read", "proto-parse",
        "scene-objects", "library-import", "world-template-scan", "world-hook", "object-build",
        "group-build", "stencil", "controller-init", "finish-load", "program-load", "process",
        "on-load-script", "object-finish", "group-finish", "hero-spawn", "view-init",
        "mod-activation", "sky-prepare", "cache-cleanup", "transition-ui", "music-request",
        "profile-serialize", "profile-io", "profile-notify", "audio-update", "texture-pump", "media-update",
        "window-update", "events", "scene-draw", "window-draw", "texture-load",
        "texture-decode", "texture-upload", "model-load", "ground-build", "font-load", "scene-retire", "wav-cold-load", "wav-upload", "vk-upload-fence", "vk-retirement-idle", "vk-frame-fence", "vk-acquire"
    };
    static_assert(sizeof(names)/sizeof(names[0]) == Count, "trace phase mapping");
    return names[id];
}
using Clock = std::chrono::steady_clock;
inline uint64_t Micros(Clock::time_point start) {
    return static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(
        Clock::now() - start).count());
}
struct Sample {
    uint64_t total = 0, peak = 0, count = 0;
    void Add(uint64_t us) {
        total += us;
        if (us > peak) peak = us;
        ++count;
    }
};
struct Record {
    Sample phases[Count];
};
inline Record*& Current() {
    static thread_local Record* record = nullptr;
    return record;
}
inline void Log(const char* line) {
#if defined(__ANDROID__)
    __android_log_print(ANDROID_LOG_INFO, "CaverSceneTrace", "%s", line);
#else
    std::fprintf(stderr, "CaverSceneTrace %s\n", line);
#endif
}
inline void CopyLabel(char (&out)[128], const char* source) {
    std::snprintf(out, sizeof(out), "%s", source ? source : "");
}
class Trace {
public:
    Trace(const char* kind, const char* label, bool enabled = true) :
        enabled_(enabled), kind_(kind) {
        if (!enabled_) return;
        CopyLabel(label_, label);
        previous_ = Current();
        Current() = &record_;
        start_ = Clock::now();
    }
    ~Trace() {
        if (!enabled_) return;
        const auto elapsed = Micros(start_);
        Current() = previous_;
        // One logcat record per stage (not one per object or phase).
        char line[3072];
        int n = std::snprintf(line, sizeof(line), "stage=%s scene=%s total_us=%llu (phase=total/max/count)",
            kind_, label_, static_cast<unsigned long long>(elapsed));
        size_t used = n > 0 ? static_cast<size_t>(n) : 0;
        for (int i = 0; i < Count && used < sizeof(line)-1; ++i) {
            const Sample& s = record_.phases[i];
            if (!s.count) continue;
            n = std::snprintf(line+used, sizeof(line)-used,
                " %s=%llu/%llu/%llu", Name(static_cast<PhaseId>(i)),
                static_cast<unsigned long long>(s.total),
                static_cast<unsigned long long>(s.peak),
                static_cast<unsigned long long>(s.count));
            if (n <= 0) break;
            used += static_cast<size_t>(n);
        }
        Log(line);
    }
    Trace(const Trace&) = delete;
    Trace& operator=(const Trace&) = delete;
private:
    bool enabled_;
    const char* kind_;
    char label_[128]{};
    Record* previous_ = nullptr;
    Record record_;
    Clock::time_point start_{};
};
class Phase {
public:
    explicit Phase(PhaseId id) : record_(Current()), id_(id) {
        if (record_) start_ = Clock::now();
    }
    ~Phase() {
        if (record_) record_->phases[id_].Add(Micros(start_));
    }
    Phase(const Phase&) = delete;
    Phase& operator=(const Phase&) = delete;
private:
    Record* record_;
    PhaseId id_;
    Clock::time_point start_{};
};
template<class Fn>
auto Measure(PhaseId phase, Fn fn) -> decltype(fn()) {
    Phase sample(phase);
    return fn();
}
// The first update/draw samples after a successful activation run on the
// Android engine/render thread. Never retain a Scene*, GUI or profile pointer.
struct FrameWindow {
    char label[128]{};
    unsigned updates = 0, renders = 0;
};
inline FrameWindow& Frames() {
    static thread_local FrameWindow frames;
    return frames;
}
inline void ArmFirstFrames(const char* level) {
    auto& frames = Frames();
    CopyLabel(frames.label, level);
    frames.updates = frames.renders = 3;
}
inline void ClearFirstFrames() { Frames() = FrameWindow{}; }
inline bool ConsumeFrame(bool render) {
    auto& frames = Frames();
    unsigned& remaining = render ? frames.renders : frames.updates;
    if (!remaining) return false;
    --remaining;
    return true;
}
}} // namespace Caver::SceneLoadTrace
#define CAVER_SCENE_TRACE(kind, label) ::Caver::SceneLoadTrace::Trace caverSceneTraceScope(kind, label)
#define CAVER_SCENE_PHASE(phase) ::Caver::SceneLoadTrace::Phase caverSceneTracePhase(::Caver::SceneLoadTrace::phase)
#define CAVER_SCENE_MEASURE(phase, ...) ::Caver::SceneLoadTrace::Measure(::Caver::SceneLoadTrace::phase, [&]() { return (__VA_ARGS__); })
#define CAVER_SCENE_ARM(label) ::Caver::SceneLoadTrace::ArmFirstFrames(label)
#define CAVER_SCENE_CLEAR() ::Caver::SceneLoadTrace::ClearFirstFrames()
#define CAVER_SCENE_FRAME_TRACE(render) ::Caver::SceneLoadTrace::Trace caverSceneTraceScope((render) ? "first-render" : "first-update", ::Caver::SceneLoadTrace::Frames().label, ::Caver::SceneLoadTrace::ConsumeFrame(render))
#define CAVER_SCENE_VK_TRACE() ::Caver::SceneLoadTrace::Trace caverSceneTraceScope("vk-begin", ::Caver::SceneLoadTrace::Frames().label, ::Caver::SceneLoadTrace::Frames().renders != 0)
#else
#define CAVER_SCENE_TRACE(kind, label) ((void)0)
#define CAVER_SCENE_PHASE(phase) ((void)0)
#define CAVER_SCENE_MEASURE(phase, ...) (__VA_ARGS__)
#define CAVER_SCENE_ARM(label) ((void)0)
#define CAVER_SCENE_CLEAR() ((void)0)
#define CAVER_SCENE_FRAME_TRACE(render) ((void)0)
#define CAVER_SCENE_VK_TRACE() ((void)0)
#endif
