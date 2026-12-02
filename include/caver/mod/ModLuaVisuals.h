// Caver::Mod Camera & Visuals Lua API. Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_MODLUAVISUALS_H
#define CAVER_MODLUAVISUALS_H

#include "ModSupport.h"

struct lua_State;

namespace Caver {
namespace Mod {

#if CAVER_MOD_ENABLED
void RegisterVisualAndCameraApis(lua_State* L);
#endif

} // namespace Mod
} // namespace Caver

#endif
