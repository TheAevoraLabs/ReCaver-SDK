# TODO: Generalize Windows native module compatibility

**Status:** Planned; not part of ReCaver 1.1 or its public compatibility promise.
See [the current Windows ABI and RCS contract](WINDOWS-ABI.md).

The BOOT 0.9.6 Windows DLL in the public ZIP pins the complete executable
SHA-256 before resolving any engine symbols. It includes only qualified
Nightly 4670 and Light 4671 profiles. Even the small Ironlake Light 4678
host change selects neither profile. This refusal is an identity check, not
a probe of whether 4678's symbols or ABI could support BOOT. Keep the exact-host
gate for current build-specific C++ modules; do not substitute names, RVAs,
substring matches, or a matching version label for ABI evidence.

- [ ] Define a negotiated C ABI for the supported mod surface, with explicit
  version/size/capability checks, fixed-width values, opaque handles, lifecycle
  ownership, and clear allocator/threading contracts. Preserve existing modules.
- [ ] Make C++ compatibility opt-in and build-specific. Publish ABI/profile
  identifiers and safe mismatch diagnostics; document which types and layouts
  are guaranteed, if any. Build strings alone are not an identity.
- [ ] Add an overload-safe runtime symbol interface with emitted exact mangled
  names or stable function IDs/prototypes and code/data classification. Handle
  aliases and compiler thunks deterministically. Never make a first substring
  match or a known address into an ABI guarantee.
- [ ] Preserve the embedded RCS infrastructure and ASLR. Do not publish private
  link maps, PDBs, or build-only evidence as a dependency for ordinary users.
- [ ] Test known matching and nonmatching Nightly/Light builds, both sides of
  a deliberate ABI break, changed hashes with stable C ABI, ambiguous symbols,
  missing/unsupported features, startup, gameplay, and teardown on Windows.
  Test older graphics drivers separately from symbol and ABI compatibility.

## 1.2 development update (2026-12-22)

The exact-alias producer, separate runtime resolver and optional compatibility
warning are implemented and exercised in a local development prototype. See
[NATIVE_COMPATIBILITY_1.2.md](NATIVE_COMPATIBILITY_1.2.md). This does not certify
arbitrary C++ layouts, retroactively change 1.1 RCS, or establish a new public
release. Stable ABI and actual native platform qualification remain separate.
