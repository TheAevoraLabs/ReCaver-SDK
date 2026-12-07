// ProHook C11 Example Mod for ReCaver / Swordigo
// Credit: Quantum Creeper / Aevora Labs

#include <caver/mod/ProHook.h>

#include <stdint.h>
#include <stdio.h>

typedef void (*TickFn)(void* self, float dt);

static PHHook g_tickHook = NULL;
static TickFn g_origTick = NULL;
static uint64_t g_frameCounter = 0;

static void DetourTick(void* self, float dt) {
    ++g_frameCounter;
    if ((g_frameCounter % 600) == 1) {
        fprintf(stderr, "[ProHookCMod] Intercepted tick #%llu (dt=%.4f)\n",
                (unsigned long long)g_frameCounter, dt);
    }
    if (g_origTick) {
        g_origTick(self, dt);
    }
}

PROHOOK_API void recaver_mod_init(void) {
    ProHookInit(false);
    fprintf(stderr, "[ProHookCMod] %s\n", ProHookGetInfo());
    fprintf(stderr, "[ProHookCMod] Host load bias: 0x%llx\n",
            (unsigned long long)ProHookGetLibBias(NULL));

    // Hook Caver::Mod::ModLoader::Tick(float, Caver::GameViewController*) by mangled symbol.
    // On TouchFoo 1.4.13 or ReCaver, ProHookByName resolves across Linux, Windows, and Android.
    g_tickHook = ProHookByName(
        NULL,
        "_ZN5Caver3Mod9ModLoader4TickEfPNS_18GameViewControllerE",
        (void*)&DetourTick,
        (void**)&g_origTick,
        NULL
    );

    if (g_tickHook) {
        fprintf(stderr, "[ProHookCMod] Hook installed cleanly.\n");
    } else {
        fprintf(stderr, "[ProHookCMod] Target symbol not found in host; running in passive mode.\n");
    }
}

PROHOOK_API void recaver_mod_shutdown(void) {
    if (g_tickHook) {
        ProHookDelete(g_tickHook);
        g_tickHook = NULL;
        g_origTick = NULL;
    }
    fprintf(stderr, "[ProHookCMod] Shutdown complete (total ticks observed: %llu).\n",
            (unsigned long long)g_frameCounter);
}
