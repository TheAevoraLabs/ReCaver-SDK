#pragma once

#if defined(RUBY_CAVER) && RUBY_CAVER && defined(CAVER_DESKTOP_EXPERIMENTAL)

#include "EditorViewport.h"
#include "ModelSketch.h"

#include <boost/shared_ptr.hpp>
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace Caver {
class GLBLoader;
class RenderingContext;

namespace Editor {

struct ModelStats {
    bool hasModel = false;
    bool isGLB = false;
    bool hasTexture = false;
    int meshCount = 0;
    int vertexCount = 0;
    int triangleCount = 0;
    int boneCount = 0;
    int textureWidth = 0;
    int textureHeight = 0;
    Vector3 boundsMin{0.0f, 0.0f, 0.0f};
    Vector3 boundsMax{0.0f, 0.0f, 0.0f};
};

// Native OpenGL 3.3 Core viewport for non-scene 3D models (.pod / .glb) and
// 3D texture poster previews using TouchFoo's native loaders and renderer.
class ModelViewport {
public:
    ModelViewport();
    ~ModelViewport();

    ModelViewport(const ModelViewport&) = delete;
    ModelViewport& operator=(const ModelViewport&) = delete;

    bool Initialize(GL3ProcResolver resolver);
    void Release();
    RenderingContext* Context() const;

    void SetPalette(const ViewportPalette& palette);

    bool LoadModel(const std::string& modelPath, const std::string& resourcesDirectory,
                   const void* bytes = nullptr, std::size_t size = 0, bool preserveView = false);
    // Only parsing runs on the worker. The owner context materializes the prepared asset here.
    bool LoadPreparedGLB(const std::string& modelPath, const std::string& resourcesDirectory,
                         const boost::shared_ptr<GLBLoader>& prepared);
    bool HasPendingMeshLoads() const;
    void SetSketchSelection(int id, SketchElement mode, int element, const Vector3& pivot,
                            const Quaternion& orientation);
    void SetSketchTools(int operation, bool local, bool snap);
    bool BeginSketchDrag(float x, float y, int width, int height);
    void UpdateSketchDrag(float x, float y, int width, int height, bool fine);
    bool EndSketchDrag(Matrix4* transform);
    void FrameSketchSelection();
    std::vector<int> PickSketch(unsigned int target, int drawWidth, int drawHeight,
                                int width, int height, float x, float y, bool overlap);
    bool PickWorldMeshFace(float x, float y, int width, int height, int& part, int& face) const;
    bool PickWorldMeshVertex(float x, float y, int width, int height, int& part, int& vertex) const;
    bool LoadTexture(const std::string& imagePath, const std::string& resourcesDirectory);
    void Clear();

    const ModelStats& Stats() const;
    const std::string& CurrentPath() const;
    const std::string& ErrorString() const;

    // Animation playback
    int AnimationClipCount() const;
    std::string AnimationClipName(int index) const;
    int ActiveAnimationClip() const;
    void SetActiveAnimationClip(int index);
    int FrameCount() const;
    float CurrentFrame() const;
    void SetFrame(float frame);
    bool IsPlaying() const;
    void SetPlaying(bool playing);

    // Display options
    void SetGameLighting(bool enabled);
    bool GameLighting() const;
    void SetMeshLodPreview(bool enabled);
    void SetShowGrid(bool show);
    bool ShowGrid() const;
    void SetShowSkeleton(bool show);
    bool ShowSkeleton() const;
    void SetShowBounds(bool show);
    bool ShowBounds() const;
    void SetShowViewCube(bool show);
    bool ShowViewCube() const;
    void SetWireframe(bool wireframe);
    bool Wireframe() const;
    void ResetCamera();

    // Input
    void PointerMoved(float x, float y);
    void PointerButton(ViewportButton button, bool down);
    void Wheel(float steps);
    void Key(ViewportKey key, bool down);
    void FocusLost();
    void PointerLeft();

    void Render(unsigned int framebuffer, int drawableWidth, int drawableHeight,
                int logicalWidth, int logicalHeight, float seconds);

private:
    bool LoadModelImpl(const std::string& modelPath, const std::string& resourcesDirectory,
                       const void* bytes, std::size_t size, bool preserveView,
                       const boost::shared_ptr<GLBLoader>& prepared);
    struct State;
    std::unique_ptr<State> state_;
};

} // namespace Editor
} // namespace Caver

#endif
