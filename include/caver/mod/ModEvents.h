// ReCaver Mod Events & Native Interceptor Dispatcher.
// Credit: Quantum Creeper / Aevora Labs.
// Provides first-class event hooks without external assembly hooking libraries.

#ifndef CAVER_MODEVENTS_H
#define CAVER_MODEVENTS_H

#include "ModSupport.h"

#include <string>
#include <vector>
#include <functional>
#include <cstddef>
#include <stdint.h>

struct lua_State;

namespace Caver {

class Scene;
class SceneObject;
class RenderingContext;

namespace Mod {
namespace Events {

#if !CAVER_MOD_ENABLED

inline void OnPreUpdate(std::function<void(float dt)>) {}
inline void OnPostUpdate(std::function<void(float dt)>) {}
inline void OnPreRender(std::function<void(RenderingContext* context)>) {}
inline void OnPostRender(std::function<void(RenderingContext* context)>) {}
inline void OnSceneLoaded(std::function<void(Scene* scene, const std::string& name)>) {}
inline void OnSceneUnload(std::function<void(Scene* scene)>) {}
inline void OnEntitySpawned(std::function<void(SceneObject* object)>) {}
inline void OnEntityTakeDamage(std::function<bool(SceneObject* target, float* damage)>) {}
inline void OnEntityTakeDamageWithSource(std::function<bool(SceneObject* attacker, SceneObject* target, float* damage)>) {}
inline void OnHeroSwing(std::function<void(SceneObject* hero, int comboIndex, int facing)>) {}
inline void OnHeroCastSkill(std::function<void(SceneObject* hero, const std::string& spellName, int facing)>) {}
inline void OnResolveAsset(std::function<bool(const std::string& virtualPath, void** outBytes, size_t* outSize)>) {}
inline void OnResolveArmorModel(std::function<std::string(const std::string& armorItemName)>) {}
inline void OnLuaStateInit(std::function<void(lua_State* L)>) {}
inline void OnWorld3DModeChanged(std::function<void(Scene* scene, bool enabled)>) {}
inline void ClearAllListeners() {}

inline void DispatchPreUpdate(float) {}
inline void DispatchPostUpdate(float) {}
inline void DispatchPreRender(RenderingContext*) {}
inline void DispatchPostRender(RenderingContext*) {}
inline void DispatchSceneLoaded(Scene*, const std::string&) {}
inline void DispatchSceneUnload(Scene*) {}
inline void DispatchEntitySpawned(SceneObject*) {}
inline bool DispatchEntityTakeDamage(SceneObject*, float*) { return false; }
inline bool DispatchEntityTakeDamageWithSource(SceneObject*, SceneObject*, float*) { return true; }
inline void DispatchHeroSwing(SceneObject*, int, int) {}
inline void DispatchHeroCastSkill(SceneObject*, const std::string&, int) {}
inline bool DispatchResolveAsset(const std::string&, void**, size_t*) { return false; }
inline bool HasResolveAssetListeners() { return false; }
inline std::string DispatchResolveArmorModel(const std::string&) { return ""; }
inline void DispatchLuaStateInit(lua_State*) {}
inline void DispatchWorld3DModeChanged(Scene*, bool) {}

#else

// Game-thread only. A revoked callback is skipped even in a dispatch
// already in progress. Unload only after returning from the callback.
extern "C" {
typedef void (*ModUpdateCallback)(void*, float);
uint64_t recaver_subscribe_post_update(ModUpdateCallback callback, void* context);
bool recaver_unsubscribe(uint64_t token);
}

// Public Modder Subscription APIs
void OnPreUpdate(std::function<void(float dt)> callback);
void OnPostUpdate(std::function<void(float dt)> callback);
void OnPreRender(std::function<void(RenderingContext* context)> callback);
void OnPostRender(std::function<void(RenderingContext* context)> callback);
void OnSceneLoaded(std::function<void(Scene* scene, const std::string& name)> callback);
void OnSceneUnload(std::function<void(Scene* scene)> callback);
void OnEntitySpawned(std::function<void(SceneObject* object)> callback);
void OnEntityTakeDamage(std::function<bool(SceneObject* target, float* damage)> callback);
void OnEntityTakeDamageWithSource(std::function<bool(SceneObject* attacker, SceneObject* target, float* damage)> callback);
void OnHeroSwing(std::function<void(SceneObject* hero, int comboIndex, int facing)> callback);
void OnHeroCastSkill(std::function<void(SceneObject* hero, const std::string& spellName, int facing)> callback);
void OnResolveAsset(std::function<bool(const std::string& virtualPath, void** outBytes, size_t* outSize)> callback);
void OnResolveArmorModel(std::function<std::string(const std::string& armorItemName)> callback);
void OnLuaStateInit(std::function<void(lua_State* L)> callback);
void OnWorld3DModeChanged(std::function<void(Scene* scene, bool enabled)> callback);

void ClearAllListeners();

// Internal Engine Dispatchers
void DispatchPreUpdate(float dt);
void DispatchPostUpdate(float dt);
void DispatchPreRender(RenderingContext* context);
void DispatchPostRender(RenderingContext* context);
void DispatchSceneLoaded(Scene* scene, const std::string& name);
void DispatchSceneUnload(Scene* scene);
void DispatchEntitySpawned(SceneObject* object);
bool DispatchEntityTakeDamage(SceneObject* target, float* damage);
bool DispatchEntityTakeDamageWithSource(SceneObject* attacker, SceneObject* target, float* damage);
void DispatchHeroSwing(SceneObject* hero, int comboIndex, int facing);
void DispatchHeroCastSkill(SceneObject* hero, const std::string& spellName, int facing);
bool DispatchResolveAsset(const std::string& path, void** outBytes, size_t* outSize);
// Internal prefetch eligibility query; does not invoke any callbacks.
bool HasResolveAssetListeners();
std::string DispatchResolveArmorModel(const std::string& armorItemName);
void DispatchLuaStateInit(lua_State* L);
void DispatchWorld3DModeChanged(Scene* scene, bool enabled);

#endif // CAVER_MOD_ENABLED

} // namespace Events
} // namespace Mod
} // namespace Caver

#endif // CAVER_MODEVENTS_H
