# Exact symbol lookup (experimental Dev6)
The new `include/caver/mod/NativeSymbols.h` declares
`recaver_resolve_symbol_exact_v1`. Discover this optional function through the
loaded ReCaver module (e.g. `dlsym` on Linux/Android, `GetProcAddress` on Windows)
using `RecaverResolveSymbolExactV1`; old builds may not export it.

A null module selects the engine's own loaded image. Specify an exact loaded
basename or path for another image. Use `RECAVER_SYMBOL_CODE` or
`RECAVER_SYMBOL_DATA`. It does not load libraries, perform substring matching,
return a dependency's symbol, or certify the C++ signature. The caller must
keep the image alive while using the borrowed address. On Windows the engine
also consults the existing exact RCS index; POSIX v1 supports exported ELF
identities. The historical ProHook and NativeHook v1 lookup functions remain
available for compatibility, including their historical fallback behavior.

This API is independent of the selected inline-hook vendor. The experimental
Android provider has not been released. No change to game security or mod
authorization requirements is implied.
