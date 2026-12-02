// Engine-level Lua backend abstraction and introspection (LuaJIT vs Lua 5.1.5).
// Credit: Quantum Creeper / Aevora Labs
#ifndef CAVER_SCRIPTING_LUAENGINE_H
#define CAVER_SCRIPTING_LUAENGINE_H

#if !defined(CAVER_ORIGINAL) && defined(CAVER_USE_LUAJIT) && CAVER_USE_LUAJIT
#define CAVER_HAS_LUAJIT 1
#else
#define CAVER_HAS_LUAJIT 0
#endif

#if defined(__cplusplus) && !defined(CAVER_ORIGINAL)
extern "C" {
#endif
#include "lua.h"
#include "lauxlib.h"
#include "lualib.h"
#if CAVER_HAS_LUAJIT
#include "luajit.h"
#endif
#if defined(__cplusplus) && !defined(CAVER_ORIGINAL)
}
#endif

namespace Caver {
namespace LuaEngine {

/// Returns true if the engine is compiled against LuaJIT rather than Lua 5.1.5.
inline constexpr bool IsLuaJIT() {
#if CAVER_HAS_LUAJIT
    return true;
#else
    return false;
#endif
}

/// Returns a short human-readable backend identifier ("LuaJIT" or "Lua 5.1.5").
inline constexpr const char* GetBackendName() {
#if CAVER_HAS_LUAJIT
    return "LuaJIT";
#else
    return "Lua 5.1.5";
#endif
}

/// Returns the full runtime version string reported by the active Lua headers.
inline const char* GetVersionString() {
#if CAVER_HAS_LUAJIT
    return LUAJIT_VERSION;
#else
    return LUA_RELEASE;
#endif
}

/// Returns the numeric version identifier (e.g. 20199 for LuaJIT 2.1, 501 for Lua 5.1.5).
inline constexpr int GetVersionNumber() {
#if CAVER_HAS_LUAJIT
    return LUAJIT_VERSION_NUM;
#else
    return LUA_VERSION_NUM;
#endif
}

/// Returns the copyright string for the active Lua backend.
inline const char* GetCopyright() {
#if CAVER_HAS_LUAJIT
    return LUAJIT_COPYRIGHT;
#else
    return LUA_COPYRIGHT;
#endif
}

/// Returns true if JIT compilation support is compiled into the active backend.
inline constexpr bool IsJitAvailable() {
    return IsLuaJIT();
}

/// Queries whether the JIT compiler is currently active on the given lua_State.
/// Safe to call when the jit library is not loaded or when running Lua 5.1.5.
inline bool IsJitActive(lua_State* L) {
#if CAVER_HAS_LUAJIT
    if (!L) {
        return false;
    }
    const int savedTop = lua_gettop(L);
    lua_getglobal(L, "jit");
    if (!lua_istable(L, -1)) {
        lua_settop(L, savedTop);
        return false;
    }
    lua_getfield(L, -1, "status");
    if (!lua_isfunction(L, -1)) {
        lua_settop(L, savedTop);
        return false;
    }
    if (lua_pcall(L, 0, 1, 0) != 0) {
        lua_settop(L, savedTop);
        return false;
    }
    const bool active = (lua_toboolean(L, -1) != 0);
    lua_settop(L, savedTop);
    return active;
#else
    (void)L;
    return false;
#endif
}

/// Enables or disables the JIT engine for the given lua_State.
/// Returns true if the mode change succeeded, or false on Lua 5.1.5 / invalid state.
inline bool SetJitEnabled(lua_State* L, bool enabled) {
#if CAVER_HAS_LUAJIT
    if (!L) {
        return false;
    }
    const int mode = LUAJIT_MODE_ENGINE | (enabled ? LUAJIT_MODE_ON : LUAJIT_MODE_OFF);
    return luaJIT_setmode(L, 0, mode) != 0;
#else
    (void)L;
    (void)enabled;
    return false;
#endif
}

/// Flushes all JIT-compiled machine code traces for the given lua_State.
/// Returns true if the flush succeeded, or false on Lua 5.1.5 / invalid state.
inline bool FlushJitCache(lua_State* L) {
#if CAVER_HAS_LUAJIT
    if (!L) {
        return false;
    }
    return luaJIT_setmode(L, 0, LUAJIT_MODE_ENGINE | LUAJIT_MODE_FLUSH) != 0;
#else
    (void)L;
    return false;
#endif
}

/// Enables or disables JIT compilation for a Lua function at stack index funcIndex.
/// When recursive is true, applies to all nested sub-functions as well.
inline bool SetFunctionJitEnabled(lua_State* L, int funcIndex, bool enabled, bool recursive = true) {
#if CAVER_HAS_LUAJIT
    if (!L) {
        return false;
    }
    const int target = recursive ? LUAJIT_MODE_ALLFUNC : LUAJIT_MODE_FUNC;
    const int flag = enabled ? LUAJIT_MODE_ON : LUAJIT_MODE_OFF;
    return luaJIT_setmode(L, funcIndex, target | flag) != 0;
#else
    (void)L;
    (void)funcIndex;
    (void)enabled;
    (void)recursive;
    return false;
#endif
}

} // namespace LuaEngine
} // namespace Caver

#endif // CAVER_SCRIPTING_LUAENGINE_H
