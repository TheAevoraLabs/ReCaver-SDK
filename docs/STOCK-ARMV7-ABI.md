# Stock Swordigo 1.4.13 / Android ABI audit

The SDK defaults to the native ReCaver declaration. A matching symbol name or
an ARM target does not establish binary layout compatibility with a stock
Caver build. Use the exact host build, compatible compiler and C++ runtime
and, for field access, verified layout evidence. Do not load stock-mode C++
modules as native ReCaver modules just because they resolve the same symbols.

## Corrected Texture declaration (stock-only opt-in)

ReMedia RC6P identified an extra word after `Texture::m_state` in the
recovered header when compiling for the original 32-bit Caver runtime.
The word is **present in ReCaver 1.4 ARMv7** and must not be removed globally.
The public SDK now offers `CAVER_SDK_STOCK_1413_ARMV7_TEXTURE_LAYOUT` only
in an **independent** Android ARMv7 build compiled with `CAVER_ORIGINAL`
(without `CAVER_MOD_SUPPORT` or `CAVER_EXPT`). Keep it undefined for
every ReCaver build and every other architecture. Do not mix two class
definitions in distinct translation units in the same library. This flag
corrects the Texture prefix only; it is not a flag for complete stock ABI parity.

| Field | Stock 1.4.13 ARMv7 | ReCaver 1.4 ARMv7 SDK default | Original ARM64 |
|---|---:|---:|---:|
| state | 28 | 28 | 56 |
| GL texture name | 44 | 48 | 88 |
| scale | 96 | 100 | 140 |
| parent | 100 | 104 | 144 |

The original ARM binaries identify as GNU build IDs
`8825137eb66a6bd9a6a6c3c088b17ca8876fbc95` (ARMv7) and
`e873fdc863ac0e1f90db78fcc385f1168893a443` (ARM64). ReMedia's static
qualification independently found the +48 GL-name field in the official
ReLaunch 1.4 ARMv7 build 4763 (GNU build ID
`63de165eb5d80314426868373afbe255bdc0ebcc`).
The other ReCaver ARMv7 entries above are compiled SDK declaration checks,
not new disassembly claims. The stock GL name, scale and parent anchors
were rechecked in original `Texture::Unload` and
`Texture::LoadFromParentTexture` on both ABIs. For context, see
[ReMedia RC6P qualification](https://github.com/TheAevoraLabs/ReMedia/blob/1a0b6cf81667e1eb90b13b89632ca134cb941f9c/docs/QUALIFICATION.md).

## Other original ARMv7 findings

ReF3 0.1.2 recorded stock-only layout differences on its actual reference
ELFs. The following are useful qualification anchors, **not** newly
supported public read/write offsets or a claim that all adjacent fields
match. ReF3 used read-only, independently checked prefixes rather than
modifying the engine headers. Its original ARM64 and ARMv7 binary build
IDs match the two listed above.

| Original stock anchor | ARMv7 | ARM64 |
|---|---:|---:|
| GameSceneView controller | 204 | 256 |
| GameSceneController game state | 4 | 8 |
| GameSceneController scene | 16 | 32 |
| GameSceneController camera | 28 | 56 |
| GameSceneController hero | 164 | 216 |
| GameSceneController hero controller | 168 | 224 |
| GameSceneController hero entity | 172 | 232 |
| SceneObject position | 72 | 128 |
| EntityComponent physics state | 60 | 112 |
| PhysicsObjectState enabled | 104 | 116 |
| CharControllerComponent jumping | 320 | 580 |
| CharControllerComponent falling | 336 | 596 |

Do not substitute these stock offsets for ReCaver native declarations.
Stock ARMv7 EntityComponent's +60 physics field differs from the modern
SDK's +64. Other classes also require independently verified layout and
return conventions. In particular, use the actual non-trivial Caver
`Rectangle` declaration when calling a function returning it; a plain
four-float aggregate is not the same ABI.

Two `CAVER_ORIGINAL` compile-time checks were also ARM64-only by mistake:
`sizeof(EntityClass)` required 64 rather than 40, and
`sizeof(GameViewController)` required 352 rather than 180. The current SDK
declarations actually compile to the 32-bit values with NDK libc++. Both
asserts now select their target-specific value without changing any fields
or virtual methods. These are declaration checks, not independent stock
allocation-size evidence.

## Repeatable compile-only checks

Provide the intended NDK (r27d used for this pass) and the matching engine
Boost headers (not the host's arbitrary C++ runtime). On Linux:

```sh
ANDROID_NDK_HOME=/path/to/android-ndk-r27d \
BOOST_INCLUDE_DIR=/path/to/CaverEngine/thirdparty/boost \
bash tests/check_android_abi.sh
```

The test covers both target header configurations and intentionally refuses
the stock Texture flag on nonstock and non-ARMv7 targets. It does not launch
a game, test hooks, or qualify physical hardware.

## Cross-check against archived Kiwi source

The July 9 SwKiwi archive and the separate launcher upstream source archive
were inspected as user-provided source references. Only C/C++ headers and
implementations were read; neither archive was built or executed. Their SHA256
identities are:

- SwKiwi-Jul9-BeforeDeleteRepo.tar.xz:
  `7928f9ae2665b03a429362e28b26aee401f3e96af9766ede597cc1e094b57ba7`.
- launcher-main.zip:
  `a7909e70a0fb9e07839ae95146aea380d961a0da5765767eaa30da674296ca4b`.

NDK r27d layout dumps compared the launcher's recovered C declarations with
the C++ SDK declared layouts on both ABIs. The archives are useful independent
leads, not a replacement for binary evidence: some fields are misnamed,
some declarations intentionally omit tails, and some are simply wrong.

### Confirmed, independently selectable stock core correction

Define `CAVER_SDK_STOCK_1413_ARMV7_CORE_LAYOUT` only for a standalone
`CAVER_ORIGINAL` Android ARMv7 build to correct the two fully identified
prefix discrepancies below. This is separate from the Texture option;
enable both consistently across the entire stock module if needed.

| Member | Original stock ARMv7 | Native SDK ARMv7 | Original/SDK ARM64 |
|--|--:|--:|--:|
| BindingValue payload | 4 | 8 | 8 |
| BindingValue description | 12 | 16 | 24 |
| CameraController camera shared_ptr | 84 | 88 | 88 |
| CameraController follow object | 92 | 96 | 104 |
| CameraController follow shape | 96 | 100 | 112 |

Binary anchors: ARMv7 `BindingValue::BindingValue(type,shared_ptr)` at
0x28e0bc stores tag with postincrement and constructs the payload at +4;
0x28e0cc stores the null description at +12. Its destructor at 0x28d9e4
releases count fields at +16 then +8. `CameraController::CameraController`
at 0x36e7e2 forms the shared_ptr at +84; its exception cleanup and
`StopFollowing` at 0x36ed18 independently address +92 and +96.
The original stock flags do not change the native default.

### Other audited classes, deliberately not blindly rewritten

| Type | Assessment |
|--|--|
| Camera | All 12 exposed field anchors match both declared ABIs. |
| GameViewController | Profile, game-state, scene-controller and scene-view anchors and declared size match both. |
| GameSceneController | ARM64 major anchors match; ARMv7 stock hero +164 vs declared SDK +168. Archive's ARMv7 Scene +12 is itself wrong (ReF3 +16). |
| SceneObject | Archive versions disagree, and ARMv7 stock position +72, parent +24 and hidden +188 differ from native SDK +76, +28, +192. Direct `setPosition` 0x297d54 and `isHidden` 0x29c460 verify the stock fields. ARM64 archive's LocalAABB and hidden are not supported by SDK layout. |
| CharControllerComponent | Early movement anchors match both; ARMv7 stock casting flag +452 and skill pointer +456 (direct `CancelCasting` 0x2ada3c) differ from SDK +468/+472; ARM64 casting matches. Use methods or a separately qualified stock shim. |
| EntityComponent / PhysicsObjectState | Earlier ReF3 evidence confirms ARMv7 differences; archive comments include uncertain semantics (e.g. maxSpeed vs gravity). Not safe to widen stock field access from those names. |
| RenderingContext | Original `SetAlpha` reads and writes +76 on ARMv7 (0x38548c), +100 on ARM64 (0x5155d8), matching SDK. Archive's ARM64 +116 is wrong. Avoid copying its raw renderer state. |
| CharacterState / GameState | Archived C layouts disagree substantially; not full verified replacements. |
| Component | SceneObject owner matches both; archived label and class size disagree. |
| CaverShell | Main window, navigation and suspended anchors match both declared ABIs; prefix and size are not complete. |
| Program | ARM64 declaration matches archive's three storage regions; ARMv7 archive size comment is inconsistent with actual C size. |
| ProgramState / PlayerProfile / TextureLibrary | Partial, differing layouts; do not substitute. |
| AchievementsManager | Archive exposes an incomplete tree anchor only, not a full class. |
| Binding | Early SwKiwi's definition is distinct from the later launcher archive; neither is an independently established C++ ABI substitute. |

Use typed public methods where available, including real C++ value return
conventions. Preserve the engine's native ABI and avoid copying manually
padded C structs from arbitrary old mods into the native SDK. This audit
provides evidence-based stock exceptions, not global stock ABI compatibility.

## Combat layout (1.5-dev.2, opt-in)

For a vanilla Swordigo 1.4.13 ARMv7 mod compiled independently of ReCaver,
define `CAVER_SDK_STOCK_1413_ARMV7_COMBAT_LAYOUT` together with
`CAVER_ORIGINAL`, without `CAVER_MOD_SUPPORT` or `CAVER_EXPT`.
The verified stock HealthComponent and DamageComponent allocations are
132 bytes (0x84), and the DamageImpact vector uses a 52-byte element stride.
The published native ReCaver ARMv7 ABI is 136, 136 and 56 respectively.
All documented fields before the tail padding match the examined stock
offsets; only the three recovered combat layouts are covered. The mode
does not imply whole-engine stock compatibility. ARM64 and default
ReCaver headers are unchanged in storage and sizes. Never mix layouts in
one plugin or enable this stock flag when targeting ReCaver.

Use the new named inline health/damage accessors rather than treating the
legacy armor count slots as float values. The legacy field names remain
available for existing source. The new OverlayButton::SetFlashing method
requires an engine exporting that method; the existing FlashOnce symbol
continues to work.

For development after Dev7 see [Android ARMv7 scene layout revision 2](SCENE-ABI-V2.md).

The core option also selects the Android ARMv7 stock GameSceneController
allocation (268 bytes). The hero pointer is at 164 and the target pointer
at 248. The native declaration remains 276 bytes. Use the same options
for every translation unit. The scene object row above describes the Dev7
native baseline before [revision 2](SCENE-ABI-V2.md).
