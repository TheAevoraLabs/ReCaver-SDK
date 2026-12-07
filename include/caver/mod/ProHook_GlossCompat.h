// ProHook_GlossCompat.h -- Opt-in GlossHook compatibility macros mapped to ProHook.
// Credit: Quantum Creeper / Aevora Labs.

#ifndef CAVER_PROHOOK_GLOSSCOMPAT_H
#define CAVER_PROHOOK_GLOSSCOMPAT_H

#include "ProHook.h"

#define GLOSS_API               PROHOOK_API

#define i_set                   p_set
#define GHandle                 PHHandle
#define GHook                   PHHook
#define GlossHookCallback       ProHookCallback
#define GlossHookCallback_t     ProHookCallback_t

#define GlossInit               ProHookInit
#define GlossEnableLog          ProHookEnableLog
#define GlossOpen               ProHookOpen
#define GlossClose              ProHookClose
#define GlossGetLibBias         ProHookGetLibBias
#define GlossSymbol             ProHookSymbol
#define GlossHook               ProHook
#define GlossHookByName         ProHookByName
#define GlossHookAddr           ProHookAddr
#define GlossHookAddrByName     ProHookAddrByName
#define GlossHookDelete         ProHookDelete
#define GlossHookEnable         ProHookEnable
#define GlossHookDisable        ProHookDisable

#endif // CAVER_PROHOOK_GLOSSCOMPAT_H
