#ifndef CAVER_EXTERNAL_WORLD_OBJECT_H
#define CAVER_EXTERNAL_WORLD_OBJECT_H
#include "ModSupport.h"
#include "NativeHook.h"

#if CAVER_MOD_ENABLED
namespace Caver {
class SceneObject;
namespace Mod {
// Optional game-thread consumer of the stock Use target. The provider owns
// context and must remove its callback before unloading its code.
using ExternalWorldUse = bool (*)(void*, SceneObject* user, SceneObject* target);
using ExternalPressureOwnership = bool (*)(void*, const SceneObject*);
CAVER_MOD_API bool InstallExternalWorldUse(void* context, ExternalWorldUse,
                                            ExternalPressureOwnership pressure = nullptr);
CAVER_MOD_API void RemoveExternalWorldUse(void* context);
bool OwnsExternalPressure(const SceneObject*);
}
}
#endif
#endif
