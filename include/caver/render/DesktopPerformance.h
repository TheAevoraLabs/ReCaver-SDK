#pragma once
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

namespace Caver {
namespace DesktopPerf {
using Clock = std::chrono::steady_clock;
inline float Since(Clock::time_point start) {
    return std::chrono::duration<float, std::milli>(Clock::now() - start).count();
}

struct Settings {
    // 0 native, 1 Full HD short edge, 50..95 percent, 2 bounding box.
    int mode = 0, width = 0, height = 0;
    bool automatic = true;

    float Ceiling(unsigned w, unsigned h) const {
        if (!w || !h)
            return 1;
        if (mode == 1)
            return std::min(1.f, 1080.f / std::min(w, h));
        if (mode == 2)
            return std::min(1.f, std::min(float(width) / w, float(height) / h));
        return mode ? mode / 100.f : 1.f;
    }
    void Cycle() {
        if (!mode)
            mode = 1;
        else if (mode == 1)
            mode = 95;
        else if (mode > 50)
            mode -= 5;
        else
            mode = mode == 50 && width && height ? 2 : 0;
    }
    std::string Label() const {
        if (!mode)
            return "Native / Max";
        if (mode == 1)
            return "Full HD equivalent";
        char text[48];
        if (mode == 2)
            std::snprintf(text, sizeof(text), "%d x %d cap", width, height);
        else
            std::snprintf(text, sizeof(text), "Custom %d%%", mode);
        return text;
    }
    static Settings Load(const std::string& path) {
        Settings s;
        FILE* f = std::fopen(path.c_str(), "r");
        if (!f)
            return s;
        int enabled = 1;
        const int n = std::fscanf(f, "v1 %d %d %d %d", &s.mode, &s.width, &s.height, &enabled);
        std::fclose(f);
        const bool box = s.width >= 320 && s.height >= 180 && s.width <= 32768 && s.height <= 32768;
        if (n != 4 || (enabled != 0 && enabled != 1) || (!box && (s.width || s.height || s.mode == 2)) ||
            !(s.mode == 0 || s.mode == 1 || s.mode == 2 || (s.mode >= 50 && s.mode <= 95 && s.mode % 5 == 0)))
            return {};
        s.automatic = enabled != 0;
        return s;
    }
    bool Save(const std::string& path) const {
        FILE* f = std::fopen(path.c_str(), "w");
        if (!f)
            return false;
        bool ok = std::fprintf(f, "v1 %d %d %d %d\n", mode, width, height, int(automatic)) > 0;
        return std::fclose(f) == 0 && ok;
    }
};

inline Settings& Preferences() {
    static Settings settings;
    return settings;
}

enum Metric {
    Frame,
    Update,
    Render,
    Submit,
    Fence,
    Acquire,
    Present,
    GPU,
    Atlas,
    Contacts,
    Post,
    World,
    Count
};
struct Timings {
    float ms[Count];
    Timings() { std::fill(ms, ms + Count, -1.f); }
};

// Only the existing monitor's completed windows drive this policy.
struct Budget {
    int reduction = 0, slow = 0, fast = 0, recovery = 5;
    bool trimAtlas = false, trimContacts = false, trimPost = false;
    float Scale(float cap, unsigned edge) const {
        return std::min(cap, std::max(720.f / std::max(1u, edge), cap * (1.f - reduction / 100.f)));
    }
    const char* Evaluate(float budget, float gpu, float atlas, float contacts, float post, bool local,
                         bool fullPost, float cap, unsigned edge, float busyFraction = 0) {
        slow = gpu > 0 && (gpu > budget * .94f || busyFraction >= .10f) ? slow + 1 : 0;
        fast = gpu > 0 && gpu < budget * .67f && busyFraction < .02f ? fast + 1 : 0;
        if (slow >= 2) {
            slow = 0;
            if (!trimAtlas && local && atlas > budget * .21f && atlas >= contacts && atlas >= post) {
                trimAtlas = true;
                return "atlas costly: reduce one shadow tier";
            }
            if (!trimContacts && contacts > budget * .15f) {
                trimContacts = true;
                return "depth contacts costly: retain terrain contacts only";
            }
            if (!trimPost && fullPost && post > budget * .22f) {
                trimPost = true;
                return "post costly: use short bloom and finish";
            }
            if (reduction < 40 && Scale(cap, edge) * edge > 720.5f) {
                reduction += 10;
                return "sustained GPU load: lower world scale";
            }
        } else if (fast >= recovery && (reduction || trimAtlas || trimContacts || trimPost)) {
            fast = 0;
            recovery = std::min(24, recovery * 2);
            if (reduction) {
                reduction -= 10;
                return "GPU headroom: raise world scale";
            }
            if (trimPost) {
                trimPost = false;
                return "GPU headroom: restore full post";
            }
            if (trimContacts) {
                trimContacts = false;
                return "GPU headroom: restore depth contacts";
            }
            trimAtlas = false;
            return "GPU headroom: restore shadow tier";
        }
        return nullptr;
    }
};

struct Report {
    Timings current, history[600];
    unsigned frames = 0;
    Clock::time_point previous{}, saved{};
    std::string path, hardware, settings, renderer;
    std::vector<std::string> events;
    void Event(const char* reason) {
        if (events.size() == 16)
            events.erase(events.begin());
        events.push_back(std::to_string(frames) + " " + reason);
    }
    void Write() {
        if (path.empty() || !frames)
            return;
        FILE* f = std::fopen(path.c_str(), "w");
        if (!f)
            return;
        const unsigned n = std::min(frames, 600u);
        std::fprintf(f,
                     "ReCaver Performance & Diagnostics\n%s\n%s\nframes=%u rolling=%u ms (CPU render "
                     "excludes waits and submit)\n",
                     hardware.c_str(), settings.c_str(), frames, n);
        const char* names[Count] = {"frame",   "update", "render", "submit",         "fence", "acquire",
                                    "present", "gpu",    "atlas",  "depth_contacts", "post",  "world"};
        for (int m = 0; m < Count; ++m) {
            float samples[600], sum = 0;
            int count = 0;
            for (unsigned i = 0; i < n; ++i) {
                const float v = history[i].ms[m];
                if (v >= 0 && std::isfinite(v)) {
                    samples[count++] = v;
                    sum += v;
                }
            }
            if (!count) {
                std::fprintf(f, "%s unavailable\n", names[m]);
                continue;
            }
            std::sort(samples, samples + count);
            std::fprintf(f, "%s n=%d mean=%.3f p95=%.3f p99=%.3f max=%.3f\n", names[m], count, sum / count,
                         samples[(95 * count - 1) / 100], samples[(99 * count - 1) / 100],
                         samples[count - 1]);
        }
        for (const auto& event : events)
            std::fprintf(f, "frame %s\n", event.c_str());
        std::fclose(f);
    }
    void Finish(float update, float render, int w, int h, int dw, int dh, bool fullscreen,
                const std::string& details) {
        auto now = Clock::now();
        if (frames)
            current.ms[Frame] = std::chrono::duration<float, std::milli>(now - previous).count();
        previous = now;
        current.ms[Update] = update;
        current.ms[Render] = render;
        history[frames++ % 600] = current;
        current = {};
        char sizes[128];
        std::snprintf(sizes, sizeof(sizes), "window=%dx%d drawable=%dx%d fullscreen=%d ", w, h, dw, dh,
                      int(fullscreen));
        settings = sizes + details;
        if (frames == 1)
            saved = now;
        if (now - saved >= std::chrono::seconds(5)) {
            Write();
            saved = now;
        }
    }
};
inline Report& Diagnostics() {
    static Report report;
    return report;
}
} // namespace DesktopPerf
} // namespace Caver
