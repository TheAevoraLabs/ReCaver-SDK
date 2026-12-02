// Caver::Mod Skeleton & Character Animation Lua API. Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_MODLUASKELETON_H
#define CAVER_MODLUASKELETON_H

#include "ModSupport.h"

struct lua_State;

namespace Caver {
namespace Mod {

#if CAVER_MOD_ENABLED
void RegisterSkeletonAndAnimApis(lua_State* L);
#else
inline void RegisterSkeletonAndAnimApis(lua_State*) {}
#endif

} // namespace Mod
} // namespace Caver

#endif
