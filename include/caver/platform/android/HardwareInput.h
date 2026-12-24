#ifndef CAVER_ANDROID_HARDWARE_INPUT_H
#define CAVER_ANDROID_HARDWARE_INPUT_H

#if !defined(CAVER_ORIGINAL)
#include "caver/input/NativeInput.h"
#include <android/keycodes.h>
#include <cmath>
#include <cstdint>

namespace Caver { namespace AndroidInput {

// Stable NDK input constants, isolated at the platform boundary. Verify
// against the SDK on Android and keep the translator host-testable.
constexpr int SourceKeyboard = 0x00000101;
constexpr int SourceDpad = 0x00000201;
constexpr int SourceGamepad = 0x00000401;
constexpr int SourceJoystick = 0x01000010;
constexpr int AndroidShift = 0x00000001;
constexpr int AndroidAlt = 0x00000002;
constexpr int AndroidCtrl = 0x00001000;
constexpr int AndroidMeta = 0x00010000;

inline bool HasSource(int source, int wanted) {
    return (source & wanted) == wanted;
}
inline bool IsController(int source) {
    return HasSource(source,SourceGamepad) || HasSource(source,SourceJoystick) ||
        (HasSource(source,SourceDpad) && !HasSource(source,SourceKeyboard));
}
inline unsigned Modifiers(int meta) {
    unsigned value = 0;
    // Android KeyEvent.normalizeMetaState supplies combined modifier bits,
    // even when drivers report left/right only.
    using namespace Input;
    if (meta & AndroidShift) value |= NativeShift;
    if (meta & AndroidCtrl) value |= NativeCtrl;
    if (meta & AndroidAlt) value |= NativeAlt;
    if (meta & AndroidMeta) value |= NativeMeta;
    return value;
}
inline Input::InputCode KeyCode(int key, int source) {
    using K = Input::InputCode;
    const bool controller = IsController(source);
    if (key >= AKEYCODE_A && key <= AKEYCODE_Z)
        return static_cast<K>(static_cast<int>(K::KeyA) + key - AKEYCODE_A);
    if (key >= AKEYCODE_0 && key <= AKEYCODE_9)
        return static_cast<K>(static_cast<int>(K::Key0) + key - AKEYCODE_0);
    if (key >= AKEYCODE_F1 && key <= AKEYCODE_F12)
        return static_cast<K>(static_cast<int>(K::KeyF1) + key - AKEYCODE_F1);
    if (key >= AKEYCODE_NUMPAD_0 && key <= AKEYCODE_NUMPAD_9)
        return static_cast<K>(static_cast<int>(K::KeyNumpad0) + key - AKEYCODE_NUMPAD_0);
    switch (key) {
    case AKEYCODE_DPAD_LEFT: return controller?K::GamepadDpadLeft:K::KeyLeft;
    case AKEYCODE_DPAD_RIGHT: return controller?K::GamepadDpadRight:K::KeyRight;
    case AKEYCODE_DPAD_UP: return controller?K::GamepadDpadUp:K::KeyUp;
    case AKEYCODE_DPAD_DOWN: return controller?K::GamepadDpadDown:K::KeyDown;
    case AKEYCODE_DPAD_CENTER: return controller?K::GamepadA:K::KeyEnter;
    case AKEYCODE_MOVE_HOME: return K::KeyHome;
    case AKEYCODE_MOVE_END: return K::KeyEnd;
    case AKEYCODE_PAGE_UP: return K::KeyPageUp;
    case AKEYCODE_PAGE_DOWN: return K::KeyPageDown;
    case AKEYCODE_INSERT: return K::KeyInsert;
    case AKEYCODE_FORWARD_DEL: return K::KeyDelete;
    case AKEYCODE_SPACE: return K::KeySpace;
    case AKEYCODE_ENTER: return K::KeyEnter;
    case AKEYCODE_ESCAPE: return K::KeyEscape;
    case AKEYCODE_TAB: return K::KeyTab;
    case AKEYCODE_DEL: return K::KeyBackspace;
    case AKEYCODE_CAPS_LOCK: return K::KeyCapsLock;
    case AKEYCODE_GRAVE: return K::KeyGrave;
    case AKEYCODE_MINUS: return K::KeyMinus;
    case AKEYCODE_EQUALS: return K::KeyEquals;
    case AKEYCODE_LEFT_BRACKET: return K::KeyLeftBracket;
    case AKEYCODE_RIGHT_BRACKET: return K::KeyRightBracket;
    case AKEYCODE_BACKSLASH: return K::KeyBackslash;
    case AKEYCODE_SEMICOLON: return K::KeySemicolon;
    case AKEYCODE_APOSTROPHE: return K::KeyApostrophe;
    case AKEYCODE_COMMA: return K::KeyComma;
    case AKEYCODE_PERIOD: return K::KeyPeriod;
    case AKEYCODE_SLASH: return K::KeySlash;
    case AKEYCODE_SHIFT_LEFT: return K::KeyLeftShift;
    case AKEYCODE_SHIFT_RIGHT: return K::KeyRightShift;
    case AKEYCODE_CTRL_LEFT: return K::KeyLeftCtrl;
    case AKEYCODE_CTRL_RIGHT: return K::KeyRightCtrl;
    case AKEYCODE_ALT_LEFT: return K::KeyLeftAlt;
    case AKEYCODE_ALT_RIGHT: return K::KeyRightAlt;
    case AKEYCODE_NUMPAD_ENTER: return K::KeyNumpadEnter;
    case AKEYCODE_NUMPAD_ADD: return K::KeyNumpadPlus;
    case AKEYCODE_NUMPAD_SUBTRACT: return K::KeyNumpadMinus;
    case AKEYCODE_NUMPAD_MULTIPLY: return K::KeyNumpadMultiply;
    case AKEYCODE_NUMPAD_DIVIDE: return K::KeyNumpadDivide;
    case AKEYCODE_BUTTON_A: return K::GamepadA;
    case AKEYCODE_BUTTON_B: return K::GamepadB;
    case AKEYCODE_BUTTON_X: return K::GamepadX;
    case AKEYCODE_BUTTON_Y: return K::GamepadY;
    case AKEYCODE_BUTTON_L1: return K::GamepadLeftShoulder;
    case AKEYCODE_BUTTON_R1: return K::GamepadRightShoulder;
    case AKEYCODE_BUTTON_L2: return K::GamepadLeftTrigger;
    case AKEYCODE_BUTTON_R2: return K::GamepadRightTrigger;
    case AKEYCODE_BUTTON_SELECT: return K::GamepadBack;
    case AKEYCODE_BUTTON_START: return K::GamepadStart;
    case AKEYCODE_BUTTON_MODE: return K::GamepadGuide;
    case AKEYCODE_BUTTON_THUMBL: return K::GamepadLeftStick;
    case AKEYCODE_BUTTON_THUMBR: return K::GamepadRightStick;
    default: return K::None; // system Back/Home/Menu, volume and media stay with Android
    }
}

inline int ControllerBit(Input::InputCode code) {
    using K = Input::InputCode;
    const int v = static_cast<int>(code);
    if (v >= static_cast<int>(K::GamepadA) && v <= static_cast<int>(K::GamepadDpadRight))
        return v - static_cast<int>(K::GamepadA);
    if (v >= static_cast<int>(K::GamepadLeftStickLeft) && v <= static_cast<int>(K::GamepadRightStickDown))
        return 17 + v - static_cast<int>(K::GamepadLeftStickLeft);
    return -1;
}
inline Input::InputCode CodeForBit(int bit) {
    using K = Input::InputCode;
    if (bit < 0 || bit >= 25) return K::None;
    return bit < 17 ? static_cast<K>(static_cast<int>(K::GamepadA) + bit)
                    : static_cast<K>(static_cast<int>(K::GamepadLeftStickLeft) + bit - 17);
}
inline std::uint32_t Bit(Input::InputCode code) {
    const int bit = ControllerBit(code);
    return bit < 0 ? 0u : (1u << bit);
}

struct AxisValues {
    float leftX, leftY, rightX, rightY, hatX, hatY, triggerLeft, triggerRight;
};

// Device-local transport state only. Dpad and triggers may arrive as BOTH
// KeyEvent and joystick axes; their OR prevents duplicate presses and early
// releases. Analog movements are intentionally digitalized here (the same
// InputCode namespace as desktop remapping), not a second gameplay manager.
struct ControllerState {
    std::uint32_t keys = 0;
    std::uint32_t axes = 0;
    std::uint32_t Held() const { return keys | axes; }

    void UpdateKey(Input::InputCode code, bool down) {
        const auto bit = Bit(code);
        if (down) keys |= bit; else keys &= ~bit;
    }

    void UpdateAxes(const AxisValues& axis) {
        using K = Input::InputCode;
        const auto prior=axes;
        axes=0;
        const auto direction=[&](K code,float value) {
            const auto bit=Bit(code);
            const float threshold=(prior&bit)?0.35f:0.55f;
            if(std::isfinite(value)&&value>=threshold) axes|=bit;
        };
        direction(K::GamepadLeftStickLeft,-axis.leftX);
        direction(K::GamepadLeftStickRight,axis.leftX);
        direction(K::GamepadLeftStickUp,-axis.leftY);
        direction(K::GamepadLeftStickDown,axis.leftY);
        direction(K::GamepadRightStickLeft,-axis.rightX);
        direction(K::GamepadRightStickRight,axis.rightX);
        direction(K::GamepadRightStickUp,-axis.rightY);
        direction(K::GamepadRightStickDown,axis.rightY);
        direction(K::GamepadDpadLeft,-axis.hatX);
        direction(K::GamepadDpadRight,axis.hatX);
        direction(K::GamepadDpadUp,-axis.hatY);
        direction(K::GamepadDpadDown,axis.hatY);
        direction(K::GamepadLeftTrigger,axis.triggerLeft);
        direction(K::GamepadRightTrigger,axis.triggerRight);
    }
};

} } // namespace Caver::AndroidInput
#endif
#endif
