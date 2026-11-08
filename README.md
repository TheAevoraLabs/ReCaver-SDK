# ReCaver Public Modding SDK

![Target](https://img.shields.io/badge/target-Android%20%7C%20Linux%20%7C%20Windows-blue?style=flat-square)
![Compatibility](https://img.shields.io/badge/compatibility-TouchFoo%201.4.13%20%2B%20ReCaver-success?style=flat-square)
![Toolchain](https://img.shields.io/badge/toolchain-Clang%2018%20%7C%20GCC%20%7C%20MSVC%20%7C%20Rust-informational?style=flat-square)
![License](https://img.shields.io/badge/license-CESL--SDK%20(Community%20Grant)-purple?style=flat-square)
![Classes](https://img.shields.io/badge/headers-400%2B%20Engine%20Classes-orange?style=flat-square)

Welcome to the official **ReCaver Modding SDK** — the unified C++ header library and developer interface for **Swordigo 1.4.13** (`com.touchfoo.swordigo`) and the reconstructed **ReCaver** multi-platform engine.

This repository provides clean, strongly typed C++ declarations, virtual method tables, member offsets, and runtime event hooks matching the game engine. It allows modders and researchers to build native shared libraries (`.so` / `.dll`), Lua mods, vector UI overlays, and external tools with full compile-time type safety.

---

## Dual-Target Binary Compatibility

The ReCaver SDK is engineered to support two distinct target environments seamlessly:

```
                          ┌───────────────────────────┐
                          │     ReCaver SDK Headers   │
                          │     <caver/...>           │
                          └─────────────┬─────────────┘
                                        │
                 ┌──────────────────────┴──────────────────────┐
                 ▼                                             ▼
  ┌─────────────────────────────┐               ┌─────────────────────────────┐
  │  Target A: ReCaver Native   │               │   Target B: Original 1.4.13 │
  │  (Linux, Android, Windows)  │               │   Touch Foo libswordigo.so  │
  ├─────────────────────────────┤               ├─────────────────────────────┤
  │ Direct Dynamic Linking      │               │ Dynamic Interception        │
  │ (-rdynamic Symbol Export)   │               │ (GlossHook, Dobby, Frida)   │
  │ No-Hook Event Relay         │               │ Type-Safe Struct Casts      │
  │ Auto Mod Discovery          │               │ Zero Hex-Offset Guessing    │
  └─────────────────────────────┘               └─────────────────────────────┘
```

### 1. Target A: ReCaver Native Standalone Engine
* **Direct Symbol Linking**: ReCaver executables and libraries export dynamic symbols (`-rdynamic -Wl,--export-dynamic`). Native mod libraries (`.so` / `.dll`) are loaded directly by the engine's mod host via `dlopen`.
* **Zero Hooking Required**: Subscribe directly to native engine events via `Caver::Mod::Events` without memory patching or inline assembly trampolines.
* **Declarative Vector UI**: Create procedural, shader-driven HUD elements and buttons via `Caver::GUILuaButton` and `Button.New { ... }`.
* **Standard Mod Package**: Drop your mod folder into `mods/<mod_name>/` containing `mod.toml` and compiled binaries.

### 2. Target B: Original Touch Foo Swordigo 1.4.13 Binary (`libswordigo.so`)
* **1:1 Memory Layout Parity**: Struct sizes, member offsets, virtual table indices, and alignment match the shipped 1.4.13 Android binary (`arm64-v8a` and `armeabi-v7a`).
* **Type-Safe Dynamic Hooking**: When using hook libraries (`GlossHook`, `Dobby`, `Substrate`, or `Frida`), you can cast native object pointers directly to real types (e.g., `Caver::GameSceneController*`, `Caver::HealthComponent*`, `Caver::SceneObject*`).
* **Goodbye Raw Hex Offsets**: Eliminate fragile code like `*(int*)(ptr + 0x78)`. Write clean, maintainable C++: `hc->m_currentHealth = 100;`.

---

## SDK Header Taxonomy

The SDK provides over 400 complete C++ class definitions organized by engine subsystem under `include/caver/`:

```
include/caver/
├── component/                 Entity Component System (ECS)
│   ├── HealthComponent.h              Health, max HP, damage states, invulnerability
│   ├── CharControllerComponent.h      Hero movement kinematics, jump states, speed
│   ├── TransformComponent.h           3D world matrix, scale, translation, rotation
│   ├── MagicSpellCastComponent.h      Spells, projectile instantiation, mana
│   ├── GenericMonsterController.h     Enemy AI logic, aggro ranges, patrol states
│   ├── PhysicsPlatformComponent.h     Kinematic moving platforms, waypoints
│   ├── FireEmitterComponent.h         Particle emitter kinematics, color gradients
│   └── (80+ additional components)    Combat, animation, triggers, outlets
├── scene/                     Scene Graph & Spatial Partitioning
│   ├── Scene.h                        Active world container, entity lists, lights
│   ├── SceneObject.h                  Base game entity, hierarchy, speed multipliers
│   ├── SceneGrid.h                    Spatial cell partitioning, collision queries
│   ├── ObjectTemplate.h               Prefab instantiation, property serialization
│   └── FastVector.h                   High-performance engine-native contiguous list
├── gui/                       CaverGUI Subsystem
│   ├── GUIView.h                      Base view hierarchy, coordinate transforms
│   ├── GUIWindow.h                    Top-level window manager and touch responder
│   ├── GUILuaButton.h                 Procedural SDF vector button subsystem
│   ├── ItemOverlay.h                  In-game HUD inventory overlays
│   ├── ExperienceBar.h                XP display, leveling animations
│   └── PreviewSceneView.h             Turntable 3D character preview viewport
├── mod/                       Engine-Native Modding Architecture
│   ├── ModEvents.h                    No-hook event relay (pre/post update & render)
│   ├── ModLoader.h                    Lifecycle coordinator and mod discovery
│   ├── ModLuaApi.h                    Engine Lua 5.1 sandboxed environment bindings
│   ├── ModLuaFs.h                     Virtual filesystem (fs.*) abstractions
│   └── GUILuaButtonManager.h          Manager for engine-native vector GUI buttons
├── core/                      Math, Geometry & Game State
│   ├── Matrix4.h                      Column-major 4x4 matrix transformations
│   ├── Vector2.h / Vector3.h          2D and 3D vector arithmetic
│   ├── Rectangle.h                    Axis-aligned bounding boxes and view bounds
│   ├── Geometry2D.h                   Line intersection, convex polygon tests
│   ├── GameState.h                    Progression state, unlocked spells, coins
│   └── FWTouch.h                      Touch input event structures and phases
├── physics/                   Impulse Physics & Collision
│   ├── CollisionShape.h               Box, sphere, and capsule collision hulls
│   ├── CollisionIntersection.h        Narrow-phase SAT intersection tests
│   └── Raycast.h                      World raycast queries and hit records
├── render/                    Multi-Backend Rendering Interfaces
│   ├── RenderingContext.h             Render state manager, matrices, draw queues
│   ├── TextureLibrary.h               Texture caching and atlas management
│   ├── GL3Backend.h                   Modern OpenGL 3.3 Core desktop pipeline
│   ├── GL3Vanilla.h                   Pro Vanilla fixed-function shader definitions
│   └── vulkan/                        Vulkan rendering backend interfaces
├── animation/                 Skeletal & Blend Animation
│   ├── Skeleton.h / Model.h           POD / GLB skeletal hierarchical joints
│   └── BlendAnimationComponent.h      Bone weight blending and playback channels
└── systems/                   High-Level Gameplay Systems
    ├── PlayerProfile.h                Save file profile records and serialization
    ├── ProfileManager.h               Profile selection and cloud synchronization
    ├── AchievementsManager.h          Achievement tracking, progress counters
    └── MapNode.h                      Overworld map navigation topology
```

---

## Modding Walkthroughs

### 1. Creating a Native C++ Mod (ReCaver Event Relay)

Native ReCaver mods do not need to install inline hooks. Instead, they register listener delegates with `Caver::Mod::Events`.

#### Project Setup:
Create your mod directory structure:
```text
my_combat_mod/
├── mod.toml
└── src/
    └── mod_main.cpp
```

#### Manifest (`mod.toml`):
```toml
[mod]
id = "my_combat_mod"
name = "Advanced Combat Mod"
version = "1.0.0"
author = "Your Name"
description = "Demonstration of ReCaver native event relay"

[entry]
native = "bin/linux-x86_64/libmy_combat_mod.so"
```

#### Implementation (`src/mod_main.cpp`):
```cpp
#include <caver/mod/ModEvents.h>
#include <caver/scene/Scene.h>
#include <caver/scene/SceneObject.h>
#include <caver/component/HealthComponent.h>
#include <caver/core/Vector3.h>
#include <iostream>

// Exported initialization entry point
extern "C" void recaver_mod_init() {
    std::cout << "[CombatMod] Initialized native module." << std::endl;

    // 1. Listen for Scene loading
    Caver::Mod::Events::OnSceneLoaded([](Caver::Scene* scene, const std::string& name) {
        std::cout << "[CombatMod] World loaded: " << name << std::endl;
    });

    // 2. Intercept entity damage (Godmode or damage multipliers)
    Caver::Mod::Events::OnEntityTakeDamage([](Caver::SceneObject* target, float* damage) -> bool {
        if (!target) return true;

        // Inspect target components safely
        auto health = target->GetComponent<Caver::HealthComponent>();
        if (health && target->IsHero()) {
            std::cout << "[CombatMod] Hero attacked! Absorbing damage." << std::endl;
            *damage = 0.0f; // Negate damage
            return true;
        }

        // Apply double damage to monsters
        *damage *= 2.0f;
        return true;
    });

    // 3. Post-frame update hook
    Caver::Mod::Events::OnPostUpdate([](float dt) {
        // Execute per-frame logic safely
    });
}

// Optional teardown entry point
extern "C" void recaver_mod_shutdown() {
    std::cout << "[CombatMod] Shutting down." << std::endl;
}
```

---

### 2. Creating an Engine-Native Lua Vector GUI Button

Using ReCaver's Mod API 0.2.0, you can render procedural vector buttons over the game with automatic resolution scaling, haptics, click audio, and auto-cleanup:

```lua
-- mods/teleport_mod/init.lua

local btn = Button.New {
    id = "heal_button",
    text = "RESTORE HP",
    x = 0.85, y = 0.15,            -- Normalized screen coordinates (0.0 to 1.0)
    radius = 28,                    -- Rounded corner radius
    bgColor = { 0.1, 0.4, 0.1, 0.8 },
    borderColor = { 0.3, 1.0, 0.3, 1.0 },
    sound = "menu_select",
    onClick = function()
        -- Direct engine character binding
        local hero = Mini.Character.GetHero()
        if hero then
            Mini.Character.SetHealth(100)
            Mini.Log("Hero health fully restored!")
        end
    end
}
```

---

### 3. Type-Safe Hooking on Original Touch Foo 1.4.13 (`libswordigo.so`)

If you are developing a mod targeting the original Touch Foo Android binary using `GlossHookByName`:

```cpp
#include <caver/scene/GameSceneController.h>
#include <caver/component/HealthComponent.h>
#include <caver/component/CharControllerComponent.h>

// Function pointer for original trampoline
void (*orig_GSC_Update)(Caver::GameSceneController* self, float dt) = nullptr;

// Type-safe detour
void Hook_GSC_Update(Caver::GameSceneController* self, float dt) {
    // Call original routine
    orig_GSC_Update(self, dt);

    // Access engine members directly with compile-time type safety!
    if (self && self->m_hero) {
        if (self->m_healthComponent) {
            // No offset guessing! m_currentHealth is resolved accurately.
            self->m_healthComponent->m_currentHealth = self->m_healthComponent->m_maxHealth;
        }
    }
}
```

---

## Event Relay Reference (`Caver::Mod::Events`)

All engine-native event relays live in `<caver/mod/ModEvents.h>` under namespace `Caver::Mod::Events`:

| Relay Function | Callback Signature | Invocation Point |
|---|---|---|
| `OnPreUpdate` | `(float dt)` | Dispatched before world entities and physics step |
| `OnPostUpdate` | `(float dt)` | Dispatched after world entities and physics step |
| `OnPreRender` | `(RenderingContext* ctx)` | Dispatched before 3D world scene is drawn |
| `OnPostRender` | `(RenderingContext* ctx)` | Dispatched after 2D GUI and HUD passes complete |
| `OnSceneLoaded` | `(Scene* scene, const std::string& name)` | Dispatched when a new `.scene` file has finished loading |
| `OnSceneUnload` | `(Scene* scene)` | Dispatched immediately before the current scene is destroyed |
| `OnEntitySpawned` | `(SceneObject* obj)` | Dispatched when a new game object is created or activated |
| `OnEntityTakeDamage` | `(SceneObject* target, float* dmg) -> bool` | Dispatched on combat hits. Return false to cancel |
| `OnResolveAsset` | `(const std::string& path, void** data, size_t* size) -> bool` | VFS hook for runtime asset redirection/injection |

---

## Compilation Guide

### 1. Compiling for Linux Desktop (x86_64)

```bash
g++ -O2 -fPIC -shared -std=c++14 \
    -I/path/to/ReCaver-SDK/include \
    src/mod_main.cpp \
    -o libmy_mod.so
```

Because ReCaver binaries are linked with `-rdynamic -Wl,--export-dynamic`, you do not link against an import library; the OS dynamic loader resolves symbols from the host executable at runtime.

### 2. Compiling for Android (ARM64 `arm64-v8a`)

Using the Android NDK r27d / Clang:

```bash
$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android24-clang++ \
    -O2 -fPIC -shared -std=c++14 \
    -I/path/to/ReCaver-SDK/include \
    src/mod_main.cpp \
    -o libmy_mod.so
```

### 3. Compiling for Windows Desktop (x64)

Using MSVC or `clang-cl`:

```cmd
clang-cl /O2 /LD /std:c++14 /I/path/to/ReCaver-SDK/include src/mod_main.cpp /link /OUT:my_mod.dll
```

---

## Intellectual Property, Licensing & BYOA Compliance

- **Touch Foo Copyright**: Swordigo and the original CaverEngine game architecture, class definitions, virtual tables, and mechanics are the intellectual property of **Touch Foo**. All rights reserved.
- **Aevora Labs Copyright**: SDK organization, event relay interfaces (`Caver::Mod::Events`), vector GUI button headers, and multi-backend abstractions are Copyright © **Aevora Labs / Quantum Creeper**. All rights reserved.
- **License**: Provided under the **Caver Engine SDK License (CESL-SDK)**. Free for non-commercial modding, research, and community tool creation. See [`LICENSE`](LICENSE) for complete terms.
- **"Bring Your Own Assets" (BYOA) Policy**: This SDK contains **zero proprietary game assets** (no textures, audio, 3D meshes, or level files). To run mods or play Swordigo on either the original binary or ReCaver, players must own an authentic installation of **Swordigo 1.4.13**.
