#ifndef CAVER_MESH_DRAW_STATS_H
#define CAVER_MESH_DRAW_STATS_H

#if !defined(CAVER_ORIGINAL)
#include <cstdint>

namespace Caver {
class MeshInstance;

// CPU-side MeshInstance submissions in the current Gameplay Scene::Draw.
// Counts retain the original meaning: the first submission after a skin
// update is skinned; later submissions may be static. Not GPU invocation
// counts, unique mesh counts or total renderer geometry.
struct MeshDrawSnapshot {
    int staticVertices = 0;
    int skinnedVertices = 0;
    int triangles = 0;
    std::uint64_t residentTextureBytes = 0;
    bool valid = false;
};

// One owner (GameSceneView) publishes a completed draw before rendering
// its UI. Both debug panels get the same snapshot without consuming
// or resetting each other's measurements. No storage in original objects.
class MeshDrawFrameScope {
public:
    explicit MeshDrawFrameScope(bool requested);
    ~MeshDrawFrameScope();
    MeshDrawFrameScope(const MeshDrawFrameScope&) = delete;
    MeshDrawFrameScope& operator=(const MeshDrawFrameScope&) = delete;

private:
    friend class MeshInstance;
    void Record(int vertices, int triangles, bool skinned);
    bool active_;
    std::uint64_t staticVertices_ = 0;
    std::uint64_t skinnedVertices_ = 0;
    std::uint64_t triangles_ = 0;
};

// Render-thread snapshot; never consumes, never waits on GPU.
const MeshDrawSnapshot& LatestMeshDrawSnapshot();

} // namespace Caver
#endif
#endif
