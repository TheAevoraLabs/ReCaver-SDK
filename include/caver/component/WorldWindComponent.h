#ifndef CAVER_COMPONENT_WORLDWINDCOMPONENT_H
#define CAVER_COMPONENT_WORLDWINDCOMPONENT_H

// Per-scene / per-object 3D wind & breeze override component.
// Copyright (c) Quantum Creeper / Aevora Labs.

#include "Component.h"

namespace Caver {

class WorldWindComponent : public Component {
public:
    WorldWindComponent();
    virtual ~WorldWindComponent();

    static long Interface();
    static WorldWindComponent* Create();

    virtual Component* Clone() const override;
    virtual void Update(float deltaTime) override;
    virtual std::string className() const override;
    virtual void GetBindings(std::vector<Binding>* bindings) override;
    virtual BindingValue ValueForBindedProperty(int property) override;
    virtual void SetValueForBindedProperty(int property, const BindingValue& value) override;

    bool m_enabled = true;
    float m_windX = 5.5f;
    float m_windZ = 2.8f;
    float m_gustStrength = 1.0f;
    float m_swayStrength = 0.85f;
    float m_breezeRate = 10.0f;
};

} // namespace Caver

#endif // CAVER_COMPONENT_WORLDWINDCOMPONENT_H
