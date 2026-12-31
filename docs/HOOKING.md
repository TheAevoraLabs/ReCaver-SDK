# Hooking Guide: `ProHook`, `NativeHook`, and `GlossCompat`

ReCaver provides a two-tier hooking stack powered internally by **Dobby** (with all Dobby headers and symbols hidden from mods):

1. **`ProHook` (`<caver/mod/ProHook.h>`)** — Pure `extern "C"` ABI for **C11**, **C++**, and **Rust** mods. The API is available on Android, Linux, and Windows; symbol names, resolution and supported ABI differ by host.
2. **`NativeHook` (`<caver/mod/NativeHook.h>`)** — First-party **C++14** facade with typed helpers, `ModEvents` forwarders, and automatic per-host cleanup on mod unload/reload.

---

## 1. Pure-C / Rust API (`ProHook.h`)

The [C11 example](../examples/c/prohook_c_mod) and [Rust example](../examples/rust/hello_recaver)
discover the hook API and exact target at runtime. They passively decline when
the hook API or target is unavailable, and explicitly release their hook
during shutdown. They demonstrate a detour, not the preferred mechanism for
ordinary frame updates (see [engine events](EVENTS.md)).

A member-function detour must forward every actual argument, including
the implicit object pointer. For example, the public declaration
`ModLoader::Tick(float, GameViewController*)` requires the following
native call shape:

```c
typedef void (*TickFn)(void* self, float dt, void* view_controller);
static TickFn original_tick;

static void DetourTick(void* self, float dt, void* view_controller) {
    original_tick(self, dt, view_controller);
}
```

The third parameter is essential. Dropping it from the trampoline call
can corrupt the host even if symbol lookup and hook installation succeed.
The example binds the ELF identity directly via the loaded engine's
symbol table. On Windows it uses the exact RCS resolver (code kind) and
the MSVC linker identity, never the legacy substring fallback. If the
exact resolver is absent, the Windows example stays passive. Ordinary
stock Swordigo does not expose the ReCaver-only ModLoader tick; these demos
are not stock Caver hooks. Resolve and qualify every prototype for the host
you support.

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
