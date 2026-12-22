# Lua in ReCaver 1.1 and 1.2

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


## Additive ReCaver 1.2 runtime scenery

The 1.2 header snapshot includes runtime ground, liquid and kinematic
platform extensions. Availability is checked by function/capability, not a
hard-coded engine number. These facilities are ReCaver-specific, not part of
the original Swordigo binary or Swordfare Legacy API.

- `Ground.RegisterStripTemplate(name, spec)` accepts a strictly increasing
  XY profile, surface/front materials and optional tangents. The additive
  `capLeft` and `capRight` fields request visual cross-sections at real exposed
  ends without changing the walking contour. Keep them false at ordinary joins.
- `Ground.Spawn(name, x, y[, z])` returns a scene-owned object or nil/error;
  `Ground.Retire(object)` requests ordinary deferred removal.
- `Ground.SetMaterialBlend(object, enabled[, width])` and
  `Ground.LinkMaterialBlend(object, leftOrNil, rightOrNil)` independently link
  neighboring terrain materials. For hard contacts omit the link on both
  touching sides. The blending path is renderer-dependent.
- `Ground.SpawnLiquid({x, y, width, depth, texture, ...})` creates an animated
  rear/front liquid visual, not a solid collider or an automatic gameplay
  hazard. Optional `z`, `backZ`, `frontZ`, `period`, `waveAmplitude`,
  `frontColor` and `surfaceColor` control its presentation.
  `Ground.RetireLiquid(object)` releases it through the scene lifecycle.
- `World3D.AttachMovingPlatform` and `World3D.SetPlatformActive` support
  runtime scene-owned kinematic platforms. Test for these functions before
  using moving terrain on an older host.

Prefer the native scene lifecycle over retaining pointers across scene
unload. Incomplete worlds can fall back to a simpler offline layout; a
deterministic multiplayer course requires the same world-generation and
gameplay capabilities on all participants.
