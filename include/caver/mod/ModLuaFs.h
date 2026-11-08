// Caver::Mod File System & Overlay Stubs API. Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_MODLUAFS_H
#define CAVER_MODLUAFS_H

struct lua_State;

namespace Caver {
namespace Mod {

void RegisterFsApi(lua_State* L);
void RegisterOverlayStubs(lua_State* L);

} // namespace Mod
} // namespace Caver

#endif
