// Recovered from libswordigo.so (1.4.13) evidence — type-only classes
// from the small-GUI assignment. None of these types has any member
// function of its own in the function census: GUITextAlignment and
// GUIButtonType are plain enums passed by value, GUIMouseEvent and
// GUIKeyboardEvent are plain event structs consumed by
// GUIResponder/GUIView handlers. Only the fields actually read in the
// binary are laid out; the rest is marked UNRECOVERED.
#ifndef CAVER_GUIEVENTTYPES_H
#define CAVER_GUIEVENTTYPES_H
#if defined(__EMSCRIPTEN__) || defined(CAVER_PORTABLE_ILP32) || defined(_MSC_VER)

#include "../core/Vector2.h"
#endif // Caver browser port

namespace Caver {

// Passed by value to GUITextFieldImpl::setHorizontalTextAlignment /
// setVerticalTextAlignment and FontText::AlignHorizontally.
// UNRECOVERED: enumerator names/values — no function in this slice
// reads them; do not invent.
enum GUITextAlignment {
    GUITextAlignmentLeft = 0,
    GUITextAlignmentRight = 1,
    GUITextAlignmentBottom = 2,
    GUITextAlignmentTop = 3,
    GUITextAlignmentCenter = 4
};

// Passed by value to GUIButton::GUIButton / SetButtonType.
enum GUIButtonType {
    GUIButtonTypeNormal = 0,
    GUIButtonTypeToggle = 1,
    GUIButtonTypeCustom = 2,
    GUIButtonTypeMax = 4
};

// Event struct: GUIResponder::HandleMouseEvent (0x523650) reads a dword
// at +12 and treats values 2 and 3 specially ((v & ~1) == 2 suppresses
// forwarding to the next responder).
// UNRECOVERED: the fields at +0..+11 and any fields past +16.
struct GUIMouseEvent {
#if defined(__EMSCRIPTEN__) || defined(CAVER_PORTABLE_ILP32) || defined(_MSC_VER)
    double buttonsAsDouble;  // +0
    unsigned int timestamp; // +8
    union { unsigned int type; int field12; }; // +12
    Vector2 position; // +16
    Vector2 delta;    // +24
    float wheelDelta; // +32
#else // Caver browser port
    char _pad0[12];  // +0  UNRECOVERED contents
    int field12;     // +12 (values 2/3 proven)
    char _pad1[4];   // +16
#endif // Caver browser port
};

#if !defined(__EMSCRIPTEN__) && !defined(CAVER_PORTABLE_ILP32) && !defined(_MSC_VER)
// Modern callers construct the actual recovered 24-byte event (timestamp,
// modifiers, type, keyCode, reserved); Original retains its opaque ABI stub
// on historical LP64 builds. GUIWindow's legacy POD has the same fields.
#endif // Caver browser port
struct GUIKeyboardEvent {
#if !defined(CAVER_ORIGINAL) || defined(__EMSCRIPTEN__) || defined(CAVER_PORTABLE_ILP32) || defined(_MSC_VER)
    double timestamp;       // +0
    unsigned int modifiers; // +8
    unsigned int type;      // +12
    unsigned int keyCode;   // +16
    unsigned int _pad;      // +20
#else // Caver browser port
    char _pad0[16];  // UNRECOVERED contents
#endif // Caver browser port
};

} // namespace Caver

#endif
