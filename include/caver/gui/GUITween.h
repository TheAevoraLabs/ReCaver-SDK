#ifndef CAVER_GUITWEEN_H
#define CAVER_GUITWEEN_H

#include <vector>
#include <functional>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/make_shared.hpp>
#include "GUIEasings.h"
#include "../core/Color.h"
#include "../core/Rectangle.h"
#include "../core/Vector2.h"

namespace Caver {

class GUIView;

class GUITween {
public:
    enum class DataType {
        Float,
        Vector2D,
        ColorRGBA,
        Custom
    };

    GUITween();
    ~GUITween();

    // Configuration
    GUITween& SetDuration(float duration);
    GUITween& SetDelay(float delay);
    GUITween& SetEase(Ease::Type ease);
    GUITween& SetLoop(int loopCount = -1); // -1: infinite
    GUITween& SetPingPong(bool pingPong);
    GUITween& SetTarget(void* target);

    // Callbacks
    GUITween& OnUpdate(const std::function<void(float)>& callback);
    GUITween& OnFinished(const std::function<void()>& callback);

    // Track setup
    void AnimateFloat(float start, float end, const std::function<void(float)>& setter);
    void AnimateVector2(const Vector2& start, const Vector2& end, const std::function<void(const Vector2&)>& setter);
    void AnimateColor(const Color& start, const Color& end, const std::function<void(const Color&)>& setter);
    void AnimateProgress(const std::function<void(float)>& setter);

    // Control
    void Start();
    void Pause();
    void Resume();
    void Kill();
    bool IsRunning() const { return m_running; }
    bool IsFinished() const { return m_finished; }
    void* Target() const { return m_target; }

    // Stepping
    void Update(float dt);

    // Convenience factory methods
    static boost::shared_ptr<GUITween> To(
        float from, float to, float duration,
        const std::function<void(float)>& setter,
        Ease::Type ease = Ease::Type::QuadOut);

    static boost::shared_ptr<GUITween> To(
        const Vector2& from, const Vector2& to, float duration,
        const std::function<void(const Vector2&)>& setter,
        Ease::Type ease = Ease::Type::QuadOut);

    static boost::shared_ptr<GUITween> To(
        const Color& from, const Color& to, float duration,
        const std::function<void(const Color&)>& setter,
        Ease::Type ease = Ease::Type::QuadOut);

    // View specific shortcuts
    static boost::shared_ptr<GUITween> TweenPosition(
        GUIView* view, const Vector2& to, float duration,
        Ease::Type ease = Ease::Type::QuadOut);

    static boost::shared_ptr<GUITween> TweenSize(
        GUIView* view, const Vector2& to, float duration,
        Ease::Type ease = Ease::Type::QuadOut);

    static boost::shared_ptr<GUITween> TweenBounds(
        GUIView* view, const Rectangle& to, float duration,
        Ease::Type ease = Ease::Type::QuadOut);

    static void KillTweensOf(void* target);

private:
    DataType m_type;
    float m_duration;
    float m_delay;
    float m_elapsed;
    Ease::Type m_ease;
    int m_loopCount;
    int m_currentLoop;
    bool m_pingPong;
    bool m_isReverse;
    bool m_running;
    bool m_finished;
    void* m_target;

    // Float track
    float m_floatStart;
    float m_floatEnd;
    std::function<void(float)> m_floatSetter;

    // Vector2 track
    Vector2 m_vec2Start;
    Vector2 m_vec2End;
    std::function<void(const Vector2&)> m_vec2Setter;

    // Color track
    Color m_colorStart;
    Color m_colorEnd;
    std::function<void(const Color&)> m_colorSetter;

    // Progress track
    std::function<void(float)> m_progressSetter;

    // Callbacks
    std::function<void(float)> m_onUpdate;
    std::function<void()> m_onFinished;
};

class GUITweenManager {
public:
    static GUITweenManager& Instance();

    void RegisterTween(const boost::shared_ptr<GUITween>& tween);
    void KillTweensOf(void* target);
    void KillAll();
    void Update(float dt);
    size_t ActiveCount() const { return m_tweens.size(); }

private:
    GUITweenManager();
    ~GUITweenManager();
    std::vector<boost::shared_ptr<GUITween> > m_tweens;
    std::vector<boost::shared_ptr<GUITween> > m_pendingTweens;
    bool m_isUpdating;
};

} // namespace Caver

#endif // CAVER_GUITWEEN_H
