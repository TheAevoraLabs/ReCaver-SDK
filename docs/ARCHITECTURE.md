# ReCaver Architecture Overview

## 1. Dual-Target Binary Parity
- **ReCaver Native (Linux, Windows, Android)**: Direct dynamic exports (`-rdynamic` on Linux, `__declspec(dllexport)` / default visibility on Windows & Android), `Caver::Mod::Events`, `ProHook` / `NativeHook`, LuaJIT + mangled Lua 5.1 compatibility, and `GUILuaButton` procedural SDF buttons.
- **TouchFoo 1.4.13 (`libswordigo.so`)**: Recovered C++14 interfaces under `include/caver/` (only use class layouts, vtables and member offsets for a verified target; see the [stock ARMv7 audit](STOCK-ARMV7-ABI.md)), paired with `ProHook` / `ProHook_GlossCompat.h` for dynamic interception.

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


## ReCaver 1.2 additive runtime facilities

- `RuntimeGround.h`: scene-owned shared strip templates, authored-matching
  floor/ceiling profiles and opt-in visual end caps.
- `RuntimeLiquid.h`: scene-owned animated water/lava-like presentation. No
  solid body or automatic damage; the gameplay layer owns hazard semantics.
- `World3DSession::SetCharacterBodyCollisionIgnored`: opt-in locomotion
  filtering for one live character/rigid-body pair; handles expire at
  destruction. It does not suppress weapon/damage/spatial queries or change
  unrelated bodies. Treat this as an optional host capability.
- `ExternalSessionV2.h`: evolving Waygate Connect native integration now
  includes additive spell/body/quest and room tasks, and a headless
  texture-upload capability. This is a development integration interface;
  full multiplayer campaign parity and ABI compatibility across builds are
  not established. Existing ExternalSessionV1 remains separate and supported.

Header synchronization is source-level evidence, not a guarantee that any
particular platform binary has been qualified. Use the native ABI contract
and exact symbol APIs documented in NATIVE_COMPATIBILITY_1.2.md.
