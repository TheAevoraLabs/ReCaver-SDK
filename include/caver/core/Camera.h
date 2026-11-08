// Caver::Camera - Engine Camera & View-Projection System.
// Layout matches golden libswordigo.so (1.4.13) binary @0x4EBC98-0x4EC904.
// sizeof(Camera) == 0x1C0 (448 bytes).
#ifndef CAVER_CAMERA_H
#define CAVER_CAMERA_H

#include <cstddef>
#include "Vector2.h"
#include "Vector3.h"
#include "Rectangle.h"
#include "Ray3.h"
#include "Matrix4.h"
#include "Quaternion.h"

namespace Caver {

class Camera {
public:
    Vector3 ForwardDirection() const;
    Rectangle AABBForZRange(float minZ, float maxZ);
    Rectangle AABBOnZPlane(float z);
    Vector2 ViewPointFromWorldPosition(const Vector3& worldPosition, float* outDepth) const;
    Vector2 ScreenPointFromWorldPosition(const Vector3& worldPosition,
                                         const Rectangle& rect, float* outDepth) const;
    void EvaluateViewMatrix();
    float MinDistanceForVisibleAreaSize(const Vector2& size);
    Vector2 VisibleAreaSizeAtDistance(float distance);
    void SetPerspectiveProjection(float fov, float aspect, float nearP, float farP);
    void SetOrthoProjection(float width, float height, float nearP, float farP);
    void SetAspectRatio(float aspect);
    Vector2 NormalizedScreenPointFromWorldPosition(const Vector3& worldPosition, float* outDepth) const;
    Vector3 WorldPositionFromNormalizedScreenPoint(Vector2 point, float depth) const;
    Vector3 WorldPositionFromScreenPoint(Vector2 point, const Rectangle& rect, float z) const;
    Ray3 RayFromScreenPoint(const Vector2& point) const;
    Rectangle ScreenAABBFromWorldAABB(const Rectangle& worldRect, float z, const Rectangle& screenRect) const;
    float DistanceForVisibleAreaWidth(float width);
    float DistanceForVisibleAreaHeight(float height);
    void SetProjectionMatrix(const Matrix4& matrix);

    Rectangle m_screenRect;         // +0
    Vector3 m_position;             // +16
    Quaternion m_rotation;          // +28
    Matrix4 m_viewMatrix;           // +44
    Matrix4 m_projMatrix;           // +108
    Matrix4 m_viewProjMatrix;       // +172
    bool m_isOrtho;                 // +236
    char _pad237[3];                // +237
    float m_aspect;                 // +240
    float m_fov;                    // +244
    float m_nearP;                  // +248
    float m_farP;                   // +252
    Matrix4 m_invProjMatrix;        // +256
    Matrix4 m_invViewMatrix;        // +320
    Matrix4 m_invViewProjMatrix;    // +384
};

static_assert(sizeof(Camera) == 0x1C0, "Camera sizeof must be 0x1C0 (448)");
static_assert(offsetof(Camera, m_position) == 16, "m_position must be at 16");
static_assert(offsetof(Camera, m_rotation) == 28, "m_rotation must be at 28");
static_assert(offsetof(Camera, m_viewMatrix) == 44, "m_viewMatrix must be at 44");
static_assert(offsetof(Camera, m_projMatrix) == 108, "m_projMatrix must be at 108");
static_assert(offsetof(Camera, m_viewProjMatrix) == 172, "m_viewProjMatrix must be at 172");
static_assert(offsetof(Camera, m_isOrtho) == 236, "m_isOrtho must be at 236");
static_assert(offsetof(Camera, m_aspect) == 240, "m_aspect must be at 240");
static_assert(offsetof(Camera, m_fov) == 244, "m_fov must be at 244");
static_assert(offsetof(Camera, m_nearP) == 248, "m_nearP must be at 248");
static_assert(offsetof(Camera, m_farP) == 252, "m_farP must be at 252");
static_assert(offsetof(Camera, m_invProjMatrix) == 256, "m_invProjMatrix must be at 256");
static_assert(offsetof(Camera, m_invViewMatrix) == 320, "m_invViewMatrix must be at 320");
static_assert(offsetof(Camera, m_invViewProjMatrix) == 384, "m_invViewProjMatrix must be at 384");

} // namespace Caver

#endif // CAVER_CAMERA_H
