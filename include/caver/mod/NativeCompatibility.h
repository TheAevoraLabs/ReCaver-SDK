#pragma once
#include <stdint.h>

// Windows native SDK: exact linker identity is not proof of object layout.
#if defined(_WIN32) && !defined(CAVER_ORIGINAL)
#ifdef __cplusplus
#include <string>
extern "C" {
#endif
enum RecNativeSymbolKind { REC_NATIVE_CODE = 1, REC_NATIVE_DATA = 2 };
// Null means absent, ambiguous, or incompatible section kind. No fuzzy fallback.
__declspec(dllexport) void* recaver_resolve_native_exact_v1(const char* name, uint32_t kind);
__declspec(dllexport) uint32_t recaver_native_runtime_v1(void);
#ifdef __cplusplus
}
// Must match host/module; does not certify C++ class layout compatibility.
inline uint32_t recaver_native_runtime_contract_v1() {
#if defined(_M_X64) && defined(_LIBCPP_VERSION) && defined(_LIBCPP_ABI_VERSION) && defined(_MT) && !defined(_DLL)
    return (uint32_t(_LIBCPP_ABI_VERSION) << 24) | uint32_t(_LIBCPP_VERSION);
#else
    return 0;
#endif
}
#endif
#endif


// Optional desktop native module diagnostic: export
// extern "C" const char* recaver_mod_init_error_v1();
// after recaver_mod_init. Return null for success, otherwise a NUL-terminated
// message valid until the module unloads. A refusing module MUST have installed
// no callbacks, hooks, session, or other references to its code or data.
// The engine copies the diagnostic and may unload the refusing module.
