#ifndef CAVER_PLATFORM3DCOMPONENT_H
#define CAVER_PLATFORM3DCOMPONENT_H

#include "Component.h"
#include "Body3DComponent.h"
#include "../core/Vector3.h"
#include "../core/Quaternion.h"

#include <boost/intrusive_ptr.hpp>
#include <string>
#include <vector>

namespace Caver {

class Platform3DComponent : public Component {
public:
    Platform3DComponent();
    virtual ~Platform3DComponent();

    static Platform3DComponent* Create();
    static long Interface();

    virtual Platform3DComponent* Clone() const override;
    void InitWithComponent(const Platform3DComponent* other);

    virtual void LoadFromProtobufMessage(const Proto::Component& message) override;
    virtual void SaveToProtobufMessage(Proto::Component* message) const override;
    virtual bool ShouldSave() override;

    virtual void Prepare() override;
    virtual void FinishLoad() override;

    virtual void GetBindings(std::vector<Binding>* bindings) override;
    virtual void GetEnumValuesForBindedProperty(int property, std::vector<BindingValue>* values) override;
    virtual BindingValue ValueForBindedProperty(int property) override;
    virtual void SetValueForBindedProperty(int property, const BindingValue& value) override;
    virtual void PerformBindedAction(int action) override;

    virtual bool ImplementsInterface(long interfaceId) override;
    virtual void RegisterInterfaces(ComponentManager* manager) override;
    virtual bool RequiresUpdate() const override;
    virtual void Update(float deltaTime) override;
    virtual bool HandleMessage(int message, void* data) override;
    virtual std::string className() const override;

    void SetEndOffset(const Vector3& offset) { m_endOffset = offset; }
    Vector3 GetEndOffset() const { return m_endOffset; }

    void SetSpeed(float speed) { m_speed = speed; }
    float GetSpeed() const { return m_speed; }

    void SetPauseTime(float pauseTime) { m_pauseTime = pauseTime; }
    float GetPauseTime() const { return m_pauseTime; }

    void SetPingPong(bool pingPong) { m_pingPong = pingPong; }
    bool IsPingPong() const { return m_pingPong; }

    void SetAngularVelocity(const Vector3& angVel) { m_angularVelocity = angVel; }
    Vector3 GetAngularVelocity() const { return m_angularVelocity; }

    void SetActive(bool active);
    bool IsActive() const { return m_active; }

    void ResetToStart();

#if !defined(CAVER_ORIGINAL)
    // Runtime platform can park at its initial endpoint before travelling.
    void SetInitialPause(float pause) { if (!m_startCaptured) m_pauseTimer = pause; }
#endif

private:
    Body3DComponent* ResolveKinematicBody();
    void CaptureStart();

    boost::intrusive_ptr<Body3DComponent> m_body;

    Vector3 m_startPos;
    Vector3 m_endOffset;
    Vector3 m_angularVelocity;
    Vector3 m_currentEuler;
    float m_speed;
    float m_pauseTime;
    float m_pauseTimer;
    float m_progress;
    int m_direction;
    bool m_pingPong;
    bool m_active;
    bool m_startCaptured;
    bool m_startOriented = false;
    Quaternion m_startOrientation{0.0f, 0.0f, 0.0f, 1.0f};
};

} // namespace Caver

#endif // CAVER_PLATFORM3DCOMPONENT_H
