#pragma once

#if defined(RUBY_CAVER) && RUBY_CAVER && defined(CAVER_DESKTOP_EXPERIMENTAL)

#include "EditorMath.h"
#include "../core/Color.h"
#include "../core/Quaternion.h"
#include "../core/Vector3.h"

#include <array>
#include <vector>

namespace Caver {
class Camera;

namespace Editor {

enum class GizmoOp {
    Translate,
    Rotate,
    Scale
};

enum class GizmoSpace {
    World,
    Local
};

enum class GizmoAxisMask {
    All,
    X,
    Y,
    Z
};

enum class GizmoHandle {
    None,
    X,
    Y,
    Z,
    XY,
    XZ,
    YZ,
    XYZ
};

enum class CubeAxis {
    None,
    PosX,
    NegX,
    PosY,
    NegY,
    PosZ,
    NegZ
};

class EditorGizmos3D {
public:
    EditorGizmos3D() = default;
    ~EditorGizmos3D();

    bool Initialize();
    void Release();

    // Computes constant screen-space scale for the gizmo at `gizmoPos`.
    static float ComputeGizmoScale(const Camera& camera, const Vector3& gizmoPos, int viewportHeight, float minimumDistance = 1.0f);

    GizmoHandle UpdateHover(float x, float y, int width, int height, const Vector3& gizmoPos,
                            const Quaternion& gizmoRot, float gizmoScale,
                            GizmoOp op, GizmoAxisMask axisMask, const Camera& camera);

    bool BeginDrag(const EditorRay& ray, const Vector3& gizmoPos,
                   const Quaternion& gizmoRot, GizmoOp op, const Vector3& cameraForward);

    bool UpdateDrag(const EditorRay& ray, bool snapTranslate, float translateStep,
                    bool snapRotate, float rotateDegrees, bool invertSnap,
                    Vector3& outDeltaPos, Quaternion& outNewRot, Vector3& outScaleFactor);

    void EndDrag();

    bool IsDragging() const { return dragging_; }
    GizmoHandle ActiveHandle() const { return activeHandle_; }
    GizmoHandle HoveredHandle() const { return hoveredHandle_; }

    void RenderGizmo(const Camera& camera, const Vector3& gizmoPos,
                     const Quaternion& gizmoRot, float gizmoScale,
                     GizmoOp op, GizmoAxisMask axisMask);

    // Top-right 3D orientation cube
    CubeAxis UpdateViewportCubeHover(float screenX, float screenY, int viewportWidth,
                                     int viewportHeight, float dpiScale, const Quaternion& camRot);
    CubeAxis HitTestViewportCube(float screenX, float screenY, int viewportWidth,
                                 int viewportHeight, float dpiScale, const Quaternion& camRot) const;
    void RenderViewportCube(int drawableWidth, int drawableHeight, int logicalWidth,
                            int logicalHeight, float dpiScale, const Quaternion& camRot);
    struct CubeOverlayInfo {
        float x0 = 0.0f;
        float y0 = 0.0f;
        float size = 0.0f;
        std::array<Vector3, 3> axisScreenPos{}; // X, Y, Z face center screen coords (x, y, visible)
    };
    CubeOverlayInfo GetViewportCubeOverlay(int logicalWidth, int logicalHeight,
                                           float dpiScale, const Quaternion& camRot) const;

    // 3D world ground grid (XZ plane)
    void RenderGrid(const Camera& camera, float spacing = 50.0f);

    // Batched 3D debug lines (selection bounds, colliders, lights, cameras, rotation lever)
    void AddLine(const Vector3& a, const Vector3& b, const Vector3& color, float alpha = 1.0f);
    void AddWireBox(const Vector3& minPt, const Vector3& maxPt, const Vector3& color, float alpha = 1.0f);
    void AddWireSphere(const Vector3& center, float radius, const Vector3& color, float alpha = 1.0f, int segments = 20);
    void FlushLines(const Camera& camera, bool depthTest = true);

private:
    struct MeshBuffer {
        unsigned int vao = 0;
        unsigned int vbo = 0;
        unsigned int ibo = 0;
        int indexCount = 0;
        EditorAABB bounds;
    };

    struct LineVertex {
        float x, y, z;
        float r, g, b, a;
    };

    unsigned int meshProgram_ = 0;
    int meshMvpLoc_ = -1;
    int meshModelLoc_ = -1;
    int meshColorLoc_ = -1;
    int meshLightDirLoc_ = -1;

    unsigned int lineProgram_ = 0;
    int lineMvpLoc_ = -1;
    unsigned int lineVao_ = 0;
    unsigned int lineVbo_ = 0;

    MeshBuffer unitCylinder_;
    MeshBuffer unitCone_;
    MeshBuffer unitBox_;
    MeshBuffer unitSphere_;
    MeshBuffer unitQuad_;
    MeshBuffer fullTorus_;
    MeshBuffer halfTorus_;

    // Rotate ring orientations (updated each frame to face camera)
    Quaternion rotX_{0, 0, 0, 1};
    Quaternion rotY_{0, 0, 0, 1};
    Quaternion rotZ_{0, 0, 0, 1};
    Quaternion rotMain_{0, 0, 0, 1};

    GizmoHandle hoveredHandle_ = GizmoHandle::None;
    GizmoHandle activeHandle_ = GizmoHandle::None;
    CubeAxis hoveredCubeAxis_ = CubeAxis::None;

    bool dragging_ = false;
    GizmoOp dragOp_ = GizmoOp::Translate;
    EditorPlane cursorPlane_{};
    Vector3 gizmoStartPos_{0, 0, 0};
    Quaternion gizmoStartRot_{0, 0, 0, 1};
    Vector3 cursorStartOffset_{0, 0, 0};
    Vector3 rotationAxis_{0, 0, 1};
    Vector3 linearRotationDirection_{};
    float lastRotation_ = 0;
    float accumulatedRotation_ = 0;
    float hoverScale_ = 1;
    bool linearRotation_ = false;
    Vector3 dragLinePoint_{0, 0, 0};
    bool hasDragLine_ = false;

    std::vector<LineVertex> lineVertices_;

    void UpdateRotateOrientations(const Quaternion& gizmoRot, const Camera& camera);
    void DrawMesh(const MeshBuffer& mesh, const Matrix4& mvp, const Matrix4& model,
                  const Vector3& color, float alpha, const Vector3& lightDir) const;

    bool BuildUnitMeshes();
    static MeshBuffer UploadMesh(const std::vector<float>& vertices, const std::vector<unsigned short>& indices);
    static void ReleaseMesh(MeshBuffer& mesh);
};

} // namespace Editor
} // namespace Caver

#endif
