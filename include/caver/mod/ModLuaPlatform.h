// Caver::Mod Platform, LNI & Keyboard Lua API. Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_MODLUAPLATFORM_H
#define CAVER_MODLUAPLATFORM_H

#include "ModSupport.h"

struct lua_State;

namespace Caver {
namespace Mod {

#if CAVER_MOD_ENABLED
void RegisterPlatformAndKeyboardApis(lua_State* L);
#else
inline void RegisterPlatformAndKeyboardApis(lua_State*) {}
#endif

} // namespace Mod
} // namespace Caver

#endif // CAVER_MODLUAPLATFORM_H
