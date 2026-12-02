// SDL3 text input properties, IME area, gamepad rumble, and battery helpers.
// Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_PLATFORM_SDL_SDLINPUTBRIDGE_H
#define CAVER_PLATFORM_SDL_SDLINPUTBRIDGE_H

#if defined(CAVER_DESKTOP) && !defined(CAVER_ORIGINAL) && !defined(__ANDROID__)

#include <cstdint>

struct SDL_Gamepad;
struct SDL_Window;

namespace Caver {
namespace Platform {
namespace SDL {

bool StartTextInput(SDL_Window* win, int type, int x, int y, int w, int h, int cursorOffset);
bool StopTextInput(SDL_Window* win);

bool RumbleGamepad(SDL_Gamepad* pad, float lowFreq, float highFreq, uint32_t durationMs);
bool RumbleGamepadTriggers(SDL_Gamepad* pad, float left, float right, uint32_t durationMs);
int GetGamepadBatteryPercent(SDL_Gamepad* pad);

} // namespace SDL
} // namespace Platform
} // namespace Caver

#endif // CAVER_DESKTOP && !CAVER_ORIGINAL && !__ANDROID__

#endif // CAVER_PLATFORM_SDL_SDLINPUTBRIDGE_H
