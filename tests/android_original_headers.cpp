// Compile-only regression for CAVER_ORIGINAL ARMv7 assertion failures.
// This establishes declaration consistency, not all stock object layouts.
#include <caver/gui/GameViewController.h>
#include <caver/core/EntityClass.h>
#if !defined(__ANDROID__) || !defined(_LIBCPP_VERSION) || !defined(CAVER_ORIGINAL)
#error "Use matching Android NDK libc++ and CAVER_ORIGINAL"
#endif
