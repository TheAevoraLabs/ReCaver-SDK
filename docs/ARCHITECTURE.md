# ReCaver Architecture Overview

## 1. Dual-Target Binary Parity
- **ReCaver Native (Linux, Windows, Android)**: Direct dynamic exports (`-rdynamic` on Linux, `__declspec(dllexport)` / default visibility on Windows & Android), `Caver::Mod::Events`, `ProHook` / `NativeHook`, LuaJIT + mangled Lua 5.1 compatibility, and `GUILuaButton` procedural SDF buttons.
- **TouchFoo 1.4.13 (`libswordigo.so`)**: Matching C++14 class layouts, vtable order, and member offsets under `include/caver/`, paired with `ProHook` / `ProHook_GlossCompat.h` for dynamic interception.

## 2. Modding & Hooking Stack
- `ModLoader` (`include/caver/mod/ModLoader.h`): Discovers mods from `mods/<id>/`, parses `mod.toml` / `mod.json`, loads native `.so` / `.dll` modules (`recaver_mod_init` -> `caver_mod_init` -> `mod_init`), runs sandboxed Lua scripts, ticks per frame, and cleans up hooks via `NativeHook::UnhookAll()` before closing libraries in `DestroyHost()`.
- `ModEvents` (`include/caver/mod/ModEvents.h`): High-level C++14 event bus for update, render, scene, entity, combat, asset, armor, and Lua state initialization.
- `ProHook` & `NativeHook` (`ProHook.h`, `NativeHook.h`, `ProHook_GlossCompat.h`): Cross-platform hooking backed internally by hidden Dobby, with zero `dobby.h` leakage.
- `Caver::OS` (`include/caver/platform/OS.h`): Unified `DynamicLibrary::Open/GetSymbol/GetModuleBase/Close`, `Memory::ProtectRWX/FlushInstructionCache`, `FS`, and `Process` across Linux, Windows, and Android.
