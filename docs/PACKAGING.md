# Mod Packaging Guide

Place mods under `<ResourcesPath>/mods/<mod_id>/`:

```
mods/combatch_combat_plus/
├── mod.toml
├── scripts/
│   └── init.lua          # Optional if native_library is provided
└── bin/
    ├── linux-x86_64/
    │   └── libcombatch_combat_plus.so
    ├── windows-x86_64/
    │   └── combatch_combat_plus.dll
    └── android-arm64-v8a/
        └── libcombatch_combat_plus.so
```

## `mod.toml`

```toml
[mod]
identifier = "com.aevora.combatch_combat_plus"
name = "Combatch Combat+"
version = "1.0.0"
author = "Quantum Creeper / Aevora Labs"
description = "Armor resolver, combo rank tracker, and slow-mo cinematics."
native_library = "libcombatch_combat_plus.so"
```

## Native Entry Points

`ModLoader` searches for and invokes lifecycle symbols in this order:
- Init: `recaver_mod_init` -> `caver_mod_init` -> `mod_init`
- Shutdown: `recaver_mod_shutdown` -> `caver_mod_shutdown` -> `mod_shutdown`

On shutdown or reload, `ModLoader::DestroyHost()` calls your shutdown symbol and automatically runs `NativeHook::UnhookAll()` before closing the shared library.
