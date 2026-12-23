#pragma once
#include <stdint.h>
#include "ModSupport.h"

#if CAVER_MOD_ENABLED
#if defined(_WIN32)
#define CAVER_SERVICE_API __declspec(dllexport)
#else
#define CAVER_SERVICE_API __attribute__((visibility("default")))
#endif
#ifdef __cplusplus
extern "C" {
#endif
// Game thread only. Providers register a static, versioned C function table.
// A consumer must query immediately before using it, never retain it over
// callbacks, frames, mod reload or shutdown. No ownership crosses the boundary.
CAVER_SERVICE_API uint64_t recaver_register_service_v1(const char* name, uint32_t version,
                                                       uint32_t size, const void* table);
CAVER_SERVICE_API int recaver_unregister_service_v1(uint64_t token);
CAVER_SERVICE_API const void* recaver_query_service_v1(const char* name, uint32_t version,
                                                       uint32_t minimumSize);
#ifdef __cplusplus
}
namespace Caver { namespace Mod { void ClearNativeServices(); } }
#endif
#endif
