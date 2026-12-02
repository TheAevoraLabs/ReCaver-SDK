#ifndef CAVER_INPUT_INPUT_CODE_H
#define CAVER_INPUT_INPUT_CODE_H

// OS-agnostic input code enum for Caver::Input.
// Zero SDL or platform-specific types.
// Credit: Quantum Creeper / Aevora Labs.

#if !defined(CAVER_ORIGINAL)

#include <string>

namespace Caver {
namespace Input {

enum class InputCode : int {
    None = 0,

    // Letters
    KeyA = 1,
    KeyB,
    KeyC,
    KeyD,
    KeyE,
    KeyF,
    KeyG,
    KeyH,
    KeyI,
    KeyJ,
    KeyK,
    KeyL,
    KeyM,
    KeyN,
    KeyO,
    KeyP,
    KeyQ,
    KeyR,
    KeyS,
    KeyT,
    KeyU,
    KeyV,
    KeyW,
    KeyX,
    KeyY,
    KeyZ,

    // Digits
    Key0 = 30,
    Key1,
    Key2,
    Key3,
    Key4,
    Key5,
    Key6,
    Key7,
    Key8,
    Key9,

    // Function keys
    KeyF1 = 50,
    KeyF2,
    KeyF3,
    KeyF4,
    KeyF5,
    KeyF6,
    KeyF7,
    KeyF8,
    KeyF9,
    KeyF10,
    KeyF11,
    KeyF12,

    // Navigation & Arrows
    KeyLeft = 70,
    KeyRight,
    KeyUp,
    KeyDown,
    KeyHome,
    KeyEnd,
    KeyPageUp,
    KeyPageDown,
    KeyInsert,
    KeyDelete,

    // Editing & Control
    KeySpace = 90,
    KeyEnter,
    KeyEscape,
    KeyTab,
    KeyBackspace,
    KeyCapsLock,

    // Punctuation & Symbols
    KeyGrave = 100,
    KeyMinus,
    KeyEquals,
    KeyLeftBracket,
    KeyRightBracket,
    KeyBackslash,
    KeySemicolon,
    KeyApostrophe,
    KeyComma,
    KeyPeriod,
    KeySlash,

    // Modifiers
    KeyLeftShift = 120,
    KeyRightShift,
    KeyLeftCtrl,
    KeyRightCtrl,
    KeyLeftAlt,
    KeyRightAlt,

    // Numpad
    KeyNumpad0 = 140,
    KeyNumpad1,
    KeyNumpad2,
    KeyNumpad3,
    KeyNumpad4,
    KeyNumpad5,
    KeyNumpad6,
    KeyNumpad7,
    KeyNumpad8,
    KeyNumpad9,
    KeyNumpadEnter,
    KeyNumpadPlus,
    KeyNumpadMinus,
    KeyNumpadMultiply,
    KeyNumpadDivide,

    // Mouse
    MouseLeft = 200,
    MouseRight,
    MouseMiddle,
    MouseX1,
    MouseX2,

    // Gamepad Buttons
    GamepadA = 300,
    GamepadB,
    GamepadX,
    GamepadY,
    GamepadLeftShoulder,
    GamepadRightShoulder,
    GamepadLeftTrigger,
    GamepadRightTrigger,
    GamepadBack,
    GamepadStart,
    GamepadGuide,
    GamepadLeftStick,
    GamepadRightStick,
    GamepadDpadUp,
    GamepadDpadDown,
    GamepadDpadLeft,
    GamepadDpadRight,

    // Gamepad Analog Axes (digitalized directions)
    GamepadLeftStickLeft = 330,
    GamepadLeftStickRight,
    GamepadLeftStickUp,
    GamepadLeftStickDown,
    GamepadRightStickLeft,
    GamepadRightStickRight,
    GamepadRightStickUp,
    GamepadRightStickDown
};

const char* InputCodeToCanonicalName(InputCode code);
InputCode InputCodeFromName(const std::string& name);
std::string InputCodeToDisplayLabel(InputCode code);

bool IsKeyboardCode(InputCode code);
bool IsMouseCode(InputCode code);
bool IsGamepadCode(InputCode code);

} // namespace Input
} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)

#endif // CAVER_INPUT_INPUT_CODE_H
