# Hooking Guide: `ProHook`, `NativeHook`, and `GlossCompat`

ReCaver provides a two-tier hooking stack powered internally by **Dobby** (with all Dobby headers and symbols hidden from mods):

1. **`ProHook` (`<caver/mod/ProHook.h>`)** — Pure `extern "C"` ABI for **C11**, **C++**, and **Rust** mods. The API is available on Android, Linux, and Windows; symbol names, resolution and supported ABI differ by host.
2. **`NativeHook` (`<caver/mod/NativeHook.h>`)** — First-party **C++14** facade with typed helpers, `ModEvents` forwarders, and automatic per-host cleanup on mod unload/reload.

---

## 1. Pure-C / Rust API (`ProHook.h`)

```c
#include <caver/mod/ProHook.h>

static PHHook g_hook = NULL;
static void (*g_orig)(void*, float) = NULL;

static void MyDetour(void* self, float dt) {
    if (g_orig) g_orig(self, dt);
}

PROHOOK_API void recaver_mod_init(void) {
    ProHookInit(false);
    g_hook = ProHookByName(
        NULL,
        "_ZN5Caver3Mod9ModLoader4TickEfPNS_18GameViewControllerE",
        (void*)&MyDetour,
        (void**)&g_orig,
        NULL
    );
}

PROHOOK_API void recaver_mod_shutdown(void) {
    if (g_hook) {
        ProHookDelete(g_hook);
        g_hook = NULL;
    }
}
```

### Core `ProHook` Functions
- `ProHookInit(bool is_init_linker)` / `ProHookEnableLog(bool enable)` / `ProHookGetInfo()`
- `ProHookOpen(const char* lib_name)` / `ProHookClose(PHHandle handle, bool is_dlclose)`
- `ProHookGetLibBias(const char* lib_name)` — returns the host binary load bias when `lib_name == NULL`
- `ProHookSymbol(PHHandle handle, const char* symbol, size_t* sym_size)` — resolves engine, `dlsym`, and mangled Lua 5.1 -> LuaJIT symbols
- `ProHook(void* sym_addr, void* new_func, void** old_func)`
- `ProHookByName(const char* lib_name, const char* sym_name, void* new_func, void** old_func, ProHookCallback cb)`
- `ProHookAddr(...)` / `ProHookAddrByName(...)`
- `ProHookDelete(PHHook hook)` / `ProHookEnable(PHHook hook)` / `ProHookDisable(PHHook hook)`
- `ProHookPatch(void* addr, const uint8_t* bytes, uint32_t size)`

---

## 2. C++14 API (`NativeHook.h`)

`Caver::Mod::NativeHook` exposes:
- `HookFunction(void* target, void* detour, void** original)`
- `HookSymbol(const char* imageName, const char* symbolName, void* detour, void** original)`
- `Unhook(void* target)` / `UnhookHandle(HookHandle handle)` / `UnhookAll()`
- `SetHookEnabled(HookHandle handle, bool enabled)`
- `CodePatch(void* address, const uint8_t* bytes, uint32_t size)`
- `HookVTable(void* vtable, size_t index, void* detour, void** original)`
- `ResolveSymbol(const char* imageName, const char* symbolName)`
- `GetInfo()` — returns `"Caver NativeHook / ProHook (Supports GlossHook-style API; Powered by Dobby)"`

All hooks installed through `NativeHook` or `ProHook` are tracked and automatically unhooked in `ModLoader::DestroyHost()` before any mod `.so`/`.dll` is unloaded.

---

## 3. Porting Android `GlossHook` Mods

- **Source-level porting**: Include `<caver/mod/ProHook_GlossCompat.h>` to map `GlossInit`, `GlossOpen`, `GlossClose`, `GlossGetLibBias`, `GlossSymbol`, `GlossHook`, `GlossHookByName`, `GlossHookAddr`, `GlossHookAddrByName`, `GlossHookDelete`, `GlossHookEnable`, and `GlossHookDisable` directly to `ProHook*` across Android, Linux, and Windows.
- **Binary-level Android shim**: On Android, ReCaver builds `libGlossHook.so` forwarding all `Gloss*` C ABI symbols to `ProHook*` in `libswordigo.so`.
- **Lua 5.1 -> LuaJIT compatibility**: ReCaver exports `144+` C++-mangled `_Z*lua*` ELF aliases (`Lua51MangledCompat`) and resolves them in `NativeHook::ResolveSymbol` / `ProHookSymbol` (`LuaJITResolver`), so legacy 1.4.13 mods that `dlsym` TouchFoo's C++ Lua symbols work on LuaJIT without shipping a second Lua 5.1 binary.

For Windows release builds see [Windows ABI and RCS](WINDOWS-ABI.md). Do not reuse Android mangled names, vtable assumptions, or addresses on Windows.
