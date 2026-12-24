# Native input actions (v1)

ReCaver 1.4 adds an additive, versioned keyboard/controller shortcut API.
It extends Input Services instead of requiring a NativeHook, ProHook or
GUI button just to receive an input event. Existing native and Lua
mod-controls APIs remain available.

Include `<caver/input/ModInputActions.h>`. In a **managed native mod package**
register in `recaver_mod_init()` using a C-compatible descriptor:

```cpp
CaverInputActionV1 action = {
    sizeof(CaverInputActionV1), "example.toggle_overlay", "Toggle overlay",
    "KeyF8", nullptr, CAVER_INPUT_CTRL,
    CAVER_INPUT_DEVELOPER, CAVER_INPUT_CONSUME, onAction, nullptr
};
// Register returns a nonzero owned action token, or zero on rejection.
```

The action ID must be namespaced. Keyboard names are canonical InputCode
names (e.g. KeyF8, KeyA); a null or "None" key/controller is unbound.
Normalized modifier bits are SHIFT, CTRL, ALT and META; all required bits
must match exactly, excluding irrelevant platform lock-state bits. Context
masks can be combined. CAVER_INPUT_REPEAT opt-in emits repeat callbacks;
without it, held keys never repeatedly toggle a panel. CAVER_INPUT_CONSUME
prevents the same event from reaching subsequent gameplay handling.
Existing prioritized engine shortcuts and focused text entry retain their
normal behavior. The developer context is supplied by the engine only
where developer input is permitted, not by mods' own arbitrary context flags.

Callback phases:

- PRESSED on first accepted source.
- REPEATED only when enabled and the chord/context still matches.
- RELEASED when the last source that owns the action releases, even if
  the modifier key was released first.
- CANCELLED if focus/input context ends before release (e.g. opening
  a console). Treat this as clearing held state, not a toggle.

The engine owns descriptor string copies but not the callback's userdata.
Keep userdata alive until unregister or shutdown. Register, rebind and
unregister on the engine thread; callbacks execute there without holding
the map lock. Callbacks should be short, never throw across the C ABI,
and must not attempt synchronous native module unload. Self-unregister
is supported; unload of executing callback code is deferred/refused by
managed lifecycle. The engine removes forgotten callback registrations
when the owning module fails initialization or shuts down.

`recaver_input_rebind_v1(token, "KeyF9", CAVER_INPUT_ALT, "None")` changes
the key/modifier/controller chord only while not held; return 0 means
rejected, 1 saved, 2 changed in memory but not saved. Bindings and modifier
overrides persist via existing `recaver_controls.json`; no additional
configuration file or SDL-specific integers are needed. Older saved
mod bindings without chord metadata use their declared modifier defaults.
Reserved engine shortcuts and other registered/stock bindings cannot be
silently stolen. Key-only bindings conservatively conflict with a
modified native shortcut using the same base key. Native chords must be
unique across active registrations.

The v1 owner contract applies to package-managed native initializers.
Legacy early-hook-only and process-resident loose plugins without managed
package lifetime do not acquire ownership; package the native plugin with
a supported mod entry instead. No automatic native action capture occurs
in CAVER_ORIGINAL. The optional Editor context is reserved for routes
that actually provide it; do not assume every runtime supports editor
shortcuts. Controller bindings are supported by the registry and normalized
producer contract, but platform/hardware availability may differ.

See [minimal example](../examples/cpp/native_input_action/) for optional
runtime discovery. On engines lacking the v1 exports, leave the feature
disabled and continue ordinary mod startup. Never try to emulate the
new API with hard-coded binary addresses or bypass the unified dispatcher.
The C++ `DispatchModInputAction` and cancellation helpers are engine routing
integration, not a supported mod shortcut injection mechanism.
