#ifndef CAVER_TRIGGER3DCOMPONENT_H
#define CAVER_TRIGGER3DCOMPONENT_H

#include "Component.h"
#include "../core/Vector3.h"
#include "../scripting/Program.h"

#include <functional>
#include <string>
#include <vector>

namespace Caver {

class SceneObject;

class Trigger3DComponent : public Component {
public:
    Trigger3DComponent();
    virtual ~Trigger3DComponent();

    static Trigger3DComponent* Create();
    static long Interface();

    virtual Trigger3DComponent* Clone() const override;
    void InitWithComponent(const Trigger3DComponent* other);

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

    void SetRadius(float radius) { m_radius = radius; m_useBox = false; }
    float GetRadius() const { return m_radius; }

    void SetHalfExtents(const Vector3& halfExtents) { m_halfExtents = halfExtents; m_useBox = true; }
    Vector3 GetHalfExtents() const { return m_halfExtents; }

    void SetUseBox(bool useBox) { m_useBox = useBox; }
    bool IsUsingBox() const { return m_useBox; }

    void SetTargetTag(const std::string& tag) { m_targetTag = tag; }
    const std::string& GetTargetTag() const { return m_targetTag; }

    void SetOneShot(bool oneShot) { m_oneShot = oneShot; }
    bool IsOneShot() const { return m_oneShot; }
    bool HasTriggered() const { return m_triggered; }
    void ResetTrigger() { m_triggered = false; m_insideObjects.clear(); }

    void SetMessageIds(int enterMsg, int exitMsg) { m_enterMessage = enterMsg; m_exitMessage = exitMsg; }
    void SetMessageTargetId(const std::string& targetId) { m_messageTargetId = targetId; }

    void SetOnEnterCallback(std::function<void(SceneObject*)> cb) { m_onEnterCallback = cb; }
    void SetOnExitCallback(std::function<void(SceneObject*)> cb) { m_onExitCallback = cb; }

    Program m_onEnter;
    Program m_onExit;

private:
    bool MatchesTarget(SceneObject* obj) const;
    void FireEnter(SceneObject* obj);
    void FireExit(SceneObject* obj);
    void ExecuteProgram(const Program& prog, SceneObject* other);

    float m_radius;
    Vector3 m_halfExtents;
    bool m_useBox;
    std::string m_targetTag;
    bool m_oneShot;
    bool m_triggered;

    int m_enterMessage;
    int m_exitMessage;
    std::string m_messageTargetId;

    std::vector<boost::intrusive_ptr<SceneObject>> m_insideObjects;
    std::function<void(SceneObject*)> m_onEnterCallback;
    std::function<void(SceneObject*)> m_onExitCallback;
};

} // namespace Caver

#endif // CAVER_TRIGGER3DCOMPONENT_H
