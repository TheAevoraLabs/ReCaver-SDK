#pragma once

#include "../core/Matrix4.h"

#include <cmath>

namespace Caver {

// Conservative side-plane test for bounds in a continuously moving view.
inline bool MeshStreamBoundsVisible(const Matrix4& clip, const float* lower,
                                    const float* upper, float margin = 1.05f) {
    for (int axis = 0; axis < 2; ++axis) {
        for (const float sign : {-1.f, 1.f}) {
            float furthest = margin * clip.m[15] + sign * clip.m[12 + axis];
            for (int component = 0; component < 3; ++component) {
                const float slope = margin * clip.m[component * 4 + 3] +
                    sign * clip.m[component * 4 + axis];
                furthest += slope * (slope > 0.f ? upper[component] : lower[component]);
            }
            if (furthest < 0.f)
                return false;
        }
    }
    return true;
}

} // namespace Caver
