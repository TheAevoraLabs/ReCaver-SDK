#pragma once
#if defined(CAVER_DESKTOP) && !defined(CAVER_ORIGINAL)
#include <boost/shared_ptr.hpp>
#include <functional>
#include <string>
namespace Caver {
class GUIView;
class GUIAlertView;
class CompatibilityWarningView {
public:
    enum class Severity { Information, Warning, Error };
    enum class Decision { Cancel, Continue, ContinueAndRemember };
    struct Options {
        Severity severity = Severity::Warning;
        std::string title, message, currentVersion, expectedVersion;
        std::string platform, architecture, capabilities, diagnostics;
        bool allowRemember = false;
    };
    using Callback = std::function<void(Decision)>;
    // GUI thread only, after the game's window and fonts exist.
    // Remembering is optional and any persistence is owned by the caller.
    // Before native module unload, dismiss any outstanding alert and release
    // the returned handle so no callback retains module-owned code.
#if defined(_WIN32)
    __declspec(dllexport)
#endif
    static boost::shared_ptr<GUIAlertView> Present(GUIView* parent, const Options&, Callback);
    // Main thread, before Caver GUI initialization. No consent on UI failure.
#if defined(_WIN32)
    __declspec(dllexport)
#endif
    static bool ShowStartup(const Options&);
};
}
#if defined(_WIN32)
extern "C" __declspec(dllexport) int recaver_confirm_native_compatibility_v1(
    const char* title, const char* message, const char* diagnostics);
#endif
#endif
