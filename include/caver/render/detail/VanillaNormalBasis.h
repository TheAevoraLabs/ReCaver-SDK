// Shared Pro Vanilla normal matrix. Preserve true inverse magnitude: the
// shader's legacy rescale and .001 fallback threshold depend on it.
#pragma once
#include <algorithm>
#include <cmath>
#include <limits>

namespace Caver { namespace Render {

// Input: column-major 4x4 model-view. Output: three tightly packed columns
// of inverse(transpose(mat3(modelView))). Zero means deterministic +Z shader
// fallback. The double intermediate avoids overflow/underflow of cofactors
// for ordinary nonuniform and reflected transforms.
inline bool VanillaNormalBasis(const float* m, float* basis) {
    std::fill(basis, basis + 9, 0.f);
    double a[3][3];
    double lengths[3]{};
    for (int col = 0; col < 3; ++col) {
        for (int row = 0; row < 3; ++row) {
            const double value = m[col * 4 + row];
            if (!std::isfinite(value)) return false;
            a[col][row] = value;
            lengths[col] += value * value;
        }
        lengths[col] = std::sqrt(lengths[col]);
        if (lengths[col] == 0.0) return false;
    }
    double c[3][3];
    for (int col = 0; col < 3; ++col) {
        const auto& u = a[(col + 1) % 3];
        const auto& v = a[(col + 2) % 3];
        c[col][0] = u[1] * v[2] - u[2] * v[1];
        c[col][1] = u[2] * v[0] - u[0] * v[2];
        c[col][2] = u[0] * v[1] - u[1] * v[0];
    }
    const double det = a[0][0] * c[0][0] + a[0][1] * c[0][1] + a[0][2] * c[0][2];
    // Relative test: uniformly small transforms and nonuniform diagonal
    // scaling are valid. Reject genuinely ill-conditioned column angles.
    const double volume = lengths[0] * lengths[1] * lengths[2];
    if (!std::isfinite(det) || std::abs(det) <= volume * 1e-12) return false;
    const double invDet = 1.0 / det;
    float candidate[9];
    for (int col = 0; col < 3; ++col)
        for (int row = 0; row < 3; ++row) {
            const double value = c[col][row] * invDet;
            if (!std::isfinite(value) || std::abs(value) > std::numeric_limits<float>::max())
                return false;
            candidate[col * 3 + row] = static_cast<float>(value);
        }
    std::copy(candidate, candidate + 9, basis);
    return true;
}

}} // namespace Caver::Render
