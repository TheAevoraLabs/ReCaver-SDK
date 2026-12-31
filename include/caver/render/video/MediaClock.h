#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace Caver { namespace Media {
struct PresentationClock {
    double elapsed = 0, origin = 0;
    int64_t first = 0;
    bool anchored = false;
    void Reset() { *this = PresentationClock{}; }
    void Advance(float seconds) {
        if (std::isfinite(seconds) && seconds > 0)
            elapsed += std::min(0.25, static_cast<double>(seconds));
    }
    void Anchor(int64_t pts) {
        if (!anchored) { first = pts; origin = elapsed; anchored = true; }
    }
    bool Due(int64_t pts) const {
        return anchored && elapsed - origin + 0.002 >=
            (static_cast<double>(pts) - static_cast<double>(first)) / 1e6;
    }
};
}} // namespace Caver::Media
