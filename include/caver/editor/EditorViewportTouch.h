#pragma once

// EditorViewportTouch -- mobile-first scene viewport for QQuickFramebufferObject.
// Guard: CAVER_MOBILE_EDITOR (set by the Android CMake target).
// Renders via CaverEngine's native RenderingAPIGLES1 (GLESv1_CM) inside an
// offscreen GLES 1.1 EGLContext + OES FBO, bridged into Qt6's ES 2/3 FBO via
// EGLImageKHR (with glReadPixels -> glTexSubImage2D fallback).
// Attribution: Quantum Creeper / Aevora Labs

#if defined(CAVER_MOBILE_EDITOR) && defined(CAVER_DESKTOP_EXPERIMENTAL)
#error "CAVER_MOBILE_EDITOR and CAVER_DESKTOP_EXPERIMENTAL are mutually exclusive"
#endif

#ifdef CAVER_MOBILE_EDITOR

#include "../core/Vector2.h"
#include "../core/Vector3.h"
#include "EditorSession.h"
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>

namespace Caver {

class RenderingContext;

namespace Editor {

// Touch point identifier (matches Android/Qt touch id).
using TouchId = int;

enum class GizmoMode : int {
    Translate = 0,
    Rotate    = 1,
    Scale     = 2
};

struct CameraState {
    Vector3 pivot   = {0.0f, 0.0f, 0.0f};
    float yawDeg    = 20.0f;
    float pitchDeg  = -15.0f;
    float distance  = 380.0f;
    bool  gameView  = false;
};

// Lightweight orbit camera viewport driven by touch gestures and QML controls.
// All calls must be made on the thread that owns the Qt Quick GL context.
class EditorViewportTouch {
public:
    explicit EditorViewportTouch(EditorSession& session);
    ~EditorViewportTouch();

    EditorViewportTouch(const EditorViewportTouch&) = delete;
    EditorViewportTouch& operator=(const EditorViewportTouch&) = delete;

    // Initialize offscreen GLES 1.1 EGLContext, FBO, and ES 2/3 bridge.
    // Qt's ES 2/3 EGLContext must already be current.
    bool Initialize();

#ifdef CAVER_VULKAN
    // The host configures the Vulkan output before submitting frames.
    RenderingContext* InitializeVulkan();
    bool RenderVulkan(float seconds);
#endif
    bool NeedsContinuousRendering() const;

    // Release all GL/EGL resources.
    void Release();

    // Notify of framebuffer size change.
    void Resize(int width, int height);

    // Report the display density of the surface the viewport is drawn into.
    // Gesture thresholds and orbit speed are authored in device-independent
    // units, so a swipe covers the same visual angle on every density.
    void SetDevicePixelRatio(float ratio);

    // One finished tap, queued for the host UI (selection feedback and
    // double-tap framing). Consumed by the render-thread synchronisation step.
    struct Tap {
        int index = -1;
        bool doubleTap = false;
    };
    bool TakeTap(Tap* tap);

    // Render one frame via GLES 1.1 offscreen FBO and composite into fboId
    // (the QQuickFramebufferObject target FBO on Qt's ES 2/3 context).
    void Render(unsigned int fboId, float seconds);

    // True when EGLImageKHR zero-copy bridge is active (false = glReadPixels fallback).
    bool IsUsingEGLImage() const;

    // ----- Scene Lifecycle -----
    // LoadScene and ReloadSceneBytes upload textures and models, so call them
    // with the viewport's GLES context current (inside Render), never from a
    // host context that does not share objects with it.
    bool LoadScene(const std::string& path, const std::string& resourcesDir);
    // Returns normalized top-left viewport coordinates for an authored point.
    bool ProjectObjectPoint(int index, const Vector3& local, Vector2& screenPoint) const;
    bool LoadDocument(const void* bytes, std::size_t size, const std::string& resourcesDir,
                      bool modelPreview);
    bool SaveScene(const std::string& path) const;
    bool SceneBytes(std::string* bytes) const;
    bool ReloadSceneBytes(const void* bytes, std::size_t size, int requiredModelIndex = -1);
    std::string TemplateBytes(const std::string& name) const;
    void MarkDirty();

    // Run a host task once, on the next Render, with the viewport's own GLES
    // context current and before the scene draws. Hosts use this to load or
    // replace a scene document so texture uploads land in the right context.
    void SetContextTask(std::function<void()> task);
    std::size_t ObjectCount() const;
    std::string ObjectName(int index) const;
    std::string ObjectTemplatePath(int index) const;
    bool IsDirty() const;
    void ClearDirty();

    // ----- Touch API -----
    // id: platform touch pointer id (0..N).
    // x, y: position in viewport pixels (top-left origin).
    void TouchBegin(TouchId id, float x, float y);
    void TouchMove(TouchId id, float x, float y);
    void TouchEnd(TouchId id);
    void CancelTouches();

    // ----- Selection -----
    int Selection() const;
    void SetSelection(int index);
    void Deselect();
    void FocusObject(int index);

    // ----- Transform & Gizmo -----
    GizmoMode GetGizmoMode() const;
    void SetGizmoMode(GizmoMode mode);
    bool GetSelectedTransform(ObjectTransform* outTransform) const;
    bool SetSelectedTransform(const ObjectTransform& transform);
    bool GetObjectTransform(int index, ObjectTransform* outTransform) const;
    bool SetObjectTransform(int index, const ObjectTransform& transform);
    void BeginTransformEdit();
    void EndTransformEdit();
    void NudgeSelected(float dx, float dy, float dz);
    void RotateSelected(float dxDeg, float dyDeg, float dzDeg);
    void ScaleSelected(float scale);
    // Set one rotation axis to an absolute angle (0 = X, 1 = Y, 2 = Z).
    void SetSelectedRotation(int axis, float degrees);

    // ----- Object Identity -----
    bool SetObjectHidden(int index, bool hidden);
    bool IsObjectHidden(int index) const;

    // ----- Camera API -----
    // PanCamera/DollyCamera take the normalised [-1, 1] axes of the on-screen
    // thumb pads, not pixels and not world units. Pan moves along the camera's
    // own right/up vectors; dolly scales the orbit radius.
    void PanCamera(float x, float y);
    void OrbitCamera(float dYawDeg, float dPitchDeg);
    void DollyCamera(float forward);
    void ResetCamera();
    void FrameScene();
    void SetGameView(bool enabled);
    bool IsGameView() const;
    void SetCameraState(const CameraState& state);
    CameraState GetCameraState() const;
    Vector3 CameraPosition() const;
    float CameraYaw() const;
    float CameraPitch() const;
    float CameraDistance() const;

    // ----- Undo / Redo -----
    bool CanUndo() const;
    bool CanRedo() const;
    int Undo();
    int Redo();

    // ----- In-Viewport Simulation -----
    bool Play();
    void Pause();
    void Stop();
    bool IsPlaying() const;
    bool IsSimulating() const;
    void SetGameControl(int button, bool pressed);

    RenderingContext* Context() const;
    EditorSession& Session();
    const EditorSession& Session() const;

private:
    struct State;
    std::unique_ptr<State> state_;
};

} // namespace Editor
} // namespace Caver

#endif // CAVER_MOBILE_EDITOR
