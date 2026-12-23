# Desktop skill emblem styles (pending hotfix)

The desktop active-power badge has a fixed HUD footprint and uses ordinary
premultiplied Caver GUI draws, including in Light's fixed-function renderer.
Power and trinket customization are independent.

Include `caver/gui/SkillEmblemStyle.h` in a native plugin built for a
compatible engine. On the engine/UI thread, register the internal skill
name, texture-library name and one animation family:

```cpp
using namespace Caver::SkillEmblems;
RegisterPowerVisual("my_spell", "ui_skill_my_spell", Animation::Travel);
RegisterTrinketAccent("my_trinket", Caver::Color{115, 205, 155, 255});
```

The power texture is loaded through the existing engine resource/atlas
library. The animation families are Pulse, Ember, Travel and Rift. Accent
RGB comes from the equipped skill trinket, not from the spell; no trinket
uses neutral gold. The engine copies registrations, and the plugin should
unregister its entries on unload using the matching Unregister functions.
Unregister restores the built-in defaults, or the conventional
`ui_skill_<name>` texture and Pulse for a custom power. A missing texture
is not drawn. The API is additive; there are no custom shader callbacks or
arbitrary renderer-state hooks. It does not exist in Original builds.

This is a source interface prepared for qualification, not a statement that
the already published 1.3 binaries export the new functions. Detect the
optional symbols before using them with older engines.

## Native chakra integration (pending BUG-004 follow-up)

Desktop Settings > Display > Skill indicator cycles Integrated (default),
Separate, Original and Hidden. The selection is stored per profile in
`skill_indicator.txt`. `CAVER_SKILL_INDICATOR=integrated|separate|original|hidden`
overrides the loaded initial preference for one launch; ordinary mobile and
Original-engine HUDs remain unchanged.

Integrated is the original interactive chakra button beneath its independent
mana bar, using the original normal/pressed atlas silhouette and a runtime
reconstructed interior with the decorative glyph replaced. Separate retains
the old standalone framed indicator. Original and Hidden both retain the
native selector and mana bar with no additional indicator; they are distinct
configuration values. If the native stock frame is unavailable or replaced by
a mod, Integrated safely falls back to Separate instead of overwriting foreign
artwork or disabling the selector.

The same registered power animation and trinket palette are used in both
indicator presentations. No mandatory custom shader; the same premultiplied
native texture/GUI path supports Light FFP, GL3 and Vulkan.

```cpp
using namespace Caver::SkillEmblems;
// Runtime override (engine/UI thread):
SetPresentation(Presentation::Integrated);
// Persistent preference writes return success/failure:
bool saved = SavePresentation(Presentation::Separate);
auto current = GetPresentation();
const char* label = PresentationName(current);
```

These are additive optional native symbols. No existing vtable or class
layout changed; the existing `RegisterPowerVisual` and
`RegisterTrinketAccent` interfaces are unchanged. As with the prior API,
detect availability before using it against already-published binaries.
