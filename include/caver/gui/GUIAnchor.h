#ifndef CAVER_GUIANCHOR_H
#define CAVER_GUIANCHOR_H

#include <cmath>
#include "GUIView.h"
#include "../core/Rectangle.h"
#include "../core/Vector2.h"

namespace Caver {

enum class GUIAnchorPreset {
    TopLeft,
    TopCenter,
    TopRight,
    CenterLeft,
    Center,
    CenterRight,
    BottomLeft,
    BottomCenter,
    BottomRight,
    FullRect,
    TopWide,
    BottomWide,
    LeftWide,
    RightWide
};

class GUIAnchor {
public:
    static void Apply(GUIView* view, const Rectangle& parentBounds,
                      GUIAnchorPreset preset,
                      float marginX = 0.0f, float marginY = 0.0f,
                      float customWidth = -1.0f, float customHeight = -1.0f) {
        if (!view) return;

        float w = (customWidth > 0.0f) ? customWidth : view->bounds.width;
        float h = (customHeight > 0.0f) ? customHeight : view->bounds.height;
        float x = 0.0f;
        float y = 0.0f;

        switch (preset) {
            case GUIAnchorPreset::TopLeft:
                x = parentBounds.x + marginX;
                y = parentBounds.y + parentBounds.height - marginY - h;
                break;
            case GUIAnchorPreset::TopCenter:
                x = parentBounds.x + (parentBounds.width - w) * 0.5f + marginX;
                y = parentBounds.y + parentBounds.height - marginY - h;
                break;
            case GUIAnchorPreset::TopRight:
                x = parentBounds.x + parentBounds.width - marginX - w;
                y = parentBounds.y + parentBounds.height - marginY - h;
                break;
            case GUIAnchorPreset::CenterLeft:
                x = parentBounds.x + marginX;
                y = parentBounds.y + (parentBounds.height - h) * 0.5f + marginY;
                break;
            case GUIAnchorPreset::Center:
                x = parentBounds.x + (parentBounds.width - w) * 0.5f + marginX;
                y = parentBounds.y + (parentBounds.height - h) * 0.5f + marginY;
                break;
            case GUIAnchorPreset::CenterRight:
                x = parentBounds.x + parentBounds.width - marginX - w;
                y = parentBounds.y + (parentBounds.height - h) * 0.5f + marginY;
                break;
            case GUIAnchorPreset::BottomLeft:
                x = parentBounds.x + marginX;
                y = parentBounds.y + marginY;
                break;
            case GUIAnchorPreset::BottomCenter:
                x = parentBounds.x + (parentBounds.width - w) * 0.5f + marginX;
                y = parentBounds.y + marginY;
                break;
            case GUIAnchorPreset::BottomRight:
                x = parentBounds.x + parentBounds.width - marginX - w;
                y = parentBounds.y + marginY;
                break;
            case GUIAnchorPreset::FullRect:
                w = parentBounds.width - 2.0f * marginX;
                h = parentBounds.height - 2.0f * marginY;
                x = parentBounds.x + marginX;
                y = parentBounds.y + marginY;
                break;
            case GUIAnchorPreset::TopWide:
                w = parentBounds.width - 2.0f * marginX;
                x = parentBounds.x + marginX;
                y = parentBounds.y + parentBounds.height - marginY - h;
                break;
            case GUIAnchorPreset::BottomWide:
                w = parentBounds.width - 2.0f * marginX;
                x = parentBounds.x + marginX;
                y = parentBounds.y + marginY;
                break;
            case GUIAnchorPreset::LeftWide:
                h = parentBounds.height - 2.0f * marginY;
                x = parentBounds.x + marginX;
                y = parentBounds.y + marginY;
                break;
            case GUIAnchorPreset::RightWide:
                h = parentBounds.height - 2.0f * marginY;
                x = parentBounds.x + parentBounds.width - marginX - w;
                y = parentBounds.y + marginY;
                break;
        }

        Rectangle target(std::round(x), std::round(y), std::round(w), std::round(h));
        view->SetFrame(target);
        view->SetBounds(target);
    }
};

} // namespace Caver

#endif // CAVER_GUIANCHOR_H
