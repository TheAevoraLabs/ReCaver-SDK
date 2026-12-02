#ifndef CAVER_GUI_CONTROLS_ANALOG_PAD_H
#define CAVER_GUI_CONTROLS_ANALOG_PAD_H

#include "../../core/Matrix4.h"
#include "../../core/Vector2.h"
#include <cstdint>

namespace Caver {

class RenderingContext;

namespace Controls {

struct AnalogPadState {
    Vector2 defaultCenter = Vector2(0.0f, 0.0f);
    Vector2 center = Vector2(0.0f, 0.0f);
    Vector2 thumbOffset = Vector2(0.0f, 0.0f);
    Vector2 value = Vector2(0.0f, 0.0f);

    float outerRadius = 62.0f;
    float travelRadius = 38.0f;
    float deadzone = 0.12f;
    float intensity = 0.0f;

    std::int64_t fingerId = -1;
    bool active = false;
    bool floating = false;
    bool fastRun = false;
    float pulseTime = 0.0f;
};

void UpdateAnalogPad(AnalogPadState& pad, const Vector2& touchPos);
bool OnAnalogPadTouchDown(AnalogPadState& pad, std::int64_t fingerId, const Vector2& touchPos);
bool OnAnalogPadTouchMove(AnalogPadState& pad, std::int64_t fingerId, const Vector2& touchPos);
bool OnAnalogPadTouchUp(AnalogPadState& pad, std::int64_t fingerId);
void ResetAnalogPad(AnalogPadState& pad);

// Renders the 4-layer Swordigo Fantasy Directional Analog Pad using joy_frame,
// joy_arrows, procedural motion feedback trail, and joy_core.
void DrawAnalogPad(const AnalogPadState& pad, RenderingContext* context,
                   const Matrix4& transform, float opacityScale = 1.0f);

} // namespace Controls
} // namespace Caver

#endif // CAVER_GUI_CONTROLS_ANALOG_PAD_H
