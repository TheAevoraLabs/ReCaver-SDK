// Quantum Creeper / Aevora Labs
// PreviewSceneView: Lightweight, pure visual 3D preview view for GUI presentation.
// Designed to replace heavy SceneView instances for profile panels, character previews,
// store items, and HUD elements without Box2D physics, scripts, or scene overhead.
#ifndef CAVER_PREVIEWSCENEVIEW_H
#define CAVER_PREVIEWSCENEVIEW_H

#include <string>
#include <vector>
#include <boost/intrusive_ptr.hpp>
#include <boost/shared_ptr.hpp>

#include "GUIView.h"
#include "HeroEquipmentManager.h"
#include "../scene/CameraController.h"
#include "../core/FloatColor.h"
#include "../core/Matrix4.h"
#include "../core/Vector3.h"

namespace Caver {

namespace Proto {
class Decoration;
}

class AnimKeysNode;
class FWTouch;
class GameState;
class KeyframeAnimation;
class Model;
class ModelInstance;
class PlayerProfile;
class Scene;
class SceneObject;

class PreviewSceneView : public GUIView {
public:
    struct Attachment {
        boost::shared_ptr<ModelInstance> instance;
        boost::shared_ptr<const Model> model;
        std::string modelName;
        std::string boneName;
        int boneIndex;
        Matrix4 localOffset;
    };

    PreviewSceneView();
    ~PreviewSceneView() override;

    void Update(float deltaTime) override;
    void DrawRect(RenderingContext* context, const Rectangle& rect,
                  const Matrix4& transform) override;
    void LayoutSubviews() override;

    // Interactive Touch / Mouse Drag Handling
    void TouchBegan(const FWTouch& touch) override;
    void TouchMoved(const FWTouch& touch) override;
    void TouchEnded(const FWTouch& touch) override;
    void TouchCancelled(const FWTouch& touch) override;

    // High-Level Configuration
    void ConfigureHeroFromProfile(const boost::shared_ptr<PlayerProfile>& profile);
    void ConfigureHeroFromGameState(const boost::shared_ptr<GameState>& state);
    void ConfigureHero(const std::string& armorItemName,
                      const std::string& weaponItemName,
                      const std::string& weaponTrinketName = "",
                      const std::string& armorTrinketName = "");

    // Procedural Model & Attachment Setup
    void SetBaseModel(const std::string& modelName,
                      const std::string& animName = "hiro_stand");
    void AttachWeaponModel(const std::string& weaponName,
                           const std::string& boneName = "BoneRightWeapon");
    void ClearAttachments();

    // Turntable & Camera Controls
    void SetTurntableEnabled(bool enabled, float speed = 0.4f);
    void SetTurntableSway(float swingRadians, float baseAngleRadians);
    void SetTurntableAngle(float angleRadians);
    float TurntableAngle() const { return m_turntableAngle; }

    void SetCamera(const Vector3& eye, const Vector3& target,
                   float fovRadians = 0.34906584f);
    void SetBackgroundColor(const FloatColor& color);

    // Protobuf Decoration (.deco) Integration
    bool LoadFromDecoFile(const std::string& filePath);
    bool InitWithDecoration(const Caver::Proto::Decoration& deco);

private:
    void EnsureAnimationEvaluated();
    void InitScene();
    float PhaseForTurntableAngle(float angleRadians) const;

    boost::shared_ptr<Scene> m_scene;
    boost::intrusive_ptr<SceneObject> m_heroObject;
    HeroEquipmentManager m_equipmentManager;
    CameraController m_cameraController;

    boost::shared_ptr<ModelInstance> m_baseInstance;
    boost::shared_ptr<const Model> m_baseModel;
    boost::intrusive_ptr<AnimKeysNode> m_animNode;
    boost::shared_ptr<const KeyframeAnimation> m_animation;

    std::string m_baseModelName;
    std::string m_animName;
    std::vector<Attachment> m_attachments;

    Vector3 m_cameraEye;
    Vector3 m_cameraTarget;
    Vector3 m_cameraUp;
    float m_cameraFov;
    float m_nearClip;
    float m_farClip;

    bool m_turntableEnabled;
    float m_turntableSpeed;
    float m_turntableAngle;
    bool m_turntableSway;
    float m_turntableBaseAngle;
    float m_turntableSwing;
    float m_turntablePhase;
    float m_spinVelocity;
    bool m_isDragging;
    float m_lastTouchX;

    Vector3 m_lightDirection;
    FloatColor m_lightDiffuse;
    FloatColor m_lightAmbient;
    FloatColor m_backgroundColor;
    bool m_hasBackground;
    bool m_depthTestEnabled;
};

} // namespace Caver

#endif // CAVER_PREVIEWSCENEVIEW_H
