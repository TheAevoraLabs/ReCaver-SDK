#pragma once

// Engine-owned touch presentation preference. This affects only the visuals of
// explicitly marked gameplay controls, never control bounds or input.
#if !defined(CAVER_ORIGINAL)
#include "../../core/ResourceFetch.h"
#include <cstdio>
#include <unordered_set>
#if defined(CAVER_WINDOWS)
#include "../../../../windows/compat/Utf8Path.h"
#endif

namespace Caver {
class GUIButton;
namespace TouchControlPresentation {

enum class Mode { Original, Modern };
struct Settings {
    Mode mode = Mode::Original;
    unsigned housing = 80;
    unsigned symbol = 100;
};

inline bool Valid(const Settings& s) {
    return (s.mode == Mode::Original || s.mode == Mode::Modern) &&
           (s.housing == 60 || s.housing == 80 || s.housing == 100) &&
           (s.symbol == 85 || s.symbol == 95 || s.symbol == 100);
}

inline Settings Read(std::FILE* file) {
    Settings result;
    if (!file) return result;
    unsigned version = 0, mode = 0, housing = 0, symbol = 0;
    char extra[2];
    if (std::fscanf(file, "%2u %2u %3u %3u %1s", &version, &mode,
                    &housing, &symbol, extra) == 4 &&
        version == 1 && mode <= 1) {
        const Settings parsed{static_cast<Mode>(mode), housing, symbol};
        if (Valid(parsed)) result = parsed;
    }
    return result;
}

inline bool Write(std::FILE* file, Settings settings) {
    return file && Valid(settings) &&
        std::fprintf(file, "1 %u %u %u\n", static_cast<unsigned>(settings.mode),
                     settings.housing, settings.symbol) > 0;
}

inline std::FILE* OpenPreference(bool write) {
    const auto path = PathForDocumentsDirectory("touch_control_presentation.txt", false);
    if (path.empty()) return nullptr;
#if defined(CAVER_WINDOWS)
    return _wfopen(WinPath::Wide(path.c_str()).c_str(), write ? L"wb" : L"rb");
#else
    return std::fopen(path.c_str(), write ? "wb" : "rb");
#endif
}

inline Settings Load() {
    auto* file = OpenPreference(false);
    const Settings result = Read(file);
    if (file) std::fclose(file);
    return result;
}

// Like the native settings/controller and overlay registries, this extension
// lives on the GUI thread. The profile directory is set before the first HUD
// draw or creation of the modern Controls settings page.
inline Settings& Preference() {
    static Settings settings = Load();
    return settings;
}

inline bool Save(Settings settings) {
    if (!Valid(settings)) return false;
    Preference() = settings;
    auto* file = OpenPreference(true);
    if (!file) return false;
    const bool wrote = Write(file, settings);
    return std::fclose(file) == 0 && wrote;
}

inline unsigned NextHousing(unsigned value) {
    return value == 60 ? 80 : value == 80 ? 100 : 60;
}
inline unsigned NextSymbol(unsigned value) {
    return value == 85 ? 95 : value == 95 ? 100 : 85;
}

inline float HousingOpacity(const Settings& settings, bool pressed) {
    const float opacity = static_cast<float>(settings.housing) / 100.0f +
                          (pressed ? 0.15f : 0.0f);
    return opacity > 1.0f ? 1.0f : opacity;
}
inline float SymbolOpacity(const Settings& settings, bool pressed) {
    return pressed ? 1.0f : static_cast<float>(settings.symbol) / 100.0f;
}

// Button instances only: no owning pointers, no fields in the recovered
// class, no marks inherited by arbitrary mod widgets. Unmark in ~GUIButton,
// including when an overlay is thrown away during a scene/context change.
// Keep the registry alive through late GUI destruction during shutdown.
inline std::unordered_set<const GUIButton*>& MarkedControls() {
    static auto* const controls = new std::unordered_set<const GUIButton*>;
    return *controls;
}
inline void Mark(const GUIButton* button) {
    if (button) MarkedControls().insert(button);
}
inline void Unmark(const GUIButton* button) { MarkedControls().erase(button); }
inline bool Marked(const GUIButton* button) {
    return MarkedControls().find(button) != MarkedControls().end();
}
inline bool ModernFor(const GUIButton* button) {
    return Marked(button) && Preference().mode == Mode::Modern;
}

} // namespace TouchControlPresentation
} // namespace Caver
#endif
