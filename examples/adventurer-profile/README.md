# Adventurer Profile example (ReCaver 1.5 Dev7)
Use the same native SDK/toolchain as other ReCaver mods. This is an optional
plugin, not a requirement for the engine profile. Register on the engine thread
during managed `recaver_mod_init` (legacy `mod_init` also supported by the loader).
Callbacks must not throw or block, mutate the active save, or retain borrowed text.
The engine copies action IDs, labels and icon names; keep userdata and returned
provider strings valid during the callback. Managed owner removal clears registration.
Use `SetHiroObject` with an actual live SceneObject from the scene, or reset to stock.
The nomination affects portrait presentation only. Use `RefreshHiroProfileView`
after in-place appearance changes that do not change model/texture identity.
`SetPortraitTexture` accepts a valid engine Texture, not a GL integer.
`SetPortraitEnabled(false)` disables the portrait; `UseOriginalPauseMenu(true)`
requires owner-scoped original layout. Register up to 64 actions across all mods;
the first two visible extension slots are layout-managed, with More for overflow.
The C API uses versioned fixed-size descriptors; compile each platform separately.
