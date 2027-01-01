// NativeHook.h -- In-engine hooking, symbol resolution, and mod event bridge.
// Credit: Quantum Creeper / Aevora Labs.

#ifndef CAVER_NATIVEHOOK_H
#define CAVER_NATIVEHOOK_H

#include "ModSupport.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

#if defined(_WIN32)
    #define CAVER_MOD_API __declspec(dllexport)
#else
    #define CAVER_MOD_API __attribute__((visibility("default")))
#endif

namespace Caver {

class GameViewController;
class GameSceneController;
class Scene;
class SceneObject;
class GameState;
class PlayerProfile;
class RenderingContext;

namespace Mod {

struct NativeCombatContext {
    SceneObject* attacker;
    SceneObject* victim;
    float rawDamage;
    float finalDamage;
    bool cancelled;
};

class CAVER_MOD_API NativeHook {
public:
    // Engine State & Object Accessors
    static GameViewController* GetGameViewController();
    static GameSceneController* GetSceneController();
    static Scene* GetScene();
    static GameState* GetGameState();
    static PlayerProfile* GetPlayerProfile();

    // In-Engine VTable Swizzling / Hooking Utility
    // Allows native mods to hook any C++ virtual function without external assembly libraries.
    static bool HookVTable(void* instance, size_t slotIndex, void* hookFunc, void** outOrigFunc);

    // Platform-selected Native Function Hooking & Code Patching
    typedef void* HookHandle;
    static HookHandle HookFunction(void* target, void* detour, void** original);
    static HookHandle HookSymbol(const char* imageName, const char* symbolName, void* detour, void** original);
    static bool HasEnabledHook(void* target);
    static bool Unhook(void* target);
    static bool UnhookHandle(HookHandle handle);
    static bool SetHookEnabled(HookHandle handle, bool enabled);
    static bool CodePatch(void* address, const uint8_t* bytes, uint32_t size);
    static void* ResolveSymbol(const char* imageName, const char* symbolName);
    static const char* GetInfo();
    static void UnhookAll();
    static bool TryUnhookAll();

    // High-Level Native Event Registration
    static void RegisterDamageInterceptor(std::function<void(NativeCombatContext* ctx)> interceptor);
    static void RegisterPreUpdateHook(std::function<void(float dt)> hook);
    static void RegisterPostUpdateHook(std::function<void(float dt)> hook);
    static void RegisterSceneLoadedHook(std::function<void(Scene* scene, const std::string& name)> hook);
    static void RegisterRenderHook(std::function<void(RenderingContext* ctx)> hook);

    // C-String & Localization Override (replaces legacy memory scanning)
    static void OverrideCString(const std::string& original, const std::string& replacement);
    static const char* TranslateCString(const char* original);

    // Internal Engine Dispatchers
    static void DispatchDamage(NativeCombatContext* ctx);
    static void DispatchPreUpdate(float dt);
    static void DispatchPostUpdate(float dt);
    static void DispatchSceneLoaded(Scene* scene, const std::string& name);
    static void DispatchRender(RenderingContext* ctx);
};

} // namespace Mod
} // namespace Caver

#endif // CAVER_NATIVEHOOK_H
