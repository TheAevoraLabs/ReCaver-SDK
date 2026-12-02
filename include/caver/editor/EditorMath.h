#pragma once

#if defined(RUBY_CAVER) && RUBY_CAVER && defined(CAVER_DESKTOP_EXPERIMENTAL)

#include "../core/Matrix4.h"
#include "../core/Quaternion.h"
#include "../core/Vector3.h"

namespace Caver {
class Camera;

namespace Editor {

struct EditorRay {
    Vector3 origin;
    Vector3 direction;
};

struct EditorPlane {
    Vector3 normal;
    float d = 0.0f;

    static EditorPlane FromNormalPoint(const Vector3& normal, const Vector3& point);
};

struct EditorAABB {
    Vector3 min{0.0f, 0.0f, 0.0f};
    Vector3 max{0.0f, 0.0f, 0.0f};
    bool valid = false;

    void Merge(const Vector3& p);
    void MergeTransformed(const Vector3& minimum, const Vector3& maximum, const Matrix4& matrix);
};

// Authoring cameras derive clip distances from render geometry in view space.
struct EditorDepthRange {
    float closest = 0;
    float farthest = 0;
    bool valid = false;

    void Include(const EditorAABB& box, const Camera& camera);
    void Apply(Camera& camera, float aspect, float navigationDistance) const;
};

float Vec3Dot(const Vector3& a, const Vector3& b);
Vector3 Vec3Cross(const Vector3& a, const Vector3& b);
float Vec3Length(const Vector3& v);
Vector3 Vec3Normalize(const Vector3& v);

Quaternion QuatConjugate(const Quaternion& q);
Quaternion QuatNormalize(const Quaternion& q);
Quaternion QuatMultiply(const Quaternion& a, const Quaternion& b);
Quaternion QuatFromAxisAngle(const Vector3& axis, float radians);
Vector3 QuatRotateVector(const Quaternion& q, const Vector3& v);

Matrix4 Mat4Multiply(const Matrix4& a, const Matrix4& b);
Matrix4 Mat4FromTRS(const Vector3& pos, const Quaternion& rot, const Vector3& scale);
Matrix4 Mat4LookAt(const Vector3& eye, const Vector3& target, const Vector3& up);
Matrix4 Mat4Perspective(float fovYRadians, float aspect, float nearZ, float farZ);
bool Mat4Inverse(const Matrix4& m, Matrix4& out);
Vector3 Mat4TransformPoint(const Matrix4& m, const Vector3& p);
Vector3 Mat4TransformDir(const Matrix4& m, const Vector3& d);

EditorRay ScreenToEditorRay(const Camera& camera, float screenX, float screenY,
                            int viewportWidth, int viewportHeight);

bool IntersectRayPlane(const EditorRay& ray, const EditorPlane& plane, Vector3& outPoint, float* outT = nullptr);
bool IntersectRayTriangle(const EditorRay& ray, const Vector3& a, const Vector3& b,
                          const Vector3& c, float& distance);
bool IntersectRayAABB(const EditorRay& ray, const Vector3& boxMin, const Vector3& boxMax, float* outT = nullptr);
bool IntersectRaySphere(const EditorRay& ray, const Vector3& center, float radius, float* outT = nullptr);

} // namespace Editor
} // namespace Caver

#endif
