#pragma once

#if defined(RUBY_CAVER) && RUBY_CAVER && defined(CAVER_DESKTOP_EXPERIMENTAL)

#include "../core/Color.h"
#include "../core/Rectangle.h"
#include <cstdint>
#include "../core/Vector2.h"
#include "../core/Vector3.h"
#include "../render/GL3Loader.h"
#include "ViewportLighting.h"

#include <memory>
#include <string>
#include <vector>

namespace Caver {
class RenderingContext;

namespace Editor {
class EditorSession;
struct ObjectTransform;
enum class SceneObjectRole;

enum class ViewportKey { Forward, Backward, Left, Right, Down, Up, Fast, Frame };
enum class ViewportButton { Select, Look, Pan };

struct ViewportPalette {
    Color background = {18, 19, 22, 255};
    Color surface = {33, 36, 43, 255};
    Color field = {40, 44, 52, 255};
    Color hover = {50, 55, 66, 255};
    Color border = {45, 49, 59, 255};
    Color text = {229, 233, 240, 255};
    Color muted = {154, 162, 177, 255};
    Color accent = {224, 108, 117, 255};
    Color selection = {97, 175, 239, 255};
};

struct ViewportCameraBookmark {
    Vector3 position{};
    float yaw = 0.0f;
    float pitch = 0.0f;
    float distance = 400.0f;
};

struct ViewportShapeEdit {
    int object = -1;
    int component = 0;
    std::uint64_t generation = 0;
    Rectangle before{};
    Rectangle after{};
};

struct ViewportFrameChanges {
    int transformedObject = -1;
    bool simulationChanged = false;
    bool meshEditRequested = false;
    bool meshApplyRequested = false;
    bool meshPreviewChanged = false;
    bool sceneMutated = false;
    ViewportShapeEdit shapeEdit;
};

struct MeshVertex {
    Vector2 position;
    float frontDepth;
    float backDepth;
};

// The host supplies an already current OpenGL 3.3 context and its target FBO.
// Scene access, input and rendering are serialized on the host thread.
class EditorViewport {
public:
    explicit EditorViewport(EditorSession& session);
    ~EditorViewport();

    bool Initialize(GL3ProcResolver resolver);
    void Release();
    RenderingContext* Context() const;

    void SetPalette(const ViewportPalette& palette);
    void SetUiFontFile(std::string path);
    SceneObjectRole ObjectRole(int index) const;
    void SetLighting(ViewportLighting mode);
    ViewportLighting Lighting() const;
    void SceneOpened();
    bool GetCameraBookmark(ViewportCameraBookmark& bookmark) const;
    bool RestoreCameraBookmark(const ViewportCameraBookmark& bookmark);
    bool RefreshSceneAssets();
    Vector3 PlacementPoint() const;
    // Screen coordinates are normalized, with positive Y pointing up.
    Vector3 PlacementPoint(float screenX, float screenY) const;
    int PickObject(float x, float y, unsigned int framebuffer, int drawableWidth,
                   int drawableHeight, int logicalWidth, int logicalHeight);
    std::vector<int> PickObjectsUnderCursor(float x, float y, unsigned int framebuffer,
                                           int drawableWidth, int drawableHeight,
                                           int logicalWidth, int logicalHeight);
    void SetPickPreview(int index);
    bool ApplySceneEdit(const std::string& bytes, int select, bool requireModel = false,
                        bool requireModelCollision = false);
    bool BeginMeshEdit(int index, std::vector<MeshVertex> points, int generator);
    void EndMeshEdit();
    int MeshObject() const;
    int MeshGenerator() const;
    const std::vector<MeshVertex>& MeshPoints() const;
    int MeshToolMode() const;
    void SetMeshToolMode(int mode);
    void SetMeshGenerator(int generator);
    float MeshSnap() const;
    void SetMeshSnap(float snap);
    int SelectedMeshVertex() const;
    void SelectMeshVertex(int index);
    bool SetMeshVertex(int index, float x, float y, float frontZ, float backZ);
    bool CanMeshUndo() const;
    bool CanMeshRedo() const;
    bool UndoMeshEdit();
    bool RedoMeshEdit();
    void PointerMoved(float x, float y);
    void PointerButton(ViewportButton button, bool down, bool additiveSelection = false,
                       bool orbit = false);
    void Wheel(float steps);
    void Key(ViewportKey key, bool down);
    void FocusGained();
    void FocusLost();
    void PointerLeft();
    int Selection() const;
    bool IsPreviewHeroSelected() const;
    void SetSelection(int index);
    const std::vector<int>& Selections() const;
    void SetSelections(const std::vector<int>& indices, int primary);
    bool SetTransform(int index, const ObjectTransform& transform);
    int UndoTransform();
    int RedoTransform();

    // External Qt toolbar controls
    void SetGizmoOp(int op); // 0=Translate, 1=Rotate, 2=Scale
    int GetGizmoOp() const;
    void SetGizmoLocal(bool local);
    bool IsGizmoLocal() const;
    void SetPivotCenter(bool center);
    bool IsPivotCenter() const;
    void SetRotationAxisMask(int mask); // 0=All, 1=X, 2=Y, 3=Z
    int GetRotationAxisMask() const;
    void SetSnapTranslate(bool enabled, float gridStep);
    bool SnapTranslate() const;
    float SnapGridStep() const;
    void SetSnapRotation(bool enabled, float degrees);
    bool SnapRotation() const;
    float SnapDegrees() const;
    void SetShowGrid(bool show);
    bool ShowGrid() const;
    void SetShowMarkers(bool show);
    bool ShowMarkers() const;
    bool HitSpawnCameraMarker(float x, float y, int width, int height) const;
    void SetShowBounds(bool show);
    bool ShowBounds() const;
    void SetShowSceneBounds(bool show);
    bool ShowSceneBounds() const;
    void SetShowObjectFocusAreas(bool show);
    bool ShowObjectFocusAreas() const;
    void SetShowCollisionShapes(bool show);
    bool ShowCollisionShapes() const;
    void SetShowViewCube(bool show);
    bool ShowViewCube() const;
    void RequestFrameSelection();
    bool CanEditMesh() const;

    ViewportFrameChanges Render(unsigned int framebuffer, int drawableWidth,
                                int drawableHeight, int logicalWidth,
                                int logicalHeight, float seconds);

private:
    struct State;
    std::unique_ptr<State> state_;
};

} // namespace Editor
} // namespace Caver

#endif
