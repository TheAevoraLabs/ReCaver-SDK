#ifndef CAVER_NATIVE_INPUT_H
#define CAVER_NATIVE_INPUT_H
#if !defined(CAVER_ORIGINAL)
#include "InputCode.h"
#include <cstdint>
namespace Caver {
namespace Input {
// Normalized modifiers, never platform or recovered FWKeyboard masks.
enum NativeModifiers : unsigned { NativeShift=1, NativeCtrl=2, NativeAlt=4, NativeMeta=8 };
enum class InputDevice : unsigned char { Keyboard, Controller, Synthetic, Pointer };
struct NativeKeyEvent {
    InputCode physical = InputCode::None;
    InputCode logical = InputCode::None;
    unsigned modifiers = 0;
    bool down = false;
    bool repeat = false;
    double timestamp = 0.0;
    std::uint64_t device = 0;
    InputDevice deviceKind = InputDevice::Keyboard;
};
// Engine thread only. A true result means the producer must not dispatch again.
// Legacy adapter callers may defer 3D; current desktop and mobile share digital actions.
bool RouteNativeKey(const NativeKeyEvent&, bool textOwned = false, bool defer3D = false);
void ReleaseNativeInput();
void RefreshNativeInput();
bool RouteDeveloperKey(const NativeKeyEvent&);
// Internal simulation-queue integration. Do not cancel a touch/mod edge
// merely because hardware focus changed.
bool DispatchingNativeButton();
void DiscardQueuedNativePresses();
}
}
#endif
#endif
