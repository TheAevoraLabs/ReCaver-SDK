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

## Collision layout revision 2

Clean-rebuild native code that uses shapes, shape components or their
subclasses. On Android ARMv7 check the separate exported zero-argument
function `recaver_armv7_collision_layout_v2` before typed access. It must
return the unsigned value `kCollisionLayoutV2` (0x01440038). A missing
symbol or different value means this layout cannot be used. Scene and
collision layout checks cover different types.

| Type | ARMv7 previous | ARMv7 now | ARM64 |
|---|---:|---:|---:|
| CollisionShape | 60 | 56 | 72 |
| CollisionShapeComponent | 348 | 324 | 504 |
| BoneControlledCollisionShapeComponent | 384 | 356 | 568 |

CollisionShapeComponent derives from ShapeComponent. Use gridEntry() for
the embedded grid entry. Its borrowed owner is opaque because a grid can
index scene objects or collision shapes. The contact highlight and active
collision set flags are independent. Keep the engine and headers paired.

The ARMv7 MonsterDeathControllerComponent now occupies 124 bytes
(previously 128). ARM64 remains 192. Rebuild subclasses and allocators.
Before using the ARMv7 type resolve `recaver_armv7_monster_death_size`
and require its unsigned result to equal sizeof(MonsterDeathControllerComponent).
KillMonster and SliceMonster take the victim. The controller retains it.
