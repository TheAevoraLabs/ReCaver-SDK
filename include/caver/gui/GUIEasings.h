#ifndef CAVER_GUIEASINGS_H
#define CAVER_GUIEASINGS_H

#include <cmath>
#include <algorithm>
#include "../core/Color.h"
#include "../core/Rectangle.h"
#include "../core/Vector2.h"

namespace Caver {
namespace Ease {

enum class Type {
    Linear,
    SineIn,
    SineOut,
    SineInOut,
    QuadIn,
    QuadOut,
    QuadInOut,
    CubicIn,
    CubicOut,
    CubicInOut,
    QuartIn,
    QuartOut,
    QuartInOut,
    ExpoIn,
    ExpoOut,
    ExpoInOut,
    CircIn,
    CircOut,
    CircInOut,
    BackIn,
    BackOut,
    BackInOut,
    BounceIn,
    BounceOut,
    BounceInOut,
    ElasticIn,
    ElasticOut,
    ElasticInOut
};

static const float kPi = 3.14159265358979323846f;

inline float Linear(float t) {
    return t;
}

inline float SineIn(float t) {
    return 1.0f - std::cos(t * (kPi * 0.5f));
}

inline float SineOut(float t) {
    return std::sin(t * (kPi * 0.5f));
}

inline float SineInOut(float t) {
    return -0.5f * (std::cos(kPi * t) - 1.0f);
}

inline float QuadIn(float t) {
    return t * t;
}

inline float QuadOut(float t) {
    return -t * (t - 2.0f);
}

inline float QuadInOut(float t) {
    if (t < 0.5f) return 2.0f * t * t;
    return -2.0f * t * t + 4.0f * t - 1.0f;
}

inline float CubicIn(float t) {
    return t * t * t;
}

inline float CubicOut(float t) {
    float f = t - 1.0f;
    return f * f * f + 1.0f;
}

inline float CubicInOut(float t) {
    if (t < 0.5f) return 4.0f * t * t * t;
    float f = 2.0f * t - 2.0f;
    return 0.5f * f * f * f + 1.0f;
}

inline float QuartIn(float t) {
    return t * t * t * t;
}

inline float QuartOut(float t) {
    float f = t - 1.0f;
    return -(f * f * f * f - 1.0f);
}

inline float QuartInOut(float t) {
    if (t < 0.5f) return 8.0f * t * t * t * t;
    float f = t - 1.0f;
    return -8.0f * f * f * f * f + 1.0f;
}

inline float ExpoIn(float t) {
    return (t <= 0.0f) ? 0.0f : std::pow(2.0f, 10.0f * (t - 1.0f));
}

inline float ExpoOut(float t) {
    return (t >= 1.0f) ? 1.0f : 1.0f - std::pow(2.0f, -10.0f * t);
}

inline float ExpoInOut(float t) {
    if (t <= 0.0f) return 0.0f;
    if (t >= 1.0f) return 1.0f;
    if (t < 0.5f) return 0.5f * std::pow(2.0f, 20.0f * t - 10.0f);
    return 1.0f - 0.5f * std::pow(2.0f, -20.0f * t + 10.0f);
}

inline float CircIn(float t) {
    return 1.0f - std::sqrt(std::max(0.0f, 1.0f - t * t));
}

inline float CircOut(float t) {
    float f = t - 1.0f;
    return std::sqrt(std::max(0.0f, 1.0f - f * f));
}

inline float CircInOut(float t) {
    if (t < 0.5f) {
        return 0.5f * (1.0f - std::sqrt(std::max(0.0f, 1.0f - 4.0f * t * t)));
    }
    float f = 2.0f * t - 2.0f;
    return 0.5f * (std::sqrt(std::max(0.0f, 1.0f - f * f)) + 1.0f);
}

inline float BackIn(float t) {
    const float s = 1.70158f;
    return t * t * ((s + 1.0f) * t - s);
}

inline float BackOut(float t) {
    const float s = 1.70158f;
    float f = t - 1.0f;
    return f * f * ((s + 1.0f) * f + s) + 1.0f;
}

inline float BackInOut(float t) {
    float s = 1.70158f * 1.525f;
    if (t < 0.5f) {
        float f = 2.0f * t;
        return 0.5f * (f * f * ((s + 1.0f) * f - s));
    }
    float f = 2.0f * t - 2.0f;
    return 0.5f * (f * f * ((s + 1.0f) * f + s) + 2.0f);
}

inline float BounceOut(float t) {
    if (t < (1.0f / 2.75f)) {
        return 7.5625f * t * t;
    } else if (t < (2.0f / 2.75f)) {
        float f = t - (1.5f / 2.75f);
        return 7.5625f * f * f + 0.75f;
    } else if (t < (2.5f / 2.75f)) {
        float f = t - (2.25f / 2.75f);
        return 7.5625f * f * f + 0.9375f;
    } else {
        float f = t - (2.625f / 2.75f);
        return 7.5625f * f * f + 0.984375f;
    }
}

inline float BounceIn(float t) {
    return 1.0f - BounceOut(1.0f - t);
}

inline float BounceInOut(float t) {
    if (t < 0.5f) return BounceIn(t * 2.0f) * 0.5f;
    return BounceOut(t * 2.0f - 1.0f) * 0.5f + 0.5f;
}

inline float ElasticIn(float t) {
    if (t <= 0.0f) return 0.0f;
    if (t >= 1.0f) return 1.0f;
    float p = 0.3f;
    float s = p * 0.25f;
    float f = t - 1.0f;
    return -(std::pow(2.0f, 10.0f * f) * std::sin((f - s) * (2.0f * kPi) / p));
}

inline float ElasticOut(float t) {
    if (t <= 0.0f) return 0.0f;
    if (t >= 1.0f) return 1.0f;
    float p = 0.3f;
    float s = p * 0.25f;
    return std::pow(2.0f, -10.0f * t) * std::sin((t - s) * (2.0f * kPi) / p) + 1.0f;
}

inline float ElasticInOut(float t) {
    if (t <= 0.0f) return 0.0f;
    if (t >= 1.0f) return 1.0f;
    float p = 0.3f * 1.5f;
    float s = p * 0.25f;
    if (t < 0.5f) {
        float f = 2.0f * t - 1.0f;
        return -0.5f * (std::pow(2.0f, 10.0f * f) * std::sin((f - s) * (2.0f * kPi) / p));
    }
    float f = 2.0f * t - 1.0f;
    return 0.5f * (std::pow(2.0f, -10.0f * f) * std::sin((f - s) * (2.0f * kPi) / p)) + 1.0f;
}

inline float Evaluate(Type type, float t) {
    t = std::max(0.0f, std::min(1.0f, t));
    switch (type) {
        case Type::Linear:       return Linear(t);
        case Type::SineIn:       return SineIn(t);
        case Type::SineOut:      return SineOut(t);
        case Type::SineInOut:    return SineInOut(t);
        case Type::QuadIn:       return QuadIn(t);
        case Type::QuadOut:      return QuadOut(t);
        case Type::QuadInOut:    return QuadInOut(t);
        case Type::CubicIn:      return CubicIn(t);
        case Type::CubicOut:     return CubicOut(t);
        case Type::CubicInOut:   return CubicInOut(t);
        case Type::QuartIn:      return QuartIn(t);
        case Type::QuartOut:     return QuartOut(t);
        case Type::QuartInOut:   return QuartInOut(t);
        case Type::ExpoIn:       return ExpoIn(t);
        case Type::ExpoOut:      return ExpoOut(t);
        case Type::ExpoInOut:    return ExpoInOut(t);
        case Type::CircIn:       return CircIn(t);
        case Type::CircOut:      return CircOut(t);
        case Type::CircInOut:    return CircInOut(t);
        case Type::BackIn:       return BackIn(t);
        case Type::BackOut:      return BackOut(t);
        case Type::BackInOut:    return BackInOut(t);
        case Type::BounceIn:     return BounceIn(t);
        case Type::BounceOut:    return BounceOut(t);
        case Type::BounceInOut:  return BounceInOut(t);
        case Type::ElasticIn:    return ElasticIn(t);
        case Type::ElasticOut:   return ElasticOut(t);
        case Type::ElasticInOut: return ElasticInOut(t);
        default:                 return t;
    }
}

// Interpolation helpers
template <typename T>
inline T Lerp(const T& a, const T& b, float factor) {
    return a + (b - a) * factor;
}

inline Color Lerp(const Color& a, const Color& b, float factor) {
    if (factor <= 0.0f) return a;
    if (factor >= 1.0f) return b;
    Color out;
    out.r = static_cast<unsigned char>(std::max(0.0f, std::min(255.0f, a.r + (b.r - a.r) * factor)));
    out.g = static_cast<unsigned char>(std::max(0.0f, std::min(255.0f, a.g + (b.g - a.g) * factor)));
    out.b = static_cast<unsigned char>(std::max(0.0f, std::min(255.0f, a.b + (b.b - a.b) * factor)));
    out.a = static_cast<unsigned char>(std::max(0.0f, std::min(255.0f, a.a + (b.a - a.a) * factor)));
    return out;
}

inline Vector2 Lerp(const Vector2& a, const Vector2& b, float factor) {
    return Vector2(a.x + (b.x - a.x) * factor, a.y + (b.y - a.y) * factor);
}

inline Rectangle Lerp(const Rectangle& a, const Rectangle& b, float factor) {
    return Rectangle(
        a.x + (b.x - a.x) * factor,
        a.y + (b.y - a.y) * factor,
        a.width + (b.width - a.width) * factor,
        a.height + (b.height - a.height) * factor
    );
}

} // namespace Ease
} // namespace Caver

#endif // CAVER_GUIEASINGS_H
