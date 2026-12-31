#ifndef CAVER_OVERLAYFLASHSTATE_H
#define CAVER_OVERLAYFLASHSTATE_H

#include <cmath>
#include "../core/Color.h"

namespace Caver {
// ARM64 0x49426c / ARMv7 0x3471d0: original flash clock and pulse.
// Kept separate so native ARMv7 can retain its already published class size.
struct OverlayFlashState {
    float elapsed = 0.0f;
    float intensity = 0.0f;
    float remaining = 0.0f;
    void FlashOnce() { elapsed = 0.2f; remaining = 0.4f; }
    void ResetPhase() { elapsed = 0.0f; intensity = 0.0f; }
    void Update(float dt) {
        if (remaining > 0.0f) {
            remaining -= dt;
            if (remaining < 0.0f) remaining = 0.0f;
        }
        elapsed += dt;
        const float phase = static_cast<float>(elapsed * 6.28318531 * 1.25 - 1.57079633);
        intensity = std::sin(phase) * 0.5f + 0.5f;
    }
    bool IsVisible(bool flashing) const { return flashing || remaining > 0.01f; }
    Color Tint() const {
        if (intensity <= 0.5f)
            return Color(0,0,0,255) * ((0.5f - intensity) * 2.0f * 0.75f);
        return Color(180,180,180,0) * ((intensity - 0.5f) * 2.0f);
    }
};
}
#endif
