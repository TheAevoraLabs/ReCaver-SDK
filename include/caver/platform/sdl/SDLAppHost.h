// SDL3 application lifecycle host wrapping CaverShell without coupling to
// SDL_MAIN_USE_CALLBACKS. Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_PLATFORM_SDL_SDLAPPHOST_H
#define CAVER_PLATFORM_SDL_SDLAPPHOST_H

#if defined(CAVER_DESKTOP) && !defined(CAVER_ORIGINAL) && !defined(__ANDROID__)

#include <cstdint>

union SDL_Event;

namespace Caver {

class CaverShell;

namespace Platform {
namespace SDL {

class AppHost {
public:
    enum class StepResult {
        Continue = 0,
        Success = 1,
        Failure = 2
    };

    AppHost();
    ~AppHost();

    AppHost(const AppHost&) = delete;
    AppHost& operator=(const AppHost&) = delete;

    StepResult Init(int argc, char** argv, CaverShell* existingShell = nullptr, bool takeShellOwnership = false);
    StepResult OnEvent(const SDL_Event& event);
    StepResult Iterate();
    void Quit(StepResult result = StepResult::Success);

    CaverShell* Shell() const { return m_shell; }
    bool IsInitialized() const { return m_initialized; }

    void SetShouldQuit(bool quit) { m_shouldQuit = quit; }
    bool ShouldQuit() const { return m_shouldQuit; }

    static AppHost* Active();

private:
    CaverShell* m_shell;
    bool m_ownsShell;
    bool m_initialized;
    bool m_shouldQuit;
    uint64_t m_lastTickNs;
};

} // namespace SDL
} // namespace Platform
} // namespace Caver

#endif // CAVER_DESKTOP && !CAVER_ORIGINAL && !__ANDROID__

#endif // CAVER_PLATFORM_SDL_SDLAPPHOST_H
