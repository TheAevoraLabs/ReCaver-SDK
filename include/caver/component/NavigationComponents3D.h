#pragma once

#include "Component.h"
#include "../navigation/Navigation3D.h"

namespace Caver {
class Body3DComponent;
class World3DSession;
NavigationProfile3D NavigationProfileForBody(const Body3DComponent& body);

class NavigationAgent3DComponent : public Component {
public:
    static NavigationAgent3DComponent* Create() { return new NavigationAgent3DComponent; }
    static long Interface() { return (long)(void*)&Interface; }
    NavigationAgent3DComponent* Clone() const override;
    bool ImplementsInterface(long id) override;
    void LoadFromProtobufMessage(const Proto::Component& message) override;
    void SaveToProtobufMessage(Proto::Component* message) const override;

    bool ShouldSave() override { return true; }
    std::string className() const override { return "NavigationAgent3D"; }

    bool Enabled() const { return enabled_; }
    bool SetDestination(const Vector3& position);
    bool RequiresUpdate() const override { return true; }
    void RegisterInterfaces(ComponentManager* manager) override;
    void Update(float deltaTime) override;
    Vector3 Steering(Body3DComponent& body, float speed, float deltaTime);
    bool HasDestination() const { return hasGoal_; }
    const Vector3& Destination() const { return goal_; }
    void ClearDestination();
    NavigationStatus3D Status() const { return status_; }
    float RepathInterval() const { return repathInterval_; }
    float ArrivalRadius() const { return arrivalRadius_; }
    void RecordStatus(NavigationStatus3D status) { status_ = status; }
private:
    bool enabled_ = true;
    bool hasGoal_ = false;
    float repathInterval_ = 0.45f;
    float arrivalRadius_ = 6.0f;
    Vector3 goal_{0, 0, 0};
    NavigationStatus3D status_ = NavigationStatus3D::Unavailable;
    std::vector<Vector3> waypoints_;
    size_t waypoint_ = 0;
    uint64_t regionRevision_ = 0;
    float retryIn_ = 0;
    bool driving_ = false;
};

class NavigationRegion3DComponent : public Component {
public:
    static NavigationRegion3DComponent* Create() { return new NavigationRegion3DComponent; }
    static long Interface() { return (long)(void*)&Interface; }
    NavigationRegion3DComponent* Clone() const override;
    bool ImplementsInterface(long id) override;
    void RegisterInterfaces(ComponentManager* manager) override;
    void LoadFromProtobufMessage(const Proto::Component& message) override;
    void SaveToProtobufMessage(Proto::Component* message) const override;
    bool ShouldSave() override { return true; }
    std::string className() const override { return "NavigationRegion3D"; }
    void Attach(World3DSession& world) const;
private:
    std::string asset_;
    bool enabled_ = true;
};
} // namespace Caver
