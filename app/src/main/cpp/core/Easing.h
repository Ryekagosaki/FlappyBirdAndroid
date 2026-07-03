#pragma once

#include <functional>
#include <vector>
#include <chrono>
#include "MathTypes.h"

enum class EasingType {
    Linear,
    QuadraticIn,
    QuadraticOut,
    QuadraticInOut,
    CubicIn,
    CubicOut,
    CubicInOut,
    QuarticIn,
    QuarticOut,
    QuarticInOut,
    QuinticIn,
    QuinticOut,
    QuinticInOut,
    SineIn,
    SineOut,
    SineInOut,
    ElasticIn,
    ElasticOut,
    ElasticInOut,
    BounceIn,
    BounceOut,
    BounceInOut
};

namespace Easing {

inline float linear(float t) { return t; }

inline float quadraticIn(float t) { return t * t; }
inline float quadraticOut(float t) { return t * (2.0f - t); }
inline float quadraticInOut(float t) {
    if (t < 0.5f) return 2.0f * t * t;
    return -1.0f + (4.0f - 2.0f * t) * t;
}

inline float cubicIn(float t) { return t * t * t; }
inline float cubicOut(float t) { float f = t - 1.0f; return f * f * f + 1.0f; }
inline float cubicInOut(float t) {
    if (t < 0.5f) return 4.0f * t * t * t;
    float f = t - 1.0f;
    return 1.0f + f * f * f * 4.0f;
}

inline float quarticIn(float t) { float t2 = t * t; return t2 * t2; }
inline float quarticOut(float t) { float f = t - 1.0f; return 1.0f - f * f * f * (2.0f - t); }
inline float quarticInOut(float t) {
    if (t < 0.5f) return 8.0f * t * t * t * t;
    float f = t - 1.0f;
    return 1.0f - f * f * f * f * 0.5f;
}

inline float quinticIn(float t) { return t * t * t * t * t; }
inline float quinticOut(float t) { float f = t - 1.0f; return f * f * f * f * f + 1.0f; }
inline float quinticInOut(float t) {
    if (t < 0.5f) return 16.0f * t * t * t * t * t;
    float f = t - 1.0f;
    return 1.0f + f * f * f * f * f * 0.5f;
}

inline float sineIn(float t) { return 1.0f - std::cos(t * 1.57079632679f); }
inline float sineOut(float t) { return std::sin(t * 1.57079632679f); }
inline float sineInOut(float t) { return -0.5f * (std::cos(3.14159265359f * t) - 1.0f); }

inline float elasticIn(float t) {
    if (t == 0.0f || t == 1.0f) return t;
    float p = 0.3f;
    float s = p / 3.14159265359f * std::asin(1.0f);
    return -(std::pow(2.0f, 10.0f * (t - 1.0f)) * std::sin((t - 1.0f - s) * 6.28318530718f / p));
}

inline float elasticOut(float t) {
    if (t == 0.0f || t == 1.0f) return t;
    float p = 0.3f;
    float s = p / 3.14159265359f * std::asin(1.0f);
    return std::pow(2.0f, -10.0f * t) * std::sin((t - s) * 6.28318530718f / p) + 1.0f;
}

inline float bounceOut(float t) {
    if (t < 0.363636f) return 7.5625f * t * t;
    else if (t < 0.727272f) {
        t -= 0.527272f;
        return 7.5625f * t * t + 0.75f;
    }
    else if (t < 0.927272f) {
        t -= 0.818181f;
        return 7.5625f * t * t + 0.9375f;
    }
    else {
        t -= 0.987583f;
        return 7.5625f * t * t + 0.984375f;
    }
}

inline float bounceIn(float t) { return 1.0f - bounceOut(1.0f - t); }
inline float bounceInOut(float t) {
    if (t < 0.5f) return bounceIn(t * 2.0f) * 0.5f;
    return bounceOut(t * 2.0f - 1.0f) * 0.5f + 0.5f;
}

inline float ease(EasingType type, float t) {
    switch (type) {
        case EasingType::Linear: return linear(t);
        case EasingType::QuadraticIn: return quadraticIn(t);
        case EasingType::QuadraticOut: return quadraticOut(t);
        case EasingType::QuadraticInOut: return quadraticInOut(t);
        case EasingType::CubicIn: return cubicIn(t);
        case EasingType::CubicOut: return cubicOut(t);
        case EasingType::CubicInOut: return cubicInOut(t);
        case EasingType::QuarticIn: return quarticIn(t);
        case EasingType::QuarticOut: return quarticOut(t);
        case EasingType::QuarticInOut: return quarticInOut(t);
        case EasingType::QuinticIn: return quinticIn(t);
        case EasingType::QuinticOut: return quinticOut(t);
        case EasingType::QuinticInOut: return quinticInOut(t);
        case EasingType::SineIn: return sineIn(t);
        case EasingType::SineOut: return sineOut(t);
        case EasingType::SineInOut: return sineInOut(t);
        case EasingType::ElasticIn: return elasticIn(t);
        case EasingType::ElasticOut: return elasticOut(t);
        case EasingType::ElasticInOut: return elasticIn(t);
        case EasingType::BounceIn: return bounceIn(t);
        case EasingType::BounceOut: return bounceOut(t);
        case EasingType::BounceInOut: return bounceInOut(t);
        default: return t;
    }
}

} // namespace Easing

class Tween {
public:
    Tween() = default;
    
    void start(float from, float to, float duration, EasingType type) {
        startValue = from;
        endValue = to;
        this->duration = duration;
        easing = type;
        elapsed = 0.0f;
        active = true;
    }
    
    void update(float dt) {
        if (!active) return;
        elapsed += dt;
        if (elapsed >= duration) {
            elapsed = duration;
            active = false;
            if (onComplete) onComplete();
        }
        float t = elapsed / duration;
        float eased = Easing::ease(easing, t);
        float current = startValue + (endValue - startValue) * eased;
        if (onUpdate) onUpdate(current);
    }
    
    bool isActive() const { return active; }
    float getProgress() const { return duration > 0 ? elapsed / duration : 1.0f; }
    
    float startValue = 0.0f;
    float endValue = 1.0f;
    float duration = 1.0f;
    float elapsed = 0.0f;
    EasingType easing = EasingType::Linear;
    bool active = false;
    std::function<void(float)> onUpdate;
    std::function<void()> onComplete;
};

class TweenManager {
public:
    void addTween(Tween tween) { tweens_.push_back(std::move(tween)); }
    void update(float dt) {
        for (auto& tween : tweens_) {
            tween.update(dt);
        }
        tweens_.erase(std::remove_if(tweens_.begin(), tweens_.end(),
            [](const Tween& t) { return !t.isActive(); }), tweens_.end());
    }
    
private:
    std::vector<Tween> tweens_;
};