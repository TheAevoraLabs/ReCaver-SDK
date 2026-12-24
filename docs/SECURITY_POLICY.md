# AEGIS local mod security policy v1

Include `caver/mod/ModSecurity.h` or resolve its four C ABI symbols optionally.
Use the protected-only native example in examples/c/aegis_policy.

## Policy: authorized versus effective

Protected is public default, Explicit permits selected diagnostics, and Developer
requires a validated credential. None of these can be granted by a mod. The effective
policy is an intersection of the authorized capabilities and additional restrictions.
Inspect status by initializing CaverSecurityStatusV1 with struct_size=sizeof and
api_version=1 and calling recaver_security_query_v1. Values describe local policy,
not a server-side proof of integrity.

A mod.toml or properties.toml can declare:

```toml
[security]
minimum_api = 1
required_profile = "protected"
deny_capabilities = ["Cheats.*", "Console.*", "Terminal.*", "Diagnostics.Collision"]
on_mismatch = "refuse_load"
```

Profiles in required_profile are a maximum allowed profile, not a grant or lower
bound. A declared protected requirement tightens the effective profile before loading
code. Multiple mods combine restrictions. Optional required_capabilities lists
capabilities which must actually remain available; it never grants them.
If later session tightening invalidates a previously accepted mandatory capability,
safe attributed engine shutdown is requested rather than restoring any privilege.
minimum_engine_build and required_engine_build specify optional positive numeric
absolute build scopes, respectively lower and exact build requirements. Unknown
security keys or unsupported API values fail closed. The strict subset accepts
quoted scalar values, decimal positive integer build/API values and quoted capability
arrays, including multiline lists and recognized group wildcards. See header for
individual bits; names are Diagnostics.ModernHUD, Diagnostics.OriginalHUD,
Diagnostics.RenderingStatistics, Diagnostics.Collision, Diagnostics.WorldOnly,
Cheats.VanillaActivation, Cheats.SaveFlag, Cheats.GameplayMutation,
Console.Initialize, Console.RegisterCommand, Console.ExecuteCommand,
Terminal.Initialize, Terminal.Listen, Terminal.RegisterSession, Terminal.Execute,
Developer.ScriptBindings, Developer.WorldMutation, Developer.PrivilegedActions.

## Runtime

Query is thread-safe. Mutating calls take explicit masks and ceilings only, and
derive caller ownership from managed loader contexts or registered native image.
Call directly on the game thread, not arbitrary worker threads or unowned helper
modules. Return 1 means accepted, 0 means invalid/unowned. The supported API cannot
raise privileges; unloading does not restore restrictions. A controlled security
shutdown is latched and processed at an engine lifecycle boundary, not from the
middle of a callback. AEGIS-MOD-003 denotes missing security API, AEGIS-MOD-001
incompatible requirements, AEGIS-MOD-002 denied ownership/request, and AEGIS-FP-040
protected-session refusal.

Older engines may not know the new manifest fields. Use optional symbol resolution
and refuse your module's initialization rather than assuming protection. Never trust
the client-reported local policy as competitive gameplay attestation; native mods
run in-process and hostile clients can modify their own process. Validate gameplay
on the authoritative server.

## Minimal C++ consumer

When capability discovery has established that API v1 is available, a C++ plugin
may use the same native C ABI directly without additional wrappers:

```cpp
#include <caver/mod/ModSecurity.h>
static_assert(sizeof(CaverSecurityStatusV1) == 32, "status ABI v1");
bool HasProtectedPolicy() {
    CaverSecurityStatusV1 state{sizeof(CaverSecurityStatusV1), 1, 0, 0, 0, 0};
    return recaver_security_query_v1(&state) == 1 &&
           state.effective_profile == CAVER_SECURITY_PROTECTED &&
           state.capability_mask == 0;
}
```

If support for older engines is required, resolve the function pointer optionally
as shown in the C example; a hard-linked missing symbol can prevent loading.
