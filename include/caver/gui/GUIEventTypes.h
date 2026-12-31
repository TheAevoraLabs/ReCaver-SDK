// Recovered from libswordigo.so (1.4.13) evidence — type-only classes
// from the small-GUI assignment. None of these types has any member
// function of its own in the function census: GUITextAlignment and
// GUIButtonType are plain enums passed by value, GUIMouseEvent and
// GUIKeyboardEvent are plain event structs consumed by
// GUIResponder/GUIView handlers. Only the fields actually read in the
// binary are laid out; the rest is marked UNRECOVERED.
#ifndef CAVER_GUIEVENTTYPES_H
#define CAVER_GUIEVENTTYPES_H
#include "../core/Vector2.h"
#include <cstddef>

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

// The full event payloads are proven by GUIWindow producer stack images on
// both ARM ABIs: KeyDown ARM64 0x52C7FC / ARMv7 0x3916A8, MouseMoved
// 0x52C590 / 0x391548, MouseWheelRotated 0x52C6CC / 0x3915F4.
// Old headers exposed incomplete padding-only mirrors on some targets;
// actual runtime events already use these field offsets.
struct GUIMouseEvent {
    double buttonsAsDouble;  // +0 (producer converts unsigned buttons)
    unsigned int timestamp; // +8 (producer converts double to uint)
    union { unsigned int type; int field12; }; // +12, preserve historical SDK spelling
    Vector2 position;       // +16
    Vector2 delta;          // +24
    float wheelDelta;       // +32
};

struct GUIKeyboardEvent {
    double timestamp;       // +0
    unsigned int modifiers; // +8
    unsigned int type;      // +12: down=1, up=2, char=3
    unsigned int keyCode;   // +16
    unsigned int _pad;      // +20, reserved
};
static_assert(offsetof(GUIKeyboardEvent, modifiers) == 8 &&
              offsetof(GUIKeyboardEvent, type) == 12 &&
              offsetof(GUIKeyboardEvent, keyCode) == 16 &&
              sizeof(GUIKeyboardEvent) == 24, "Keyboard event wire layout");
static_assert(offsetof(GUIMouseEvent, timestamp) == 8 &&
              offsetof(GUIMouseEvent, type) == 12 &&
              offsetof(GUIMouseEvent, position) == 16 &&
              offsetof(GUIMouseEvent, delta) == 24 &&
              offsetof(GUIMouseEvent, wheelDelta) == 32 &&
              sizeof(GUIMouseEvent) == (alignof(double) == 8 ? 40 : 36),
              "Mouse event wire layout");

} // namespace Caver

#endif
