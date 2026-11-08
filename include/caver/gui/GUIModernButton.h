#ifndef CAVER_GUIMODERNBUTTON_H
#define CAVER_GUIMODERNBUTTON_H

#include <string>
#include <functional>
#include <boost/intrusive_ptr.hpp>
#include "GUIButton.h"
#include "GUIStyleBox.h"
#include "GUITween.h"
#include "../render/Texture.h"

namespace Caver {

class GUIModernButton : public GUIButton {
public:
    explicit GUIModernButton(const std::string& title = "", float width = 160.0f, float height = 36.0f);
    ~GUIModernButton() override;

    // Styling
    void SetStyle(const GUIStyleBox& normal, const GUIStyleBox& hover, const GUIStyleBox& pressed);
    void SetStyleNormal(const GUIStyleBox& box) { m_styleNormal = box; }
    void SetStyleHover(const GUIStyleBox& box) { m_styleHover = box; }
    void SetStylePressed(const GUIStyleBox& box) { m_stylePressed = box; }
    void SetStyleDisabled(const GUIStyleBox& box) { m_styleDisabled = box; }
    void SetStyleSelected(const GUIStyleBox& box) { m_styleSelected = box; }

    // Text & Colors
    void SetCustomTitle(const std::string& title);
    void SetTextColors(const Color& normal, const Color& hover, const Color& pressed);
    void SetFontSize(float ptSize);

    // Micro-interactions
    void SetHoverScale(float scale) { m_hoverScale = scale; }
    void SetDepressOffset(float offsetY) { m_depressOffsetY = offsetY; }
    void SetAnimateTransitions(bool enable) { m_animateTransitions = enable; }

    // Toggle mode
    void SetToggleMode(bool toggle) { m_toggleMode = toggle; }
    bool IsToggleMode() const { return m_toggleMode; }
    void SetSelected(bool selected);
    bool IsSelected() const { return m_selected; }

    // Badges & Icons
    void SetBadge(const std::string& text);
    void SetIcon(const boost::intrusive_ptr<Texture>& icon, const Vector2& size = Vector2(20.0f, 20.0f));

    // Callbacks
    void SetOnClick(const std::function<void()>& callback) { m_onClick = callback; }

    // GUIView / GUIResponder overrides
    void TouchBegan(const FWTouch& touch) override;
    void TouchMoved(const FWTouch& touch) override;
    void TouchEnded(const FWTouch& touch) override;
    void TouchCancelled(const FWTouch& touch) override;

    void DrawRect(RenderingContext* context, const Rectangle& rect, const Matrix4& transform) override;
    void LayoutSubviews() override;

    void SetHovered(bool hovered);
    bool IsHovered() const { return m_hovered; }

private:
    void UpdateStateVisuals(bool animated);

    GUIStyleBox m_styleNormal;
    GUIStyleBox m_styleHover;
    GUIStyleBox m_stylePressed;
    GUIStyleBox m_styleDisabled;
    GUIStyleBox m_styleSelected;

    Color m_textColorNormal;
    Color m_textColorHover;
    Color m_textColorPressed;
    Color m_textColorDisabled;

    float m_hoverScale;
    float m_depressOffsetY;
    bool m_animateTransitions;
    bool m_hovered;
    bool m_selected;
    bool m_toggleMode;

    float m_currentScale;
    float m_hoverProgress;

    std::string m_badgeText;
    boost::intrusive_ptr<Texture> m_iconTexture;
    Vector2 m_iconSize;

    std::function<void()> m_onClick;
};

} // namespace Caver

#endif // CAVER_GUIMODERNBUTTON_H
