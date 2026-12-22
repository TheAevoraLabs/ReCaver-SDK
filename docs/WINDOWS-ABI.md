# Windows native mod ABI and RCS

For ReCaver 1.1 Windows x64, target the MSVC ABI. The qualified Nightly 4670
and Light 4671 builds used clang-cl, LLVM libc++ 20.1.8, and /MT. Match those
headers, calling conventions, layout flags and runtime choices for mods using
C++ engine objects. The choice of compiler alone is not ABI compatibility.

Prefer the C surface for lifecycle and cross-language boundaries. Export
recaver_mod_init / recaver_mod_shutdown with C linkage; Rust must use extern
"C" and must not unwind across the boundary. For an engine function verified as
a PE export, use the exact host's import library if available, or resolve the
export by exact name. ProHook.h declares the C ABI; C and Rust do not gain
automatic access to C++ namespaces, vtables or object ownership. Do not move
STL objects, exceptions, or allocations across runtimes that cannot free them.
A matching header does not make an internal C++ API stable.

## Release symbol resolution

RCS is intentionally embedded in the Windows executable and used at runtime.
Distribute the intact engine executable; do not strip or truncate RCS.
External PDBs, linker maps and private research artifacts are not part of the
SDK or the runtime distribution.

NativeHook::ResolveSymbol(nullptr, name) and the ProHook host-lookup path can
resolve names in the running engine. The resolver tries its normal lookup first;
when no external image is requested, it can fall back to the embedded table.
RCS addresses are interpreted against the actual loaded image base (ASLR).
The embedded resolver tries exact names and can then fall back to a substring.
Names may be demangled and non-unique. A non-null result does not prove a
particular overload or ABI. Do not use ambiguous strings or guessed prototypes
or addresses; fail cleanly if an exact supported binding cannot be established.

Use one Windows DLL per package/compatible target selection. Nightly and Light
have distinct host identities. A private mod may supply its own validated
per-build selection, but a stable cross-build C++ ABI and an overload-safe,
complete mangled-alias index are not promised by ReCaver 1.1. See
[compiling native mods](COMPILING.md) and the [hook reference](HOOKING.md).

## ReCaver 1.2 development interface

The optional exact linker-identity resolver, runtime contract identifier and
compatibility warning API are documented in [Native compatibility in 1.2](NATIVE_COMPATIBILITY_1.2.md). This is a development interface, not a change
to released 1.1 binaries. It does not certify arbitrary C++ class layouts.
