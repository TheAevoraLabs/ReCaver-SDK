#ifndef CAVER_EDITOR_SESSION_H
#define CAVER_EDITOR_SESSION_H

#if defined(RUBY_CAVER) && RUBY_CAVER

#include "../core/Quaternion.h"
#include "../core/Vector3.h"
#include <boost/shared_ptr.hpp>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace Caver {

class Camera;
class RenderingContext;
class Scene;
class SceneObject;
class WorldTemplateRegistry;
struct Matrix4;
struct Rectangle;
enum GameControlButton : int;

namespace Proto { class Component; }

namespace Editor {

bool MeshLodPreviewEnabled();

bool ResizeAuthoredShape(Proto::Component& component, const Rectangle& before, const Rectangle& after);

class ScopedMeshLodPreview {
public:
    explicit ScopedMeshLodPreview(bool enabled);
    ~ScopedMeshLodPreview();
    ScopedMeshLodPreview(const ScopedMeshLodPreview&) = delete;
    ScopedMeshLodPreview& operator=(const ScopedMeshLodPreview&) = delete;

private:
    bool previous_;
};

struct ObjectHandle {
    std::uint64_t generation = 0;
    std::size_t index = 0;
};

struct ObjectTransform {
    Vector3 position;
    float rotation = 0.0f;
    float scale = 1.0f;
    Quaternion orientation{0, 0, 0, 1};
    bool hasOrientation3D = false;
};

// Access from the thread that owns the native viewport and its graphics context.
// Scene and object pointers returned here are borrowed until the next open or stop.
class EditorSession {
public:
    EditorSession();
    ~EditorSession();
    EditorSession(const EditorSession&) = delete;
    EditorSession& operator=(const EditorSession&) = delete;

    void SetResourcesDirectory(std::string directory);
    const std::string& ResourcesDirectory() const;
    bool OpenScene(const std::string& path);
    bool OpenSceneBytes(const void* bytes, std::size_t size, int requiredModelIndex = -1,
                        bool requireModelCollision = false);
    void CloseScene();
    bool SaveScene(const std::string& path) const;
    bool SaveSceneBytes(std::string* bytes) const;

    Scene* GetScene() const;
    const Camera* GetDisplayCamera() const;
    WorldTemplateRegistry* GetWorldTemplateRegistry() const;
    bool GetSpawnCamera(Camera& camera, ObjectHandle* source = nullptr) const;
    bool SetGameCameraPreview(bool enabled);
    bool IsGameCameraPreview() const;
    const SceneObject* PreviewHero() const;
    bool SetPreviewHeroSpawned(bool spawned);
    bool SetPreviewHeroControlled(bool controlled);
    bool IsPreviewHeroControlled() const;
    void ClearPreviewInput();
    bool MovePreviewHero(const Vector3& position);
    void SetPreviewMove(float x, float z);
    void SetViewportCamera(const boost::shared_ptr<Camera>& camera);
    std::size_t ObjectCount() const;
    ObjectHandle ObjectAt(std::size_t index) const;
    SceneObject* FindObject(ObjectHandle handle) const;
    std::string TemplateLibraryPath(ObjectHandle handle) const;
    bool GetObjectTransform(ObjectHandle handle, ObjectTransform* transform) const;
    bool SetObjectTransform(ObjectHandle handle, const ObjectTransform& transform);
    bool SetSceneBounds(const Rectangle& bounds);
    bool SetObjectHidden(ObjectHandle handle, bool hidden);
    bool IsObjectHidden(ObjectHandle handle) const;

    bool Play();
    void Pause();
    void Stop();
    bool IsPlaying() const;
    bool IsSimulating() const;
    bool EvaluateSimulationLua(const std::string& source, std::string& output);
    void SetGameControl(GameControlButton button, bool pressed);
    void Update(float seconds);
    void Draw(RenderingContext& context, const Matrix4& transform);
    void SetMeshLodPreview(bool enabled);
#if defined(CAVER_DESKTOP_EXPERIMENTAL) || defined(CAVER_MOBILE_EDITOR)
    void WithSceneAssets(const std::function<void()>& action);
    bool SetGroundMeshPreview(ObjectHandle handle, const void* bytes, std::size_t size);
    void ClearGroundMeshPreview();
#endif
#ifdef CAVER_DESKTOP_EXPERIMENTAL
    bool ObjectHasGeometry(ObjectHandle handle) const;
    bool IsGroundMeshObject(ObjectHandle handle) const;
    bool CanEditObjectShape(ObjectHandle handle) const;
    bool SupportsCollisionOverlay() const;
    bool IsTerrainPickTarget(ObjectHandle handle) const;
    void DrawEditorGeometry(RenderingContext& context, const std::vector<int>* excluded,
                            int only, bool ghosts);
    void DrawObjectIds(RenderingContext& context, const std::vector<int>* excluded = nullptr,
                       int only = -1);
#endif

private:
    struct State;
    std::unique_ptr<State> m_state;
};

} // namespace Editor
} // namespace Caver

#endif
#endif
