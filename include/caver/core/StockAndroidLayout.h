// SDK-only opt-in for separately compiled original Swordigo 1.4.13 modules.
// Never include this mode in the native ReCaver build.
#ifndef CAVER_SDK_STOCK_ANDROID_LAYOUT_H
#define CAVER_SDK_STOCK_ANDROID_LAYOUT_H
// These controls describe independently qualified prefixes of a separate
// host. All translation units of a module must agree on its target layout.
#if !defined(__ANDROID__) || !defined(__arm__) || !defined(CAVER_ORIGINAL) || defined(CAVER_EXPT) || defined(CAVER_MOD_SUPPORT)
#if defined(CAVER_SDK_STOCK_1413_ARMV7_CORE_LAYOUT)
#error "Stock ARMv7 core layout requires an independent Android ARMv7 CAVER_ORIGINAL build"
#endif
#if defined(CAVER_SDK_STOCK_1413_ARMV7_TEXTURE_LAYOUT)
#error "Stock ARMv7 Texture layout requires an independent Android ARMv7 CAVER_ORIGINAL build"
#endif
#if defined(CAVER_SDK_STOCK_1413_ARMV7_COMBAT_LAYOUT)
#error "Stock ARMv7 combat layout requires an independent Android ARMv7 CAVER_ORIGINAL build"
#endif
#endif
#endif
