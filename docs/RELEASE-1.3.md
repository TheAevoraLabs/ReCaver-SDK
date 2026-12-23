# ReCaver 1.3 SDK baseline

This SDK snapshot follows CaverEngine `3e61367ed553f72673b4303cafe87878ddb6c58e`
(ReCaver 1.3, release build 35; Swordigo 1.4.13 remains the parity baseline).
The binary package release notes establish the exact source revision, build
identity, checksum and qualification for each distributed platform.

- Official downloads: [ReCaver-SDK releases](https://github.com/TheAevoraLabs/ReCaver-SDK/releases).
- The launcher remains the independent
  [Waygate 0.2.1 release](https://github.com/TheAevoraLabs/ReCaver-SDK/releases/tag/recaver-1.2-waygate-0.2.1).
  Do not infer engine compatibility from the launcher version.
- Native runtime selection and RCS use capability negotiation and exact
  symbol identities. See [Windows ABI and RCS](WINDOWS-ABI.md) and the
  [1.2 native compatibility contract](NATIVE_COMPATIBILITY_1.2.md).
- The Android in-place updater uses the existing `in.aevora.launcher`
  application identity, both ARM architectures and minimum Android API 21.
  APK versionCode is a separate monotonic release identifier.

## Engine header changes since 1.2

The 1.3 consolidation includes fixed-tick animation presentation, typed
mesh streams, skinning and blend corrections, ILP32 layout safety,
renderer resource lifetime fixes, and bounded attribute and typed light
handling. The optional scene observation and replay service is engine
infrastructure; no ReTrace mod is included with the SDK.

Native module authors should rebuild using the matching platform toolchain
and this SDK, not use hard-coded ARM64 offsets or infer ABI compatibility
from equivalent names. Notable source/layout changes:

- `FontText` embeds the real `Sprite`. The ILP32 assertions for
  `SceneGridLayer`, `TargetFrame`, `ExperienceBar` and `ItemOverlay`
  reflect the corrected 264, 612, 796 and 556 byte records.
  The LP64 assertions remain unchanged.
- `CollisionMessageData` has typed position/validity fields. Use names
  rather than pointer-width-dependent offsets.
- `GameEvent` adds a shared-pointer send overload and typed target record.
  Preserve concrete ownership when sending derived events.
- `MeshOptimizer` has explicit copy and destruction semantics.
  `MeshStream` supplies bounded stream access. `Bone::BindMatrix()`
  refers to typed storage; the legacy byte view remains available.
- `SimulationPresentation` separates render-sampled poses from simulation.
  The new GL3 VAO resolution helper is context-owned; renderer resources
  must not be retained or released in an unrelated native context.
  `RenderingContext` retains the 10-attribute bound.
- `ExternalSessionV2` adds `recaver_action_cooldown(RecHandle)`, returning
  the remaining native controller lock in seconds, or a negative value for
  an unavailable actor. Existing V2 signatures and structures are unchanged.
  The recovered native portal targeting, authoritative casting and immediate
  authored-object removal fixes are V2-session-gated; this does not ship any
  multiplayer consumer project. `SessionRuntime` exposes `SessionTapTarget`.
- Non-Original Saved Games cards initialize metadata first and prepare native
  previews at most one per subsequent update, visible cards in newest-first
  order followed by adjacent lookahead. Existing `InitWithProfile` callers
  retain eager behavior, as does Original. `ProfilePanelView` adds opt-in
  deferred preparation methods without changing existing fields or virtual
  methods. The paired 12-profile GL3 test measured first Start dispatch
  510.853 to 0.486 ms and maximum paced opening frame interval 528.3 to
  67.4 ms. First-time scrolling can still incur a preview load stall.
- Project Purity i686 builds are qualification infrastructure, **not**
  a new consumer distribution target.

Engine headers were synchronized from the named revision without
deleting SDK-only headers. A single translation unit including all 28
updated/new engine headers passed syntax compilation on Linux x86-64
(libc++), Android ARM64 API 24 and ARMv7 API 21 (NDK r27d, warnings as errors),
and Windows x86-64 (clang-cl/libc++, existing Boost warnings). This is
header compilation, not a proof of native device runtime behavior,
arbitrary mods, or universal cross-version binary compatibility.
