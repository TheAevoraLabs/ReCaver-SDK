// Recovered from libswordigo.so (1.4.13) evidence — vtable
// _ZTVN5Caver28AnimationControllerComponentE at 0x619370 (0x178 bytes:
// primary address point 0x619370, IBindable secondary 0x619490,
// IUpdateable secondary 0x6194D0).
//
// sizeof 0xB0 (176 bytes) is proven by:
//   operator new(0xB0u) in Create() @0x350498 and Clone() @0x32D440.
#ifndef CAVER_ANIMATIONCONTROLLERCOMPONENT_H
#define CAVER_ANIMATIONCONTROLLERCOMPONENT_H

#include "caver/core/NativeLayout.h"
#include <string>
#include <vector>
#include <boost/intrusive_ptr.hpp>

#include "Component.h"
#include "ComponentOutlet.h"
#include "KeyframeAnimationComponent.h"
#include "ModelComponent.h"
#include "../animation/AnimKeysNode.h"

namespace Caver {

class AnimBlendNode;

class AnimationControllerComponent : public Component {
public:
    AnimationComponent* defaultAnimation();

    ModelComponent* model();

    static std::string ClassName();
    AnimationControllerComponent();
    virtual ~AnimationControllerComponent();

    static AnimationControllerComponent* Create();
    static long Interface();

    virtual Component* Clone() const;
    void InitWithComponent(const AnimationControllerComponent* other);

    virtual void LoadFromProtobufMessage(const Proto::Component& message);
    virtual void SaveToProtobufMessage(Proto::Component* message) const;
    virtual bool ShouldSave();
    virtual void Prepare();
    // Not virtual: RegisterLibrary is a non-virtual member; keeping it
    // non-virtual preserves BlendToAnimationNode at primary vtable slot 33 (+264).
    void RegisterLibrary();

    virtual void GetBindings(std::vector<Binding>* bindings);
    virtual void GetEnumValuesForBindedProperty(int property, std::vector<BindingValue>* values);
    virtual BindingValue ValueForBindedProperty(int property);
    virtual void SetValueForBindedProperty(int property, const BindingValue& value);
    virtual void PerformBindedAction(int action);

    virtual int componentCategories() const;
    virtual bool ImplementsInterface(long interfaceId);
    virtual void RegisterInterfaces(ComponentManager* manager);
    virtual bool RequiresUpdate() const;
    virtual void Update(float deltaTime);
    virtual std::string className() const;

    virtual void BlendToAnimationNode(const boost::intrusive_ptr<AnimNode>& node, float duration); // primary vtable slot 33 (byte offset 264)
    void SetCurrentAnimation(const boost::intrusive_ptr<AnimKeysNode>& anim, float duration) {
        BlendToAnimationNode(boost::intrusive_ptr<AnimNode>(anim.get()), duration);
    }

    ComponentOutlet<ModelComponent> m_modelOutlet;                       // +104 (24 bytes)
    ComponentOutlet<KeyframeAnimationComponent> m_defaultAnimationOutlet; // +128 (24 bytes)
    union {
        boost::intrusive_ptr<AnimNode> m_currentNode;                        // +152 (8 bytes)
        boost::intrusive_ptr<AnimKeysNode> m_currentAnimation;
    };
    bool m_selfUpdate;                                                   // +160 (1 byte)
    // +161..+167 padding (7 bytes)
    boost::intrusive_ptr<AnimNode> m_currentBlend;                       // +168 (8 bytes)
};

#if defined(CAVER_ORIGINAL)
static_assert(sizeof(AnimationControllerComponent) == CAVER_LAYOUT_VALUE(0xB0, 92), "AnimationControllerComponent sizeof must be 176 bytes");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(AnimationControllerComponent) == CAVER_LAYOUT_VALUE(0xB0, 92), "AnimationControllerComponent sizeof must be 176 bytes");
#endif

} // namespace Caver

#endif // CAVER_ANIMATIONCONTROLLERCOMPONENT_H
