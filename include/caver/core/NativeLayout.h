#ifndef CAVER_CORE_NATIVE_LAYOUT_H
#define CAVER_CORE_NATIVE_LAYOUT_H

// These are two independent object-layout contracts. The recovered ABI
// remains the default for all existing targets. The native ARMv7 Linux
// build uses the measured AAPCS32 hard-float/libc++ layout instead.
#if defined(CAVER_ARMHF_NATIVE)
#if !defined(__linux__) || !defined(__arm__) || !defined(__ARM_PCS_VFP) || defined(__ANDROID__)
#error "CAVER_ARMHF_NATIVE requires ARMv7 hard-float Linux, not Android"
#endif
static_assert(sizeof(void*) == 4 && sizeof(long) == 4,
              "Native Linux ARMHF requires the ILP32 data model");
#define CAVER_LAYOUT_VALUE(recovered, armhf) (armhf)
#elif defined(CAVER_I386_NATIVE)
#if !defined(__linux__) || !defined(__i386__) || defined(__ANDROID__)
#error "CAVER_I386_NATIVE requires 32-bit x86 Linux, not Android"
#endif
static_assert(sizeof(void*) == 4 && sizeof(long) == 4, "Native i386 requires ILP32");
#define CAVER_LAYOUT_VALUE(recovered, armhf) (armhf)
#elif defined(__ANDROID__) && defined(__arm__)
static_assert(sizeof(void*) == 4 && sizeof(long) == 4,
              "Android armeabi-v7a requires the ILP32 data model");
#define CAVER_LAYOUT_VALUE(recovered, armhf) (armhf)
#else
#define CAVER_LAYOUT_VALUE(recovered, armhf) (recovered)
#endif

// Most ILP32 checks are shared. Use a distinct value where ARM and i386
// differ (for example, layout of a class containing 64-bit scalars).
#if defined(CAVER_I386_NATIVE)
#define CAVER_LAYOUT_I386(recovered, armhf, i386) (i386)
#else
#define CAVER_LAYOUT_I386(recovered, armhf, i386) CAVER_LAYOUT_VALUE(recovered, armhf)
#endif

#endif
