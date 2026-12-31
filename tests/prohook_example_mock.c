// Tests the example via its actual shared-library entry points with an
// engine-shaped mock; this does not install a real machine-code detour.
#include <assert.h>
#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef void (*TickFn)(void*, float, void*);
typedef void (*Lifecycle)(void);
static TickFn detour;
static int calls, deletes, installs, reject;
static int self_, controller_;
static const float dt_ = 0.125f;

static void Original(void* self, float dt, void* controller) {
    assert(self == &self_ && dt == dt_ && controller == &controller_);
    ++calls;
}

void ExactTick(void*, float, void*) __asm__("_ZN5Caver3Mod9ModLoader4TickEfPNS_18GameViewControllerE");
void ExactTick(void* self, float dt, void* controller) {
    Original(self, dt, controller);
}

void* ProHook(void* target, void* replacement, void** original) {
    assert(target == (void*)ExactTick && replacement && original);
    ++installs;
    if (reject == 1) return NULL;
    detour = (TickFn)replacement;
    *original = reject == 2 ? NULL : (void*)Original;
    return &detour;
}

void ProHookDelete(void* handle) {
    assert(handle == &detour);
    ++deletes;
    detour = NULL;
}

int main(int argc, char** argv) {
    assert(argc == 2);
    void* module = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    if (!module) fprintf(stderr, "%s\n", dlerror());
    assert(module);
    Lifecycle init = (Lifecycle)dlsym(module, "recaver_mod_init");
    Lifecycle shutdown = (Lifecycle)dlsym(module, "recaver_mod_shutdown");
    assert(init && shutdown);

    init();
    init(); // idempotent
    assert(installs == 1 && detour);
    detour(&self_, dt_, &controller_);
    assert(calls == 1);
    shutdown();
    shutdown(); // idempotent
    assert(deletes == 1 && !detour);

    reject = 1;
    init(); // hook rejected by backend
    assert(installs == 2 && deletes == 1 && !detour);
    shutdown();

    reject = 2;
    init(); // backend returned a handle but no callable trampoline
    assert(installs == 3 && deletes == 2 && !detour);
    shutdown();

    reject = 0;
    init(); // successful reload
    assert(installs == 4 && detour);
    detour(&self_, dt_, &controller_);
    shutdown();
    assert(calls == 2 && deletes == 3 && !detour);
    assert(dlclose(module) == 0);
    puts("PASS: actual plugin entry points, complete Tick arguments, optional hook rejection, cleanup, reload");
    return 0;
}
