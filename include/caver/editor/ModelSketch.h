#ifndef CAVER_EDITOR_MODEL_SKETCH_H
#define CAVER_EDITOR_MODEL_SKETCH_H

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "../core/Matrix4.h"
#include "../core/Quaternion.h"
#include "../core/Vector3.h"

namespace Caver {
class WorldMeshAsset;

namespace Editor {

struct SketchNode {
    std::size_t index = 0;
    std::size_t parent = static_cast<std::size_t>(-1);
    std::string name;
    std::array<float, 3> translation{};
    std::array<float, 3> scale{{1, 1, 1}};
    Vector3 worldPosition;
    Quaternion worldOrientation{0, 0, 0, 1};
};

// Edits the GLB JSON chunk. All other chunks stay opaque, including BIN.
class ModelSketch {
public:
    bool Open(const void* data, std::size_t size, std::string& error);
    bool Nodes(std::vector<SketchNode>& result, std::string& error) const;
    bool SetTransform(std::size_t node, const std::array<float, 3>& translation,
                      const std::array<float, 3>& scale, std::string& error);
    bool TransformWorld(std::size_t node, const Matrix4& delta, std::string& error);
    bool TranslateWorld(std::size_t node, const Vector3& delta, std::string& error);
    bool Duplicate(std::size_t node, std::size_t& copy, std::string& error);
    bool Serialize(std::vector<uint8_t>& output) const;
    const std::string& Revision() const { return json_; }
    void Restore(std::string revision) { json_.swap(revision); }

private:
    std::string json_;
    std::vector<uint8_t> tail_;
};

enum class SketchElement { Object, Vertex, Face };
Vector3 WorldMeshSelectionPivot(const WorldMeshAsset& mesh, int part, SketchElement mode, int element);
bool TransformWorldMeshSelection(WorldMeshAsset& mesh, int part, SketchElement mode,
                                 int element, const Matrix4& transform, bool rebuild = true);

bool InsetWorldMeshFace(WorldMeshAsset& mesh, std::size_t part, uint32_t face, float inset);

enum class WorldMeshDeformation { Scale, Taper, Bulge };
bool DeformWorldMesh(WorldMeshAsset& mesh, WorldMeshDeformation kind,
                     const Vector3& factors);
bool SetWorldMeshVertex(WorldMeshAsset& mesh, std::size_t submesh,
                        std::size_t vertex, const Vector3& position);

} // namespace Editor
} // namespace Caver

#endif
