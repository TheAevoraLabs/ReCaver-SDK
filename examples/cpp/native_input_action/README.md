# Minimal native shortcut

A package-managed native C++14 mod registering Ctrl+F8 in the Developer
context. It toggles a local overlay state once per press and logs it; attach
your native view visibility change where indicated. Existing game input
continues unchanged. The example discovers v1 symbols at runtime, so
older engines simply omit the optional shortcut. Cleanup is explicit;
the engine also removes the owning module's registrations on failed init
or unload.

Compile as a shared native module using the target engine's SDK/toolchain
per [COMPILING.md](../../../docs/COMPILING.md). Linux/Android use
`-ldl` where required. Windows uses the standard Win32 symbol lookup;
the exact host must export the v1 symbols. Use the supplied mod.toml and platform library name (set the entry native
filename for the package or put the library in the conventional platform
subdirectory). Register the package as a normal managed mod, not a loose
process-resident early plugin.
No NativeHook or custom input backend is necessary.

See [INPUT_ACTIONS.md](../../../docs/INPUT_ACTIONS.md) for contexts,
modifier matching, rebinding, repeat policy, conflicts and lifecycle.
