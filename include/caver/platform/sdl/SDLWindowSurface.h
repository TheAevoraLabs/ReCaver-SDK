// SDL3 window, OpenGL context, Vulkan surface, and HiDPI surface wrapper.
// Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_PLATFORM_SDL_SDLWINDOWSURFACE_H
#define CAVER_PLATFORM_SDL_SDLWINDOWSURFACE_H

#if defined(CAVER_DESKTOP) && !defined(CAVER_ORIGINAL) && !defined(__ANDROID__)

#include <cstdint>

struct SDL_Window;
typedef struct SDL_GLContextState* SDL_GLContext;

namespace Caver {
namespace Platform {
namespace SDL {

class WindowSurface {
public:
    WindowSurface();
    ~WindowSurface();

    WindowSurface(const WindowSurface&) = delete;
    WindowSurface& operator=(const WindowSurface&) = delete;

    bool CreateOpenGL(const char* title, int width, int height, uint64_t sdlWindowFlags = 0);
    bool CreateVulkan(const char* title, int width, int height, uint64_t sdlWindowFlags = 0);
    bool Adopt(SDL_Window* window, SDL_GLContext glContext = nullptr, bool ownsHandles = false);
    void Destroy();

    bool IsValid() const { return m_window != nullptr; }
    SDL_Window* Window() const { return m_window; }
    SDL_GLContext GLContext() const { return m_glContext; }

    // Creates a VkSurfaceKHR from an opaque VkInstance and VkSurfaceKHR* output.
    bool CreateVulkanSurface(void* vkInstance,
                             void* outVkSurfaceKHR,
                             const void* allocator = nullptr) const;

    float GetDisplayScale() const;
    void GetLogicalSize(int* width, int* height) const;
    void GetPixelSize(int* width, int* height) const;

    bool SetVSync(int interval);
    void SwapWindow();

    bool IsSystemDarkTheme() const;
    bool SetProgress(int state, float progress);

private:
    SDL_Window* m_window;
    SDL_GLContext m_glContext;
    bool m_ownsHandles;
};

} // namespace SDL
} // namespace Platform
} // namespace Caver

#endif // CAVER_DESKTOP && !CAVER_ORIGINAL && !__ANDROID__

#endif // CAVER_PLATFORM_SDL_SDLWINDOWSURFACE_H
