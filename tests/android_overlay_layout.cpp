#include "caver/gui/OverlayButton.h"
#include <cstddef>
#if !defined(__ANDROID__) || !defined(_LIBCPP_VERSION)
#error "Use Android NDK libc++ for the native layout contract"
#endif
static_assert(sizeof(Caver::OverlayButton) == (sizeof(void*) == 8 ? 504 : 400), "Native overlay layout");
static_assert(sizeof(Caver::OverlayMenuButton) == (sizeof(void*) == 8 ? 568 : 440), "Native overlay menu layout");
static_assert(offsetof(Caver::OverlayButton,m_field472) == (sizeof(void*) == 8 ? 472 : 384), "Legacy SDK slot");
static_assert(offsetof(Caver::OverlayButton,m_field480) == (sizeof(void*) == 8 ? 480 : 388), "Legacy flag");
static_assert(offsetof(Caver::OverlayButton,m_manaBar) == (sizeof(void*) == 8 ? 488 : 392), "Mana owner slot");
