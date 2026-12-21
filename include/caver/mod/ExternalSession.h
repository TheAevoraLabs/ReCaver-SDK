// Opt-in native mod bridge. Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_EXTERNAL_SESSION_H
#define CAVER_EXTERNAL_SESSION_H

#include "ModSupport.h"
#include "NativeHook.h"

#if CAVER_MOD_ENABLED
#include <cstdint>
#include <boost/shared_ptr.hpp>

namespace Caver {
class MainMenuViewController;
class GameViewController;
class PlayerProfile;
class SceneObject;
class Scene;

namespace Mod {

// All calls (including install/remove) happen on the game thread. The plugin
// owns context and must unregister before its shared library is unloaded.
struct ExternalSessionV1 {
    uint32_t size;
    void* context;
    void (*menuFrame)(void*, MainMenuViewController*);
    bool (*allowPickup)(void*, SceneObject* carrier, SceneObject* object);
    // true means the provider consumed the cast: do not run the local spell.
    bool (*handleSpell)(void*, SceneObject* caster, const char* templateName);
    bool (*allowLocalBreak)(void*, SceneObject* object);
    bool (*allowGameInput)(void*);
    bool (*handleCoin)(void*, SceneObject* collector, SceneObject* coin);
    // Optional. The native host simulates these; local authored monsters
    // become inert identity placeholders rather than executing death Lua.
    bool (*suppressLocalMonster)(void*, Scene*);
    // Optional on external profiles only. True means the room provider
    // owns this portal intent; wait for its approved transition.
    bool (*handlePortal)(void*, SceneObject* portal);
    // Suppress solo fall damage/fade only where the room owns fall recovery.
    bool (*ownsFallRecovery)(void*, Scene*);
    // Optional input interception for this provider only. Return true to consume.
    bool (*gameButton)(void*, int button, bool down);
};

CAVER_MOD_API bool InstallExternalSession(const ExternalSessionV1*);
CAVER_MOD_API void RemoveExternalSession(void* context);
struct ExternalAvatarStatsV1 {
    // A negative value leaves the normal profile template default.
    int vitality, attack, magic, level;
};
CAVER_MOD_API bool BeginExternalSession(MainMenuViewController&, const char* scene,
                                      const char* displayName, const ExternalAvatarStatsV1* stats);

// Register a packaged initial scene for an external game. Only changes the
// default menu boot; an explicit scene supplied by the host takes precedence.
CAVER_MOD_API bool SetExternalStartupScene(void* context, const char* scene, const char* title);
boost::shared_ptr<GameViewController> CreateExternalStartupController();
bool DispatchExternalGameButton(int button, bool down);

bool DispatchExternalMenu(MainMenuViewController*);
bool AllowExternalPickup(SceneObject*, SceneObject*);
bool IsExternalProfile(const PlayerProfile*);
bool HasExternalSession();
bool HandleExternalSpell(SceneObject*, const char* templateName);
bool AllowExternalLocalBreak(SceneObject*);
bool AllowExternalGameInput();
bool HandleExternalCoin(SceneObject* collector, SceneObject* coin);
bool SuppressExternalLocalMonster(Scene*);
bool HandleExternalPortal(SceneObject*);
bool ExternalOwnsFallRecovery(Scene*);
}
}
#endif
#endif
