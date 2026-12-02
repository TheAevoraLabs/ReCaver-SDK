#ifndef CAVER_WORLDMESHASSET_H
#define CAVER_WORLDMESHASSET_H

#include "../core/FloatColor.h"
#include "../core/Vector2.h"
#include "../core/Vector3.h"
#include <boost/shared_ptr.hpp>
#include <cstdint>
#include <string>
#include <vector>

namespace Caver {

static constexpr char WMESH_MAGIC[6] = { 'W', 'M', 'E', 'S', 'H', '1' };
static constexpr uint16_t WMESH_VERSION = 1;

enum WorldMeshFlags : uint32_t {
    WorldMeshFlagNone = 0,
    WorldMeshFlagHasCollision = 1u << 0,
    WorldMeshFlagHasVertexColors = 1u << 1,
    WorldMeshFlagDoubleSided = 1u << 2
};

struct WorldMeshMaterial {
    std::string albedoTextureName;
    FloatColor tint;
    float roughness;
    Vector2 uvScale;
    bool doubleSided;

    WorldMeshMaterial()
        : albedoTextureName()
        , roughness(0.8f)
        , uvScale(1.0f, 1.0f)
        , doubleSided(false) {
        tint.r = 1.0f;
        tint.g = 1.0f;
        tint.b = 1.0f;
        tint.a = 1.0f;
    }
};

struct WorldMeshVertex {
    float pos[3];
    float normal[3];
    float uv[2];
    uint8_t color[4];

    WorldMeshVertex() {
        pos[0] = pos[1] = pos[2] = 0.0f;
        normal[0] = 0.0f;
        normal[1] = 1.0f;
        normal[2] = 0.0f;
        uv[0] = uv[1] = 0.0f;
        color[0] = color[1] = color[2] = color[3] = 255;
    }
};

static_assert(sizeof(WorldMeshVertex) == 36, "WorldMeshVertex must be tightly packed (36 bytes)");

struct WorldCollisionTriangle {
    Vector3 v0;
    Vector3 v1;
    Vector3 v2;
    Vector3 normal;
    uint32_t materialIndex;

    WorldCollisionTriangle()
        : v0(), v1(), v2(), normal(0.0f, 1.0f, 0.0f), materialIndex(0) {}
};

struct WorldMeshSubmesh {
    std::string name;
    uint32_t materialIndex;
    Vector3 aabbMin;
    Vector3 aabbMax;
    std::vector<WorldMeshVertex> vertices;
    std::vector<uint32_t> indices;
    std::vector<WorldCollisionTriangle> collisionTriangles;

    WorldMeshSubmesh()
        : name()
        , materialIndex(0)
        , aabbMin()
        , aabbMax() {}
};

class WorldMeshAsset {
public:
    WorldMeshAsset();
    ~WorldMeshAsset() = default;

    boost::shared_ptr<WorldMeshAsset> Clone() const;
    void Clear();
    bool IsEmpty() const;

    void RecalculateBounds();
    void RebuildCollision();

    bool ImportFromGLB(const std::string& path);
    bool SaveToWMesh(const std::string& path) const;
    bool LoadFromWMesh(const std::string& path);

    bool SaveToBytes(std::vector<uint8_t>& outBytes) const;
    bool LoadFromBytes(const uint8_t* data, size_t size);

    // Procedural & curvature generators (adapted from Godot primitive_meshes.cpp).
    static boost::shared_ptr<WorldMeshAsset> CreateBox(
        const Vector3& size,
        int subdivideW = 0,
        int subdivideH = 0,
        int subdivideD = 0,
        const std::string& textureName = "");

    static boost::shared_ptr<WorldMeshAsset> CreateSphere(
        float radius = 0.5f,
        float height = 1.0f,
        int radialSegments = 16,
        int rings = 8,
        bool isHemisphere = false,
        const std::string& textureName = "");

    static boost::shared_ptr<WorldMeshAsset> CreateCylinder(
        float topRadius = 0.5f,
        float bottomRadius = 0.5f,
        float height = 1.0f,
        int radialSegments = 16,
        int rings = 0,
        bool capTop = true,
        bool capBottom = true,
        const std::string& textureName = "");

    static boost::shared_ptr<WorldMeshAsset> CreatePrism(
        const Vector3& size,
        float leftToRight = 0.5f,
        int subdivideW = 0,
        int subdivideH = 0,
        int subdivideD = 0,
        const std::string& textureName = "");

    static boost::shared_ptr<WorldMeshAsset> CreateLoftedCurveStrip(
        const std::vector<Vector3>& controlPoints,
        float width = 2.0f,
        float thickness = 0.25f,
        int segmentsPerSpan = 8,
        bool useCatmullRom = true,
        bool closed = false,
        const std::string& textureName = "");

    const Vector3& AABBMin() const { return m_aabbMin; }
    const Vector3& AABBMax() const { return m_aabbMax; }
    uint32_t Flags() const { return m_flags; }
    void SetFlags(uint32_t flags) { m_flags = flags; }

    const std::vector<WorldMeshMaterial>& Materials() const { return m_materials; }
    std::vector<WorldMeshMaterial>& Materials() { return m_materials; }

    const std::vector<WorldMeshSubmesh>& Submeshes() const { return m_submeshes; }
    std::vector<WorldMeshSubmesh>& Submeshes() { return m_submeshes; }

    size_t TotalVertexCount() const;
    size_t TotalTriangleCount() const;
    size_t TotalCollisionTriangleCount() const;

private:
    Vector3 m_aabbMin;
    Vector3 m_aabbMax;
    uint32_t m_flags;
    std::vector<WorldMeshMaterial> m_materials;
    std::vector<WorldMeshSubmesh> m_submeshes;
};

} // namespace Caver

#endif // CAVER_WORLDMESHASSET_H
