#ifndef CAVER_PORTAL_GAME_EVENT_H
#define CAVER_PORTAL_GAME_EVENT_H

#include "GameEvent.h"

namespace Caver {

// Original type-4 event: ctor ARM64 0x33BCCC, PortalComponent::Enter
// 0x33BBE4; the last string is filled from the originating scene object's
// identifier, not the target portal name. One declaration is shared by
// the three producers and GameViewController, with native STL layout.
class DidEnterPortalGameEvent : public GameEvent {
public:
    DidEnterPortalGameEvent(const std::string& levelName,
                            const std::string& portalName);
    std::string m_levelName;
    std::string m_portalName;
    std::string m_portalIdentifier;
};

// Measured with clang 19, Microsoft STL 143, x64 release iterator ABI.
#if defined(_MSC_VER) && defined(_WIN64) && defined(_MSVC_STL_VERSION) && _MSVC_STL_VERSION == 143 && _ITERATOR_DEBUG_LEVEL == 0
static_assert(sizeof(DidEnterPortalGameEvent) == 136, "Microsoft STL x64 release DidEnterPortalGameEvent layout");
#elif defined(CAVER_ORIGINAL)
static_assert(sizeof(DidEnterPortalGameEvent) == CAVER_LAYOUT_VALUE(0x80, 68),
              "Portal event native layout");
#elif !defined(_MSC_VER) && !(defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) && !defined(CAVER_EXPT) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(DidEnterPortalGameEvent) == CAVER_LAYOUT_VALUE(0x80, 68),
              "Portal event native layout");
#endif

}
#endif
