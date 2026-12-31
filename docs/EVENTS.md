# Engine Events & Runtime Support (`ModEvents` & `ModSupport`)

When compiling a C++ event consumer, define `CAVER_MOD_SUPPORT=1` and leave
`CAVER_ORIGINAL` undefined, or the header intentionally substitutes no-op
event functions. Use the matching engine SDK/C++ runtime.

When targeting **ReCaver Native**, prefer `Caver::Mod::Events` (`<caver/mod/ModEvents.h>`) over raw function detours whenever a high-level event exists.

---

## 1. Frame & Render Loop

| Event | Signature | Notes |
|---|---|---|
| `OnPreUpdate` | `void(float deltaTime)` | Runs before scene/gameplay tick |
| `OnPostUpdate` | `void(float deltaTime)` | Runs after scene/gameplay tick |
| `OnPreRender` | `void(Caver::RenderingContext* ctx)` | Runs before scene draw |
| `OnPostRender` | `void(Caver::RenderingContext* ctx)` | Runs after scene draw (HUD / overlay pass) |
| `OnWorld3DModeChanged` | `void(bool enabled)` | Fired when 3D world mode toggles |

---

## 2. Scene, Entity & Combat Lifecycle

| Event | Signature | Return / Behavior |
|---|---|---|
| `OnSceneLoaded` | `void(Caver::Scene* scene, const std::string& name)` | Fired when active scene changes |
| `OnSceneUnload` | `void(Caver::Scene* scene)` | Fired before scene teardown |
| `OnEntitySpawned` | `void(Caver::SceneObject* obj)` | Fired when an entity enters the scene |
| `OnEntityTakeDamage` | `bool(Caver::SceneObject* target, float* damage)` | Return `false` to cancel damage; mutate `*damage` to scale |
| `OnEntityTakeDamageWithSource` | `bool(Caver::SceneObject* attacker, Caver::SceneObject* target, float* damage)` | Same as above with attacker pointer |
| `OnHeroSwing` | `void(Caver::SceneObject* hero, int comboIndex, int facing)` | Fired on hero melee swing |
| `OnHeroCastSkill` | `void(Caver::SceneObject* hero, const std::string& skillName, int facing)` | Fired when hero casts a spell/skill |

---

## 3. Asset, Armor & Lua Integration

| Event | Signature | Notes |
|---|---|---|
| `OnResolveAsset` | `bool(const std::string& virtualPath, void** outBytes, size_t* outSize)` | Return true with the replacement byte buffer and size; follow the matching host allocation/ownership contract |
| `OnResolveArmorModel` | `std::string(const std::string& armorItemName)` | Return model name override for equipped armor |
| `OnLuaStateInit` | `void(lua_State* L)` | Register custom C/C++ Lua globals/modules |

---

## 4. Runtime & Cinematic Helpers (`<caver/mod/ModSupport.h>`)

- `Caver::Mod::SetTimeScale(float scale)` / `GetTimeScale()` — slow-motion or fast-forward gameplay time scale
- `Caver::Mod::SetCinematicCamera(bool active, float focusX, float focusY, float focusZ, float zoomScale, float shakeIntensity)` — focus zoom and camera shake
- `Caver::Mod::isLauncher()` / `Caver::Mod::isRuby()` — detect host runtime mode
- `Caver::Mod::ResolveVFSPath(...)` / `RedirectSavePath(...)` — virtual filesystem path helpers
