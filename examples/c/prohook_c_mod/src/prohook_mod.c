// ProHook C11 example for ReCaver.
// Credit: Quantum Creeper / Aevora Labs
#include <caver/mod/ProHook.h>

#include <stdint.h>
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#define MOD_EXPORT __declspec(dllexport)
#else
#include <dlfcn.h>
#define MOD_EXPORT __attribute__((visibility("default")))
#endif

// ModLoader::Tick(float, GameViewController*) is a nonstatic member.
// Its native entry has THREE parameters, including the implicit this.
typedef void (*TickFn)(void* self, float dt, void* view_controller);
typedef PHHook (*InstallFn)(void* target, void* detour, void** original);
typedef void (*DeleteFn)(PHHook);

static PHHook g_tickHook = NULL;
static TickFn g_origTick = NULL;
static DeleteFn g_deleteHook = NULL;
static uint64_t g_frameCounter = 0;

static void* FindEngine(const char* name) {
#ifdef _WIN32
    return (void*)GetProcAddress(GetModuleHandleW(NULL), name);
#else
    void* fn = dlsym(RTLD_DEFAULT, name);
#if defined(__ANDROID__) && defined(RTLD_NOLOAD)
    if (!fn) {
        // Only a reference to the already-loaded engine, never a new image.
        void* engine = dlopen("libswordigo.so", RTLD_NOW | RTLD_NOLOAD);
        if (engine) {
            fn = dlsym(engine, name);
            dlclose(engine);
        }
    }
#endif
    return fn;
#endif
}

static void* FindExactTick(void) {
#ifdef _WIN32
    typedef void* (*ResolveExactFn)(const char*, uint32_t);
    ResolveExactFn resolve = (ResolveExactFn)FindEngine("recaver_resolve_native_exact_v1");
    // MSVC identity generated for the declaration, REC_NATIVE_CODE = 1.
    // Stay passive if the host lacks the exact resolver or symbol.
    return resolve ? resolve("?Tick@ModLoader@Mod@Caver@@QEAAXMPEAVGameViewController@3@@Z", 1) : NULL;
#else
    return FindEngine("_ZN5Caver3Mod9ModLoader4TickEfPNS_18GameViewControllerE");
#endif
}

static void DetourTick(void* self, float dt, void* view_controller) {
    ++g_frameCounter;
    if ((g_frameCounter % 600) == 1) {
        fprintf(stderr, "[ProHookCMod] Intercepted tick #%llu (dt=%.4f)\n",
                (unsigned long long)g_frameCounter, dt);
    }
    if (g_origTick) {
        g_origTick(self, dt, view_controller);
    }
}

MOD_EXPORT void recaver_mod_init(void) {
    if (g_tickHook) return;  // Idempotent initialization.
    // This demonstrates detours, not a required hook. Prefer engine events
    // for ordinary updates. All operations are on the managed game thread.
    InstallFn install = (InstallFn)FindEngine("ProHook");
    DeleteFn remove = (DeleteFn)FindEngine("ProHookDelete");
    void* target = FindExactTick();
    if (!install || !remove || !target) {
        fprintf(stderr, "[ProHookCMod] Missing exact target or hook API; passive mode.\n");
        return;
    }

    void* original = NULL;
    PHHook hook = install(target, (void*)&DetourTick, &original);
    if (!hook || !original) {
        if (hook) remove(hook);
        fprintf(stderr, "[ProHookCMod] Hook backend rejected target; passive mode.\n");
        return;
    }
    g_origTick = (TickFn)original;
    g_deleteHook = remove;
    g_tickHook = hook;
    g_frameCounter = 0;
    fprintf(stderr, "[ProHookCMod] Hook installed cleanly.\n");
}

MOD_EXPORT void recaver_mod_shutdown(void) {
    if (g_tickHook && g_deleteHook) {
        g_deleteHook(g_tickHook);
    }
    g_tickHook = NULL;
    g_origTick = NULL;
    g_deleteHook = NULL;
    fprintf(stderr, "[ProHookCMod] Shutdown complete (total ticks observed: %llu).\n",
            (unsigned long long)g_frameCounter);
}
