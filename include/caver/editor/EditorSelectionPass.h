#pragma once

#if defined(RUBY_CAVER) && RUBY_CAVER && defined(CAVER_DESKTOP_EXPERIMENTAL)

#include "../core/Color.h"
#include <vector>

namespace Caver {
class RenderingContext;

namespace Editor {
class EditorSession;

// A depth-tested render of the same geometry used by the viewport. Zero is
// the empty pixel and the remaining RGB values encode authored object indices.
class EditorSelectionPass {
public:
    bool Initialize();
    void Release();
    bool Render(EditorSession& session, RenderingContext& context,
                unsigned int target, int width, int height, int only = -1);
    int PickNear(const EditorSession& session, int x, int y, float scaleX, float scaleY) const;
    std::vector<int> PickStack(EditorSession& session, RenderingContext& context,
                               unsigned int target, int width, int height, int x, int y);
    std::vector<int> PickRegion(int left, int top, int right, int bottom) const;
    void Outline(RenderingContext& context, const std::vector<int>& indices, float scale, Color color);

private:
    bool Resize(int width, int height);
    bool BeginRender(RenderingContext& context, int width, int height);
    void DrawIds(EditorSession& session, RenderingContext& context,
                 const std::vector<int>* excluded = nullptr, int only = -1);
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
