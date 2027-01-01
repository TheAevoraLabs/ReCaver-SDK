// Exact, platform-independent symbol resolution. Credit: Quantum Creeper / Aevora Labs.
#pragma once
#include <stdint.h>

#if defined(RECAVER_SYMBOL_PROVIDER_BUILD) && defined(_WIN32)
#define RECAVER_SYMBOL_API __declspec(dllexport)
#elif defined(RECAVER_SYMBOL_PROVIDER_BUILD)
#define RECAVER_SYMBOL_API __attribute__((visibility("default")))
#else
#define RECAVER_SYMBOL_API
#endif

#ifdef __cplusplus
extern "C" {
#endif
enum RecaverSymbolKindV1 {
    RECAVER_SYMBOL_CODE = 1,
    RECAVER_SYMBOL_DATA = 2
};
// module: null/empty means the engine image; otherwise the exact loaded
// module basename or path. Ambiguous basename, missing module, unresolved
// export, wrong kind or forwarded/dependency-owned symbol returns null.
// Never loads another module. Returned address is borrowed; the caller must
// keep its target module loaded. No function-signature/ABI certification.
// Desktop Windows also consults the exact RCS native-symbol index for the
// engine image. POSIX v1 resolves exported ELF identities, not stripped locals.
typedef void* (*RecaverResolveSymbolExactV1)(const char*, const char*, uint32_t);
RECAVER_SYMBOL_API void* recaver_resolve_symbol_exact_v1(const char* module,
                                                        const char* symbol,
                                                        uint32_t kind);
#ifdef __cplusplus
}
#endif
