#include <caver/mod/ModSecurity.h>
#include <stddef.h>
#include <stdint.h>

#ifdef _WIN32
#include <windows.h>
static FARPROC resolve(const char* name) { return GetProcAddress(GetModuleHandleW(NULL), name); }
#define EXPORT __declspec(dllexport)
#else
#include <dlfcn.h>
static void* resolve(const char* name) { return dlsym(RTLD_DEFAULT, name); }
#define EXPORT __attribute__((visibility("default")))
#endif

typedef int (*Query)(CaverSecurityStatusV1*);
typedef int (*Restrict)(uint64_t,uint32_t);
typedef int (*Request)(void);
static const char* refusal;
static int active;

EXPORT void recaver_mod_init(void) {
    // Resolve optionally: older engines may ignore [security], so this module
    // refuses its own initialization instead of assuming compatibility.
    Query query=(Query)resolve("recaver_security_query_v1");
    Restrict restrictPolicy=(Restrict)resolve("recaver_security_restrict_v1");
    Request shutdown=(Request)resolve("recaver_security_request_shutdown_v1");
    CaverSecurityStatusV1 s={sizeof(s),1,0,0,0,0};
    if(!query || !restrictPolicy || !shutdown || !query(&s)) {
        refusal="AEGIS-MOD-003: security API v1 unavailable";
        return;
    }
    if(!restrictPolicy(CAVER_SECURITY_COLLISION,CAVER_SECURITY_PROTECTED) ||
       !query(&s) || s.effective_profile!=CAVER_SECURITY_PROTECTED ||
       s.capability_mask!=0) {
        refusal="AEGIS-FP-040: this mod requires a protected session";
        shutdown(); // attributed request, normal engine teardown
        return;
    }
    // Start only compatible gameplay here.
    active=1;
}

EXPORT const char* recaver_mod_init_error_v1(void) { return refusal; }
EXPORT void recaver_mod_shutdown(void) { if(active) active=0; /* release gameplay-owned resources here */ }
