# ReCaver Modding SDK

![Target](https://img.shields.io/badge/target-Android%20%7C%20Linux%20%7C%20Windows-blue?style=flat-square)
![Compatibility](https://img.shields.io/badge/compatibility-TouchFoo%201.4.13%20%2B%20ReCaver-success?style=flat-square)
![Toolchain](https://img.shields.io/badge/toolchain-C11%20%7C%20C%2B%2B14%20%7C%20Rust-informational?style=flat-square)
![License](https://img.shields.io/badge/license-CESL--SDK%20(Community%20Grant)-purple?style=flat-square)
![Headers](https://img.shields.io/badge/headers-520%2B%20Engine%20Headers-orange?style=flat-square)

Official public modding SDK for **ReCaver / CaverEngine** and **Swordigo 1.4.13** (`com.touchfoo.swordigo`).
Build native **C11**, **C++14**, **Rust**, and **LuaJIT / Lua 5.1** mods across **Android (`arm64-v8a` / `armeabi-v7a`)**, **Linux (`x86_64`)**, and **Windows (`x64`)** using strongly typed engine headers, a no-hook event bus, a cross-platform hooking ABI (`ProHook` / `NativeHook`), and declarative vector UI.

See the [ReCaver 1.4 SDK candidate baseline](docs/RELEASE-1.4.md) and [published 1.3 SDK baseline](docs/RELEASE-1.3.md),
[Windows ABI and RCS](docs/WINDOWS-ABI.md), and the [shipping Lua surface](docs/LUA.md).
Historical [ReCaver 1.1 / Waygate 0.2 downloads and qualification](docs/RELEASE-1.1.md) remain documented.
For 1.5 candidate builds, see the [native Lua module reference](docs/LUA_NATIVE_MODULES.md).
See the [stock ARMv7 ABI audit](docs/STOCK-ARMV7-ABI.md) before sharing C++ layouts between native ReCaver and stock Swordigo.
A matching header is not a cross-version ABI guarantee. ExternalSessionV2 is an
opt-in, evolving integration surface, not a promise of binary compatibility
between engine builds.

---

## What ReCaver Provides

| Layer | Header / Module | Language | Purpose |
|---|---|---|---|
| **Event Bus** | `<caver/mod/ModEvents.h>` | C++14 | Zero-patch gameplay, render, damage, combat, asset, armor, and Lua init hooks |
| **Pure-C Hooking ABI** | `<caver/mod/ProHook.h>` | C11 / C++ / Rust | Cross-platform GlossHook-compatible C API (`ProHook*`) backed by Dobby |
| **GlossHook Source Shim** | `<caver/mod/ProHook_GlossCompat.h>` | C11 / C++ | Drop-in `Gloss*` macro aliases for porting Android GlossHook mods to all OSes |
| **C++ Hooking Facade** | `<caver/mod/NativeHook.h>` | C++14 | Typed detour, symbol resolution, code patching, vtable patching, auto-unhook |
| **Runtime Support** | `<caver/mod/ModSupport.h>` | C++14 | Time scale (`SetTimeScale`), cinematic camera (`SetCinematicCamera`), VFS |
| **Mod Host** | `<caver/mod/ModLoader.h>` | C++14 | Auto-discovery (`mod.toml` / `mod.json`), `recaver_mod_init` / `recaver_mod_shutdown` |
| **OS Abstraction** | `<caver/platform/OS.h>` | C++14 | Unified `DynamicLibrary`, `Memory::ProtectRWX`, `FlushInstructionCache`, `FS` |
| **Vector UI** | `<caver/mod/GUILuaButton.h>` | C++14 / Lua | Procedural SDF vector HUD buttons (`Button.New { ... }`) |
| **Lua 5.1 -> LuaJIT ABI** | Engine-internal | ABI | `144+` mangled `_Z*lua*` ELF aliases + `LuaJITResolver` for legacy 1.4.13 `.so` mods |
| **Android `libGlossHook.so`** | Engine-internal | C ABI | Forwarding shim on Android so unmodified GlossHook `.so` mods route into `ProHook` |

---

## Dual-Target Architecture

```
                         +----------------------------------+
                         |        ReCaver SDK Headers       |
                         |   <caver/...>  &  ProHook.h      |
                         +----------------+-----------------+
                                          |
                 +------------------------+------------------------+
                 v                                                 v
+---------------------------------+               +---------------------------------+
|   Target A: ReCaver Native      |               |  Target B: TouchFoo 1.4.13      |
|   (Android / Linux / Windows)   |               |  (Vanilla libswordigo.so)       |
+---------------------------------+               +---------------------------------+
| - Direct symbol exports         |               | - Audited target-specific ABI   |
| - ModEvents (zero-patch hooks)  |               | - ProHook / GlossCompat detours |
| - ProHook + NativeHook (Dobby)  |               | - Zero raw hex offset hacks     |
| - LuaJIT + mangled Lua 5.1 ABI  |               | - Shared C/C++ mod codebase     |
+---------------------------------+               +---------------------------------+
```

### Key Capabilities
1. **No-Hook Gameplay Events (`Caver::Mod::Events`)**: Subscribe directly to frame ticks, render passes, scene loads, hero melee swings, skill casts, damage filtering with attacker attribution, asset path overrides, armor model overrides, and Lua state initialization.
2. **Cross-Platform Hooking (`ProHook` & `NativeHook`)**:
   - Powered internally by **Dobby** with all Dobby symbols hidden and zero `dobby.h` leakage.
   - `ProHook` exposes a pure `extern "C"` ABI usable from **C11**, **C++14**, and **Rust** FFI on Linux, Windows, and Android.
   - `ModLoader::DestroyHost()` automatically unhooks all registered detours before closing mod libraries on reload or shutdown.
3. **Legacy 1.4.13 Binary Compatibility**:
   - ReCaver exports `144+` C++-mangled Lua 5.1.5 aliases (`Lua51MangledCompat`) backed by LuaJIT, plus `LuaJITResolver` inside `NativeHook::ResolveSymbol` / `ProHookSymbol`.
   - On Android, ReCaver builds a forwarding `libGlossHook.so` over `ProHook*` so existing launcher `.so` mods can resolve `GlossInit`, `GlossHook`, `GlossHookByName`, and `GlossHookDelete`.
4. **Cross-OS Platform Layer (`Caver::OS`)**: Write one mod without `#ifdef _WIN32` / `#ifdef __ANDROID__` boilerplate for `dlopen`/`LoadLibraryA`, `mprotect`/`VirtualProtect`, or instruction cache flushing.

5. **Native Input Actions (1.4 development)**: [versioned C-compatible input action API](docs/INPUT_ACTIONS.md) with a [managed native example](examples/cpp/native_input_action/). Optional capability discovery, no NativeHook required; not available in older releases.

---

## SDK Directory Layout

```
include/caver/
├── component/    Entity Component System (HealthComponent, CharControllerComponent, TransformComponent, ...)
├── core/         Math, geometry, Color, Vector2/3, Matrix4, Rectangle, GameState, GameOptions
├── editor/       EditorSession, FileRift, gizmos, camera, viewport helpers
├── gui/          GUIView, GUIWindow, GUILabel, GUIButton, FontLibrary, GameOverlayView, XML loader
├── input/        InputMapService, GameInputButton, ControlRegistry
├── mod/          ModEvents, ModLoader, NativeHook, ProHook, ProHook_GlossCompat, ModSupport, GUILuaButton
├── model/        Mesh, Model, ModelInstance, ModelLibrary, GLBLoader
├── navigation/   3D navigation & Detour integration
├── physics/      CollisionShape, PhysicsObjectState, Raycast, World3DSession
├── platform/     OS.h (DynamicLibrary, Memory, FS, Process)
├── proto/        Protobuf-generated GameData / Scene definitions
├── render/       RenderingContext, TextureLibrary, GL3Backend, VulkanBackend, SkyDome
├── scene/        Scene, SceneObject, SceneGrid, GameSceneController, ObjectTemplate
└── systems/      Audio, Item, Map, Quest, StoreController, PlayerProfile
```

---

## Included Examples

| Example | Language | Demonstrates | Path |
|---|---|---|---|
| **Combatch Combat+** | C++14 | Refactored from Combatch+: armor model resolver, combo rank tracker (`D`–`SSS`), kill-streak slow-mo & cinematic camera (`SetTimeScale`, `SetCinematicCamera`), `ModEvents`, `NativeHook::GetInfo()` | [examples/cpp/combatch_combat_plus](examples/cpp/combatch_combat_plus) |
| **ProHook C11 Mod** | C11 | Pure C `ProHook.h`: `ProHookInit`, `ProHookGetInfo`, `ProHookGetLibBias`, `ProHookByName`, `ProHookDelete` | [examples/c/prohook_c_mod](examples/c/prohook_c_mod) |
| **Hello ReCaver (Rust)** | Rust | Rust `cdylib` FFI calling `ProHookInit`, `ProHookGetInfo`, `ProHookGetLibBias`, `ProHookByName`, `ProHookDelete` | [examples/rust/hello_recaver](examples/rust/hello_recaver) |

---

## Documentation

- [Architecture Overview](docs/ARCHITECTURE.md) — Engine layout, dual-target parity, and `Caver::OS`
- [Hooking Guide (`ProHook` & `NativeHook`)](docs/HOOKING.md) — C/Rust/C++ hooking, `ProHook_GlossCompat.h`, `libGlossHook.so`, and LuaJIT symbol resolution
- [Event Reference (`ModEvents` & `ModSupport`)](docs/EVENTS.md) — Complete list of engine callbacks, signatures, and cinematic/time-scale helpers
- [Compiling Native Mods](docs/COMPILING.md) — C11, C++14, Rust, and Android NDK build commands
- [Mod Packaging](docs/PACKAGING.md) — `mod.toml`, `mod.json`, folder layout, and multi-arch binaries

---

## License & Attribution

- Licensed under **CESL-SDK (Community Grant)** — see [LICENSE](LICENSE).
- Standard credit: **Quantum Creeper / Aevora Labs**.

### AEGIS development security interface

See [Security policy and native extension compatibility](docs/SECURITY_POLICY.md) for capability queries, restrictive mod requirements and controlled shutdown. This 1.4 development interface is not a client attestation mechanism. Use capability checks and preserve compatibility with older engines.
