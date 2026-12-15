#ifndef CAVER_ANIMATIONCOMPONENT_H
#define CAVER_ANIMATIONCOMPONENT_H

#include "Component.h"

namespace Caver {

class AnimNode;

class AnimationComponent : public Component {
public:
    static std::string ClassName();
    static long Interface();

#if defined(__ANDROID__)
    [[gnu::used]]
#endif
    AnimationComponent() = default;
#if defined(__ANDROID__)
    [[gnu::used]]
#endif
    ~AnimationComponent() override = default;
#if defined(__ANDROID__)
    [[gnu::used]]
#endif
    bool ImplementsInterface(long interfaceId) override { return interfaceId == Interface(); }
#if defined(__ANDROID__)
    [[gnu::used]]
#endif
    void RegisterInterfaces(ComponentManager* manager) override {
        RegisterInterface(manager, Interface());
        Component::RegisterInterfaces(manager);
    }
#if defined(__ANDROID__)
    [[gnu::used]]
#endif
    std::string className() const override { return ClassName(); }
    // Stock primary vtable slot 33; concrete components return typed nodes.
    virtual AnimNode* animationNode() = 0;
};

} // namespace Caver

#endif // CAVER_ANIMATIONCOMPONENT_H
