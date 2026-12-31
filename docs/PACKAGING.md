# Mod packaging

Use a single ZIP with the mod manifest and shared resources at its root.
For a multiplatform native mod, put each host's library in its own directory;
normally omit a manifest-wide native_library path so the host can select its
own file. Do not include the engine, base game assets, debug databases, or build
outputs in the ZIP.

Example layout:

    mod.toml
    scripts/init.lua
    resources/
    libraries/linux-x86_64/libexample.so
    libraries/windows-x64/example.dll
    libraries/arm64-v8a/libexample.so
    libraries/armeabi-v7a/libexample.so

The native Windows x64 directory is `windows-x64` (`win32-x86_64`
is also accepted by the desktop loader). `windows-x86_64` is used for
some platform/version metadata and update catalog paths, but is **not**
the Windows native-mod directory recognized by this loader. The Android
native directories are `arm64-v8a` and `armeabi-v7a` (the engine also
recognizes `android-arm64` and `android-arm`); these are package layout
identifiers, not Android NDK target triples. The same rules apply beneath
`bin/`, `libraries/`, and `native/`. Prefer the canonical layout above.

Example manifest:

    [mod]
    id = "org.aevora.example"
    name = "Example"
    version = "1.0.0"

    [entry]
    lua = "scripts/init.lua"

Use the same ID across updates. Waygate and ReLaunch both accept mod ZIPs;
the ZIP format is independent of which engine or native ABI the plugin requires.
ReCaver-exclusive mods are not automatically compatible with Swordfare or the
stock Kiwi runtime. Windows binaries may be host-build-specific: document the
exact supported builds and fail safely when the ABI cannot be verified.

The native loader recognizes recaver_mod_init / recaver_mod_shutdown, with
legacy caver_mod_* and mod_* alternatives. Export unmangled lifecycle
symbols; unregister your state before returning from shutdown.
