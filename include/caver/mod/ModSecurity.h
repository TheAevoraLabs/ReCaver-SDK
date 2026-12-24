#pragma once
#include <stdint.h>
// Stable C ABI; security status describes this local engine session only.
// It is not remote attestation and cannot authenticate an adversarial client.
#ifdef _WIN32
#define CAVER_SECURITY_API __declspec(dllexport)
#else
#define CAVER_SECURITY_API __attribute__((visibility("default")))
#endif
#ifdef __cplusplus
extern "C" {
#endif
enum CaverSecurityProfileV1 {
    CAVER_SECURITY_PROTECTED=0, CAVER_SECURITY_EXPLICIT=1, CAVER_SECURITY_DEVELOPER=2
};
#define CAVER_SECURITY_MODERN_HUD         (UINT64_C(1)<<0)
#define CAVER_SECURITY_ORIGINAL_HUD       (UINT64_C(1)<<1)
#define CAVER_SECURITY_RENDERING_STATS    (UINT64_C(1)<<2)
#define CAVER_SECURITY_COLLISION          (UINT64_C(1)<<3)
#define CAVER_SECURITY_WORLD_ONLY         (UINT64_C(1)<<4)
#define CAVER_SECURITY_CHEAT_ACTIVATION   (UINT64_C(1)<<5)
#define CAVER_SECURITY_SAVE_FLAG          (UINT64_C(1)<<6)
#define CAVER_SECURITY_GAMEPLAY_MUTATION  (UINT64_C(1)<<7)
#define CAVER_SECURITY_CONSOLE_INITIALIZE (UINT64_C(1)<<8)
#define CAVER_SECURITY_CONSOLE_REGISTER   (UINT64_C(1)<<9)
#define CAVER_SECURITY_CONSOLE_EXECUTE    (UINT64_C(1)<<10)
#define CAVER_SECURITY_TERMINAL_INITIALIZE (UINT64_C(1)<<11)
#define CAVER_SECURITY_TERMINAL_LISTEN     (UINT64_C(1)<<12)
#define CAVER_SECURITY_TERMINAL_SESSION    (UINT64_C(1)<<13)
#define CAVER_SECURITY_TERMINAL_EXECUTE    (UINT64_C(1)<<14)
#define CAVER_SECURITY_SCRIPT_BINDINGS     (UINT64_C(1)<<15)
#define CAVER_SECURITY_WORLD_MUTATION      (UINT64_C(1)<<16)
#define CAVER_SECURITY_PRIVILEGED_ACTIONS  (UINT64_C(1)<<17)
typedef struct CaverSecurityStatusV1 {
    uint32_t struct_size;     // initialize to sizeof(CaverSecurityStatusV1)
    uint32_t api_version;     // initialize to 1
    uint32_t authorized_profile;
    uint32_t effective_profile;
    uint64_t capability_mask;
    uint64_t policy_generation;
} CaverSecurityStatusV1;
// 1=success, 0=invalid argument/version. Query is thread-safe.
CAVER_SECURITY_API int recaver_security_query_v1(CaverSecurityStatusV1* out);
// Mutation API must be called by an engine-managed mod on the game thread.
// 1=accepted (session-latched), 0=unowned caller or invalid argument.
// A ceiling and deny bits can only remove existing privileges.
CAVER_SECURITY_API int recaver_security_restrict_v1(uint64_t deny,uint32_t ceiling);
CAVER_SECURITY_API int recaver_security_require_protected_v1(void);
// Requests owner-attributed safe teardown at the next engine boundary.
// No raw terminate/exit primitive and no caller-supplied owner or reason.
CAVER_SECURITY_API int recaver_security_request_shutdown_v1(void);
#ifdef __cplusplus
}
#endif
