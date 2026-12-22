# Native compatibility in ReCaver 1.2 (development)

**Status:** Source implementation and local development checks; not a public
release or native hardware qualification. ReCaver 1.1 contracts are unchanged.

## Optional Windows exact symbol interface

`include/caver/mod/NativeCompatibility.h` declares
`recaver_resolve_native_exact_v1(name, kind)`. Use the exact decorated linker
identity and choose `REC_NATIVE_CODE` or `REC_NATIVE_DATA`. A null result means
the symbol is missing, ambiguous or has the wrong section kind. There is no
substring or ordinal fallback. Validated same-address aliases are retained;
addresses resolve relative to the loaded image, including ASLR.
The optional `recaver_native_runtime_v1()` contract can be compared with
`recaver_native_runtime_contract_v1()` compiled in the module. Matching
runtime identifiers and symbols do not prove compatible C++ class layouts,
calling conventions or ownership. Preserve build-specific validation where
required. On hosts without the new API, use the existing validated host
binding or decline safely; never guess an address or overload.

The embedded RCS metadata is intentional and stays in the executable.
Do not distribute private link maps, PDBs or reverse-engineering artifacts.
The legacy resolver continues to serve existing mods; it is not overload-safe
merely because the newer interface exists.

## Compatibility warnings

`include/caver/gui/CompatibilityWarningView.h` exposes the optional desktop
Caver GUI warning view. Present it on the GUI thread after the window and
fonts exist. Severity, current/expected versions, platform, architecture,
capabilities, and diagnostics are supplied by the caller. Decisions are
Cancel, Continue, or ContinueAndRemember (when enabled); persistence belongs
to the caller. Dismiss any outstanding alert and release its handle before
unloading the native module. Before GUI initialization,
`ShowStartup` or the Windows C entry point
`recaver_confirm_native_compatibility_v1` provides an early main-thread
dialog. Failure to display the warning cancels rather than granting consent.

A native module can optionally export `recaver_mod_init_error_v1()`.
Return null for success; otherwise return a NUL-terminated message valid
until unload. An initialization refusal must leave no callbacks, hooks,
sessions or other module-owned references installed. The engine copies the
diagnostic before unloading an inert refusing module.

## Standalone and launcher interoperability

Both ExternalSessionV1 and ExternalSessionV2 remain supported; neither
arbitration nor mandatory migration is introduced. Independent engine launch
and ordinary extracted mod directories must not depend on Waygate, the store,
or RCSP. The development loader recognizes executable-adjacent
`assets/resources` and `resources`, Windows Unicode paths, and one
unambiguous wrapper around an extracted mod package. Use the correct native
library architecture; missing modules are reported rather than silently
represented as successful native initialization.

Waygate uses capability negotiation, not a ReCaver version allowlist.
Respect the [independent release policy](ARCHITECTURE.md#stable-launcher-and-independent-release-lifecycles).
An unsupported integration option is not an authorization failure. Signed
managed package integrity and real ABI/loader failures remain meaningful.

## Verification limits

Local incremental engine development tests exercised exact code and data
resolution, wrong-kind, absent and ambiguous names, direct launcher-free
BOOT startup and mod discovery, early compatibility warning choices and
GUI event dispatch. Windows tests were under Wine; Android links are not
device tests. A full-source release build and native platform qualification
remain required. Existing public packages are unchanged.
