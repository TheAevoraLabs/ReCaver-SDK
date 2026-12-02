#pragma once

#if defined(RUBY_CAVER) && RUBY_CAVER && defined(CAVER_DESKTOP_EXPERIMENTAL)

#include "../core/Color.h"
#include <vector>
#include <functional>

namespace Caver {
class RenderingContext;

namespace Editor {
class EditorSession;

// A depth-tested render of the same geometry used by the viewport. Zero is
// the empty pixel and the remaining RGB values encode authored object indices.
class EditorSelectionPass {
public:
    using DrawGeometry = std::function<void(const std::vector<int>* excluded)>;
    bool Initialize();
    void Release();
    bool Render(EditorSession& session, RenderingContext& context,
                unsigned int target, int width, int height, int only = -1);
    bool RenderGeometry(RenderingContext& context, unsigned int target, int width, int height,
                        const DrawGeometry& draw);
    int PickNear(int x, int y, float scaleX, float scaleY,
                 const std::function<bool(int)>& preferForeground = {}) const;
    std::vector<int> PickGeometryStack(RenderingContext& context, unsigned int target, int width,
                                       int height, int x, int y, const DrawGeometry& draw);
    int PickNear(const EditorSession& session, int x, int y, float scaleX, float scaleY) const;
    std::vector<int> PickStack(EditorSession& session, RenderingContext& context,
                               unsigned int target, int width, int height, int x, int y);
    float DepthAt(int x, int y) const;
    std::vector<int> PickRegion(int left, int top, int right, int bottom) const;
    void Outline(RenderingContext& context, const std::vector<int>& indices, float scale, Color color);

private:
    bool Resize(int width, int height);
    bool BeginRender(RenderingContext& context, int width, int height);
    void ClearIds(RenderingContext& context);
    unsigned int framebuffer_ = 0;
    unsigned int color_ = 0;
    unsigned int depth_ = 0;
    unsigned int outlineProgram_ = 0;
    unsigned int vao_ = 0;
    unsigned int selectionFlags_ = 0;
    std::vector<int> lastSelection_;
    int outlineScale_ = -1;
    int outlineColor_ = -1;
    int width_ = 0;
    int height_ = 0;
};

} // namespace Editor
} // namespace Caver
#endif
