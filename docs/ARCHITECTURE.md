# ReCaver Architecture Overview

## 1. Dual-Target Binary Parity
- **ReCaver Native (Linux, Windows, Android)**: Direct dynamic exports (`-rdynamic` on Linux, `__declspec(dllexport)` / default visibility on Windows & Android), `Caver::Mod::Events`, `ProHook` / `NativeHook`, LuaJIT + mangled Lua 5.1 compatibility, and `GUILuaButton` procedural SDF buttons.
- **TouchFoo 1.4.13 (`libswordigo.so`)**: Matching C++14 class layouts, vtable order, and member offsets under `include/caver/`, paired with `ProHook` / `ProHook_GlossCompat.h` for dynamic interception.

## 2. Modding & Hooking Stack
- `ModLoader` (`include/caver/mod/ModLoader.h`): Discovers mods from `mods/<id>/`, parses `mod.toml` / `mod.json`, loads native `.so` / `.dll` modules (`recaver_mod_init` -> `caver_mod_init` -> `mod_init`), runs sandboxed Lua scripts, ticks per frame, and cleans up hooks via `NativeHook::UnhookAll()` before closing libraries in `DestroyHost()`.
- `ModEvents` (`include/caver/mod/ModEvents.h`): High-level C++14 event bus for update, render, scene, entity, combat, asset, armor, and Lua state initialization.
- `ProHook` & `NativeHook` (`ProHook.h`, `NativeHook.h`, `ProHook_GlossCompat.h`): Cross-platform hooking backed internally by hidden Dobby, with zero `dobby.h` leakage.
- `Caver::OS` (`include/caver/platform/OS.h`): Unified `DynamicLibrary::Open/GetSymbol/GetModuleBase/Close`, `Memory::ProtectRWX/FlushInstructionCache`, `FS`, and `Process` across Linux, Windows, and Android.

## Stable launcher and independent release lifecycles

Waygate 0.2.1 becomes the long-lived stable desktop launcher baseline only
after native Windows qualification of the frozen build 121 and the applicable
Linux release checks. After its release, freeze unnecessary launcher feature
development. Continue maintenance, genuine bug fixes, security corrections and
necessary compatibility work; prioritize ReCaver and Waygate Connect instead
of continuous launcher expansion.

ReCaver and Waygate have independent versions, build identities, release
cadences, downloads, update channels and qualification gates. Sharing a
distribution repository does not couple their release numbers. Do not require
a new launcher for each engine or mod update. Future engines should retain
the latest stable Waygate interface wherever practical. Preserve RCSP v1 and
existing capabilities; introduce optional, additive extensions and negotiate
them by capability, not version strings. Version/build/hash are useful
diagnostics and signed-package integrity evidence, not a manual launch allowlist.

Unknown engine versions and optional unavailable integration features must not
prevent intentional manual execution. Attempt supported integration based on
detected capabilities, otherwise explain which features are unavailable and
allow a standalone launch of the user-selected executable without invented
flags, forced session ownership or automatic process termination. Genuine
architecture, missing-file/dependency, unsafe path and signed package integrity
failures remain distinct. Preserve engine-only operation permanently: no
Waygate, store, profiles, RCSP or network service is required to run ReCaver.

Keep the store, asset registration, installation health and profile/mod/save
infrastructure data-driven and compatible with independently updated packages;
avoid hardcoded engine/mod release lists. Preserve user data and previous
installation generations during recovery and updates. Release and automatic
channel promotion are separate authorization and qualification decisions.
Never modify immutable published artifacts; keep native hardware evidence
separate from Wine or software-renderer tests.
