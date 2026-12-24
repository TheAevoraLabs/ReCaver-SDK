#ifndef CAVER_INPUT_MOD_INPUT_ACTIONS_H
#define CAVER_INPUT_MOD_INPUT_ACTIONS_H

#include <stdint.h>

#ifdef _WIN32
#define CAVER_MOD_INPUT_API __declspec(dllexport)
#else
#define CAVER_MOD_INPUT_API __attribute__((visibility("default")))
#endif

#ifndef CAVER_ORIGINAL
#ifdef __cplusplus
extern "C" {
#endif

/* Engine-normalized masks, not SDL, Android or historical FWKeyboard masks. */
enum {
    CAVER_INPUT_SHIFT = 1u, CAVER_INPUT_CTRL = 2u,
    CAVER_INPUT_ALT = 4u, CAVER_INPUT_META = 8u
};
enum {
    CAVER_INPUT_GAMEPLAY_2D = 1u, CAVER_INPUT_GAMEPLAY_3D = 2u,
    CAVER_INPUT_INTERACT = 4u, CAVER_INPUT_MODAL = 8u,
    CAVER_INPUT_CONSOLE = 16u, CAVER_INPUT_DEVELOPER = 32u,
    CAVER_INPUT_EDITOR = 64u
};
enum {
    CAVER_INPUT_REPEAT = 1u, CAVER_INPUT_CONSUME = 2u
};
typedef enum CaverInputActionPhaseV1 {
    CAVER_INPUT_PRESSED = 0, CAVER_INPUT_RELEASED = 1,
    CAVER_INPUT_REPEATED = 2, CAVER_INPUT_CANCELLED = 3
} CaverInputActionPhaseV1;
typedef void (*CaverInputActionCallbackV1)(void*, CaverInputActionPhaseV1);

typedef struct CaverInputActionV1 {
    uint32_t struct_size;          /* sizeof(CaverInputActionV1) */
    const char* id;                /* namespaced, e.g. "example.toggle" */
    const char* label;
    const char* default_key;       /* InputCode canonical name, or "None" */
    const char* default_gamepad;   /* optional InputCode name, or "None" */
    uint32_t modifiers;            /* exact keyboard modifier mask */
    uint32_t contexts;             /* bitwise-OR of permitted contexts */
    uint32_t flags;                /* CAVER_INPUT_REPEAT / CAVER_INPUT_CONSUME */
    CaverInputActionCallbackV1 callback;
    void* userdata;
} CaverInputActionV1;

/* Registration must occur on the engine thread inside the engine's native
 * mod-init lifecycle. The engine owns a copy of the descriptor strings.
 * All callbacks run synchronously on the engine thread. Zero means rejected.
 * The owning library's outstanding registrations are removed before unload. */
CAVER_MOD_INPUT_API uint64_t recaver_input_register_v1(const CaverInputActionV1* action);
/* Rebind when not held. 0 = rejected, 1 = applied and saved, 2 = applied but
 * persistence failed. Both key and gamepad names take "None" to unbind.
 * Existing reserved engine bindings and conflicting mod chords are rejected. */
CAVER_MOD_INPUT_API int recaver_input_rebind_v1(uint64_t token, const char* key,
                                               uint32_t modifiers, const char* gamepad);
CAVER_MOD_INPUT_API int recaver_input_unregister_v1(uint64_t token);

#ifdef __cplusplus
}

#include "InputCode.h"
namespace Caver { namespace Input {
/* Synchronous dispatch from the unified normalized input path, not a second
 * event producer. Nonzero source uniquely identifies a physical input and
 * its device; use the same source on release even if its logical code changed.
 * Source 0 falls back to matching the InputCode alone. */
bool DispatchModInputAction(InputCode code, unsigned modifiers,
                            unsigned contexts, bool down, bool repeat,
                            uint64_t source = 0);
void CancelModInputActions();

} }
#endif
#endif // !CAVER_ORIGINAL
#endif
