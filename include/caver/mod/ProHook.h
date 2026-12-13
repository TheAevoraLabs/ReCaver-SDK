// ProHook.h -- Pure C-compatible cross-platform hooking and symbol API.
// Credit: Quantum Creeper / Aevora Labs.

#ifndef CAVER_PROHOOK_H
#define CAVER_PROHOOK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32)
    #define PROHOOK_API __declspec(dllexport)
#else
    #define PROHOOK_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    I_NONE = 0,
    I_THUMB,
    I_ARM,
    I_ARM64,
    I_X86,
    I_X64
} p_set;

typedef void* PHHandle;
typedef void* PHHook;

typedef struct ProHookCallback_t {
    PHHook hook;
    const char* path;
    void* addr;
    size_t size;
} ProHookCallback_t;

typedef void (*ProHookCallback)(const struct ProHookCallback_t info);

PROHOOK_API void ProHookInit(bool is_init_linker);
PROHOOK_API void ProHookEnableLog(bool enable);
PROHOOK_API const char* ProHookGetInfo(void);

PROHOOK_API PHHandle ProHookOpen(const char* lib_name);
PROHOOK_API int ProHookClose(PHHandle handle, bool is_dlclose);
PROHOOK_API uintptr_t ProHookGetLibBias(const char* lib_name);
PROHOOK_API uintptr_t ProHookSymbol(PHHandle handle, const char* symbol, size_t* sym_size);

PROHOOK_API PHHook ProHook(void* sym_addr, void* new_func, void** old_func);
PROHOOK_API PHHook ProHookByName(const char* lib_name,
                                 const char* sym_name,
                                 void* new_func,
                                 void** old_func,
                                 ProHookCallback cb);
PROHOOK_API PHHook ProHookAddr(void* func_addr,
                               void* new_func,
                               void** old_func,
                               bool is_4_byte_hook,
                               p_set mode);
PROHOOK_API PHHook ProHookAddrByName(const char* lib_name,
                                     uintptr_t offset_addr,
                                     void* new_func,
                                     void** old_func,
                                     bool is_4_byte_hook,
                                     p_set mode,
                                     ProHookCallback cb);

PROHOOK_API void ProHookDelete(PHHook hook);
PROHOOK_API void ProHookEnable(PHHook hook);
PROHOOK_API void ProHookDisable(PHHook hook);
PROHOOK_API bool ProHookPatch(void* addr, const uint8_t* bytes, uint32_t size);

// Named native gameplay-loader hook, no instruction patch or address offset.
// The scene controller is a GameViewController*. Call only on the game thread.
// Return true once the owner has queued the scene request; no local load runs.
typedef bool (*PHSceneTravelHandler)(void* owner, void* controller,
                                    const char* scene, const char* marker);
PROHOOK_API bool ProHookInstallSceneTravel(void* owner, PHSceneTravelHandler handler);
PROHOOK_API void ProHookRemoveSceneTravel(void* owner);
// Owner continuation for a destination approved by the external session.
PROHOOK_API bool ProHookCommitSceneTravel(void* owner, void* controller,
                                        const char* scene, const char* marker);

#ifdef __cplusplus
}
#endif

#endif // CAVER_PROHOOK_H
