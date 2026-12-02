// Generic component reflection and newly recovered component field bindings
// for Caver::Mod. Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_MODLUACOMPONENTS_H
#define CAVER_MODLUACOMPONENTS_H

#include "ModSupport.h"

struct lua_State;

namespace Caver {
namespace Mod {

#if CAVER_MOD_ENABLED
// Installs the global `Components` reflection table, `obj:ListComponents()`,
// `obj:HasComponent(name)`, and bindings for newly recovered
// CharControllerComponent, EntityComponent, and PhysicsObjectComponent fields.
void RegisterComponentReflectionApis(lua_State* L);
#endif

} // namespace Mod
} // namespace Caver

#endif // CAVER_MODLUACOMPONENTS_H
