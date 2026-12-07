#ifndef CAVER_WORLDMESHCOMPONENT_H
#define CAVER_WORLDMESHCOMPONENT_H

#include "Component.h"
#include "../core/FloatColor.h"
#include "../core/Matrix4.h"
#include "../core/Rectangle.h"
#include "../core/Vector2.h"
#include "../core/Vector3.h"
#include "../render/WorldMeshAsset.h"
#include <boost/shared_ptr.hpp>
#include <memory>
#include <string>
#include <vector>

namespace Caver {

class RenderingContext;
class MeshRenderStream;

class WorldMeshComponent : public Component {
public:
    WorldMeshComponent();
    virtual ~WorldMeshComponent();

    static WorldMeshComponent* Create();
    static long Interface();

    Component* Clone() const override;
    bool ShouldSave() override;
    bool IsVisualComponent() const override;
    bool HasBounds() const override;
    Rectangle localAABB() const override;
    float minDepth() const override;
    float maxDepth() const override;
    bool ImplementsInterface(long interfaceId) override;
    void RegisterInterfaces(ComponentManager* manager) override;
    std::string className() const override;

    using Component::InitWithComponent;
    void InitWithComponent(const WorldMeshComponent* other);
    void Prepare() override;

    void LoadFromProtobufMessage(const Proto::Component& message) override;
    void SaveToProtobufMessage(Proto::Component* message) const override;

    void GetBindings(std::vector<Binding>* bindings) override;
    void GetEnumValuesForBindedProperty(
        int property, std::vector<BindingValue>* values) override;
    BindingValue ValueForBindedProperty(int property) override;
    void SetValueForBindedProperty(int property,
                                   const BindingValue& value) override;
    void PerformBindedAction(int action) override;

    // Template linking vs local static ownership
    bool IsLinkedTemplate() const { return m_linked; }
    const std::string& TemplateName() const { return m_templateName; }
    const std::string& LocalWMeshPath() const { return m_localWmeshPath; }

    void SetTemplateName(const std::string& templateName);
    void SetSharedAsset(const boost::shared_ptr<WorldMeshAsset>& asset,
                        const std::string& templateName = "");
    void SetLocalAsset(const boost::shared_ptr<WorldMeshAsset>& asset,
                       const std::string& localWmeshPath = "");

    boost::shared_ptr<WorldMeshAsset> Asset() const;

    bool UnlinkTemplate();
    bool RelinkTemplate();

    bool SaveLocalWMesh(const std::string& path);
    bool LoadLocalWMesh(const std::string& path);

    void RebuildCollision();

    const FloatColor& Tint() const { return m_tint; }
    void SetTint(const FloatColor& tint) { m_tint = tint; }

    const Vector2& UVScale() const { return m_uvScale; }
    void SetUVScale(const Vector2& scale);

    bool IsVisible() const { return m_visible; }
    void SetVisible(bool visible) { m_visible = visible; }

    bool IsCollisionEnabled() const { return m_collisionEnabled; }
    void SetCollisionEnabled(bool enabled) { m_collisionEnabled = enabled; }

    void Draw(RenderingContext* context, const Matrix4& matrix) const;
#if defined(RUBY_CAVER) && RUBY_CAVER && defined(CAVER_DESKTOP_EXPERIMENTAL)
    void DrawEditor(RenderingContext* context, const Matrix4& matrix, bool ids,
                    const std::vector<int>* excluded = nullptr) const;
#endif
    void Draw(RenderingContext* context, const Rectangle& /*rect*/,
              const Matrix4& matrix) const {
        Draw(context, matrix);
    }

#if defined(RUBY_CAVER) && RUBY_CAVER
    bool TranslateVertex(size_t submeshIndex, size_t vertexIndex,
                         const Vector3& delta);
    bool SetVertexPosition(size_t submeshIndex, size_t vertexIndex,
                           const Vector3& pos);
    bool ExtrudeSubmeshFace(size_t submeshIndex, uint32_t triIndex,
                            float distance);
    bool SetMaterialTexture(size_t materialIndex,
                            const std::string& textureName);
    bool SetMaterialTint(size_t materialIndex, const FloatColor& tint);
    bool SetMaterialUVScale(size_t materialIndex, const Vector2& uvScale);
    bool ScaleSubmeshUVs(size_t submeshIndex, const Vector2& scale,
                         const Vector2& offset = Vector2(0.0f, 0.0f));
#endif

private:
    void SyncBoundsFromAsset();
    boost::shared_ptr<WorldMeshAsset> MutableLocalAsset();

    bool m_linked;
    bool m_visible;
    bool m_collisionEnabled;
    std::string m_templateName;
    std::string m_localWmeshPath;
    boost::shared_ptr<WorldMeshAsset> m_sharedAsset;
    boost::shared_ptr<WorldMeshAsset> m_localAsset;
    FloatColor m_tint;
    Vector2 m_uvScale;
    Rectangle m_localAABB;
    float m_minDepth;
    float m_maxDepth;
#if !defined(CAVER_ORIGINAL) && (defined(CAVER_DESKTOP_EXPERIMENTAL) || defined(CAVER_VULKAN))
    mutable std::shared_ptr<MeshRenderStream> m_renderStream;
    mutable RenderingContext* m_renderStreamContext = nullptr;
    mutable bool m_renderStreamDirty = false;
#endif
};

} // namespace Caver

#endif // CAVER_WORLDMESHCOMPONENT_H
