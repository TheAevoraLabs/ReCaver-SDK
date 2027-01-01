# Android ARMv7 scene layout revision 2 (development)

Rebuild every module that dereferences, allocates, embeds or subclasses
SceneObject or ObjectTemplate. Clean old object files and header caches.
Keep previous module binaries paired with their original engine builds.

| Android ARMv7 | Dev7 | Revision 2 |
|---|---:|---:|
| SceneObject size | 232 | 228 |
| Scene pointer | 20 | 16 |
| Parent pointer | 28 | 24 |
| Template pointer | 44 | 40 |
| Position | 76 | 72 |
| Component vector | 156 | 152 |
| Hidden | 192 | 188 |
| ObjectTemplate size | 244 | 236 |

On Android ARMv7 resolve the C symbol `recaver_armv7_scene_layout_v2`
from the engine before installing hooks or accessing scene memory. Its
signature is `unsigned (*)(void)`. Require a non-null function returning
`Caver::kSceneObjectLayoutV2` (0x00E40098). This checks the scene revision
only. Keep the usual host, runtime, vtable and symbol checks. A module that
cannot verify the layout must decline typed access. Never weaken an older
consumer's layout checks to make it load. Requalify it on the new host.

On all targets replace Component::m_field36 with m_parentComponentIdentifier
and Component::m_flag48 with m_fromTemplate. These member renames preserve
binary layout. Use ObjectTemplate::m_staticModelCollision only on ReCaver.
Android ARM64, desktop layouts and opaque handle APIs retain their contracts.
No global stock compatibility is implied.

## Contact callbacks

Include `caver/scene/CollisionMessage.h`. For messages 7 and 9 read
`CollisionMessageData::first`, `second` and `info`. The old flattened
velocity members are now `info.m_velocity` and `info.m_otherVelocity`.
For message 21 read `GroundContact::source` and `info.m_normal`.
A 3D body can supply a wall contact without a second shape. All payload
pointers are borrowed for the callback. Copy report values before returning.
Rebuild typed clients for the source changes, including the character's
retained `m_lastContactShape` in place of `m_field640`. Payload sizes
and pointer widths are unchanged.
