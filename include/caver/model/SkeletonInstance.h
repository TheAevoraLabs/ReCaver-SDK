// Recovered from libswordigo.so (1.4.13) evidence.
//
// Layout (24 bytes):
//   +0   boost::shared_ptr<const Skeleton>
//   +16  BoneInstanceData*  (array of skeleton->m_numBones elements)
//
// BoneInstanceData is 220 bytes:
//   +0    Vector3    position (from the animation buffer)
//   +12   Quaternion rotation (from the animation buffer, normalized)
//   +28   Matrix4    local matrix (rotation + position)
//   +92   Matrix4    world matrix (parent world * local)
//   +156  Matrix4    skin matrix (world * bone inverse-bind)
#ifndef CAVER_SKELETONINSTANCE_H
#define CAVER_SKELETONINSTANCE_H

#include "../core/Matrix4.h"
#include "../core/Quaternion.h"
#include "../core/Vector3.h"
#include "../mod/ModSupport.h"
#include "Skeleton.h"
#include <boost/shared_ptr.hpp>
#if CAVER_MOD_ENABLED || !defined(CAVER_ORIGINAL)
#include <vector>
#endif

namespace Caver {

class FloatDataBuffer;
class RenderingContext;

struct BoneInstanceData {
    Vector3 m_position;      // +0
    Quaternion m_rotation;   // +12
    Matrix4 m_localMatrix;   // +28
    Matrix4 m_worldMatrix;   // +92
    Matrix4 m_skinMatrix;    // +156
};

#if CAVER_MOD_ENABLED
struct BoneOverride {
    float offset[3];
    float rotation[3];
    float scale[3];
    bool additive;

    BoneOverride()
        : offset{0.0f, 0.0f, 0.0f},
          rotation{0.0f, 0.0f, 0.0f},
          scale{1.0f, 1.0f, 1.0f},
          additive(true) {}
};
#endif

class SkeletonInstance {
public:
    SkeletonInstance() : m_data(nullptr) {}
    ~SkeletonInstance() {
        if (m_data) {
            delete[] m_data;
            m_data = nullptr;
        }
    }

    void InitWithSkeleton(const boost::shared_ptr<const Skeleton>& skeleton);
    void ExtractDataFromBuffer(const FloatDataBuffer* buffer);
    void EvaluateMatrices();
    BoneInstanceData* BoneForName(const std::string& name) const;
    void Draw(RenderingContext* context, const Matrix4& matrix) const;

#if CAVER_MOD_ENABLED
    void SetBoneOffset(int boneIndex, float x, float y, float z);
    void SetBoneRotation(int boneIndex, float rx, float ry, float rz);
    void SetBoneScale(int boneIndex, float sx, float sy, float sz);
    void SetBoneAdditive(int boneIndex, bool additive);
    void ResetBoneOverrides();
    bool HasBoneOverrides() const { return !m_overrides.empty(); }
    const std::vector<BoneOverride>& BoneOverrides() const { return m_overrides; }
    BoneOverride* EnsureOverrideForBone(int boneIndex);
#endif

    boost::shared_ptr<const Skeleton> m_skeleton;  // +0
    BoneInstanceData* m_data;                      // +16
#if CAVER_MOD_ENABLED
    std::vector<BoneOverride> m_overrides;
#endif
#ifndef CAVER_ORIGINAL
private:
    std::vector<Vector3> m_poseScales;
    std::vector<int> m_poseOrder;
#endif
};

} // namespace Caver

#endif
