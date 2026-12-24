// Managed ReCaver native plugin: optional native Ctrl+F8 toggle.
#include <caver/input/ModInputActions.h>
#include <cstdio>
#ifdef _WIN32
# include <windows.h>
# define MOD_EXPORT extern "C" __declspec(dllexport)
#else
# include <dlfcn.h>
# define MOD_EXPORT extern "C" __attribute__((visibility("default")))
#endif

static uint64_t token = 0;
static bool overlayEnabled = false;
using RegisterFn = decltype(&recaver_input_register_v1);
using UnregisterFn = decltype(&recaver_input_unregister_v1);
static UnregisterFn unregisterAction = nullptr;

template<class Fn>
static Fn FindEngine(const char* name) {
#ifdef _WIN32
    return reinterpret_cast<Fn>(GetProcAddress(GetModuleHandleW(nullptr), name));
#else
    auto fn = reinterpret_cast<Fn>(dlsym(RTLD_DEFAULT, name));
# if defined(__ANDROID__) && defined(RTLD_NOLOAD)
    if (!fn) {
        // The engine already exists. Never load another game/runtime image.
        void* loaded = dlopen("libswordigo.so", RTLD_NOW | RTLD_NOLOAD);
        if (loaded) {
            fn = reinterpret_cast<Fn>(dlsym(loaded, name));
            dlclose(loaded);
        }
    }
# endif
    return fn;
#endif
}

static void OnAction(void*, CaverInputActionPhaseV1 phase) {
    // The no-repeat toggle reacts only to Pressed, never to cancellation.
    if (phase == CAVER_INPUT_PRESSED) {
        overlayEnabled = !overlayEnabled;
        std::fprintf(stderr, "[Example] custom overlay %s\n", overlayEnabled ? "on" : "off");
        // Set your native view's visibility here, using the mod GUI API.
    }
}

MOD_EXPORT void recaver_mod_init() {
    auto registerAction = FindEngine<RegisterFn>("recaver_input_register_v1");
    unregisterAction = FindEngine<UnregisterFn>("recaver_input_unregister_v1");
    if (!registerAction || !unregisterAction) return; // optional capability
    const CaverInputActionV1 shortcut = {
        sizeof(CaverInputActionV1), "example.toggle_overlay", "Toggle overlay",
        "KeyF8", nullptr, CAVER_INPUT_CTRL, CAVER_INPUT_DEVELOPER,
        CAVER_INPUT_CONSUME, OnAction, nullptr
    };
    token = registerAction(&shortcut);
}

MOD_EXPORT void recaver_mod_shutdown() {
    if (token && unregisterAction) unregisterAction(token);
    token = 0;
    overlayEnabled = false;
    unregisterAction = nullptr;
}
