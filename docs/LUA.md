# Lua in ReCaver 1.1

ReCaver's mod-enabled builds register Lua APIs on the game Lua state. Test
capabilities by checking whether a table and function exist before calling them.
Native C++ mods can observe state initialization through
Caver::Mod::Events::OnLuaStateInit. Do not save a state for use after its lifetime
or call it from an arbitrary worker thread. LuaJIT's Lua 5.1 compatibility and
legacy symbol aliases are not a guarantee that every stock mod or non-ReCaver
backend supports ReCaver-specific Lua extensions.

The Engine table in the qualified build exposes GetLuaBackend(), GetLuaVersion(),
IsLuaJIT(), IsJitActive() and SetJitEnabled(enabled). The latter is configuration-
and backend-dependent; check its result and do not change global settings in a
diagnostic. Input, GUI and Console are separate platform/policy-dependent mod
surfaces. The separate proposed native runLua / recaver_run_lua_v1 convenience
layer is not a shipping ReCaver 1.1 API.

A read-only mod entry example is in [examples/lua/engine-info](../examples/lua/engine-info).
