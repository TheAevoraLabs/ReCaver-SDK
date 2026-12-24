# AEGIS protected-only native module

This is a small C-only example of optional SDK discovery, declarative policy,
profile/capability query, additional runtime restriction, and owner-attributed
controlled shutdown. It does not modify gameplay or grant developer access.

Linux: `cc -std=c11 -fPIC -shared -I../../../include main.c -ldl -o module.so`
from this directory. Package main.c only for source/examples, not required at runtime;
install the built module and mod.toml in one Waygate/standalone mod folder. For Windows
build an x86-64 DLL using the documented ReCaver compiler/ABI, change native entry to
the DLL filename, and resolve the four public C ABI exports dynamically. The code uses
GetProcAddress on Windows. See docs/WINDOWS-ABI.md. Android requires per-ABI shared
libraries in the supported package layout. Older engines may lack AEGIS entirely:
do not assume a security manifest alone protects them; the example refuses its own
initialization if API v1 is unavailable. An older engine may still load its library;
this example deliberately performs no work in that case.

`recaver_security_query_v1` is local status, not remote attestation. Call mutating
functions directly inside the managed mod initializer/game-thread callback; unowned
callers are rejected. Restrictions remain applied until a new session even after
unloading. A shutdown request is not an immediate process exit.
