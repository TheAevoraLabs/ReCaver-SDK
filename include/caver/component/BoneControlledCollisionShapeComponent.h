#ifndef CAVER_BONECONTROLLEDCOLLISIONSHAPECOMPONENT_H
#define CAVER_BONECONTROLLEDCOLLISIONSHAPECOMPONENT_H

#include "caver/core/NativeLayout.h"
#include "CollisionShapeComponent.h"
#include "ComponentOutlet.h"
#include "ModelComponent.h"
#include <string>

namespace Caver {

struct BoneInstanceData;
class SkeletonInstance;

class BoneControlledCollisionShapeComponent : public CollisionShapeComponent {
public:
    ModelComponent* controllingModel();

    static std::string ClassName();
    BoneControlledCollisionShapeComponent();
    virtual ~BoneControlledCollisionShapeComponent();
    static BoneControlledCollisionShapeComponent* Create();
    static long Interface();
    virtual BoneControlledCollisionShapeComponent* Clone() const;
    void InitWithComponent(const BoneControlledCollisionShapeComponent* other);
    virtual void LoadFromProtobufMessage(const Proto::Component& message);
    virtual void SaveToProtobufMessage(Proto::Component* message) const;
    virtual bool ShouldSave();
    virtual void GetBindings(std::vector<Binding>* bindings);
    virtual void GetEnumValuesForBindedProperty(int property, std::vector<BindingValue>* values);
    virtual BindingValue ValueForBindedProperty(int property);
    virtual void SetValueForBindedProperty(int property, const BindingValue& value);
    virtual bool ImplementsInterface(long interfaceId);
    virtual void RegisterInterfaces(ComponentManager* manager);
    virtual bool RequiresUpdate() const;
    virtual void Update(float deltaTime);
    virtual void UpdateCollisionShape();
    virtual std::string className() const;

    SkeletonInstance* skeletonInstance();
    BoneInstanceData* BoneForName(const std::string& name);

    ComponentOutlet<ModelComponent> m_modelOutlet; // +504
    std::string m_boneName;                        // +528
    BoneInstanceData* m_bone;                      // +552
    float m_boneDepth;                             // +560
};

// Golden aarch64 NDK-libc++ layout anchor; MSVC STL member sizes differ,
// so this assert is Android/Linux-only (the Windows build is self-consistent
// under MSVC STL and does not claim golden byte-layout parity).
#if defined(CAVER_ORIGINAL)
static_assert(sizeof(BoneControlledCollisionShapeComponent) == CAVER_LAYOUT_VALUE(0x238, 356),
              "BoneControlledCollisionShapeComponent size must be 568 bytes");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(BoneControlledCollisionShapeComponent) == CAVER_LAYOUT_VALUE(0x238, 356),
              "BoneControlledCollisionShapeComponent size must be 568 bytes");
#endif

} // namespace Caver

#endif
