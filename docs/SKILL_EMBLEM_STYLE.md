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
