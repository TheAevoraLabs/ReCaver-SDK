#ifndef CAVER_GAMEEVENT_H
#define CAVER_GAMEEVENT_H

#include "caver/core/NativeLayout.h"
#include <map>
#include <string>
#include <boost/intrusive_ptr.hpp>
#include <boost/shared_ptr.hpp>

namespace Caver {

class IGameEventResponder;
class SceneObject;

class GameEvent {
public:
    GameEvent();
    ~GameEvent();

    static GameEvent* NewCounterEvent(const std::string& name, int value);
    static void SendEvent(GameEvent* event);
    static void SendEvent(const boost::shared_ptr<GameEvent>& event);
    static void ProcessEvents();
    static void ClearEvents();
    static void SetFirstResponder(IGameEventResponder* responder);
    static void SetEventsEnabled(bool enabled);

    std::string StringPropertyForName(const std::string& name) const;
    int IntPropertyForName(const std::string& name) const;
    void SetStringPropertyForName(const std::string& name, const std::string& value);

    int m_type;                                                 // +0
    int _pad4;                                                  // +4
    std::map<std::string, std::string> m_stringProperties;      // +8
    std::map<std::string, int> m_intProperties;                 // +32
};

struct TargetGameEvent : GameEvent {
    boost::intrusive_ptr<SceneObject> m_object;                 // +56 (LP64) / +32 (ILP32)
};

// Golden aarch64 NDK-libc++ layout anchor; MSVC STL member sizes differ,
// so this assert is Android/Linux-only (the Windows build is self-consistent
// under MSVC STL and does not claim golden byte-layout parity).
// Measured with clang 19, Microsoft STL 143, x64 release iterator ABI.
#if defined(_MSC_VER) && defined(_WIN64) && defined(_MSVC_STL_VERSION) && _MSVC_STL_VERSION == 143 && _ITERATOR_DEBUG_LEVEL == 0
static_assert(sizeof(GameEvent) == 40, "Microsoft STL x64 release GameEvent layout");
#elif defined(CAVER_ORIGINAL)
static_assert(sizeof(GameEvent) == CAVER_LAYOUT_VALUE(0x38, 32), "GameEvent size must be 0x38");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(GameEvent) == CAVER_LAYOUT_VALUE(0x38, 32), "GameEvent size must be 0x38");
#endif

} // namespace Caver

#endif // CAVER_GAMEEVENT_H
