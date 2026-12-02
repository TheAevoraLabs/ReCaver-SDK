// Reusable data-driven GUI context menu rendered with 2-batch Sprite drawing.
// Credit: Quantum Creeper / Aevora Labs.

#ifndef CAVER_TEXT_GUICONTEXTMENU_H
#define CAVER_TEXT_GUICONTEXTMENU_H

#if !defined(CAVER_ORIGINAL)

#include <boost/intrusive_ptr.hpp>
#include <boost/shared_ptr.hpp>
#include <functional>
#include <string>
#include <vector>

#include "../core/Color.h"
#include "../core/Rectangle.h"
#include "../core/Vector2.h"
#include "../gui/GUIView.h"
#include "../render/Sprite.h"

namespace Caver {

class Font;
class RenderingContext;
class Texture;

struct ContextMenuItem {
    std::string id;
    std::string label;
    std::string shortcut;
    bool enabled;
    bool separator;
    std::function<void()> onSelect;

    ContextMenuItem() : enabled(true), separator(false) {}

    ContextMenuItem(const std::string& id_,
                    const std::string& label_,
                    const std::string& shortcut_,
                    bool enabled_,
                    bool separator_,
                    std::function<void()> onSelect_)
        : id(id_),
          label(label_),
          shortcut(shortcut_),
          enabled(enabled_),
          separator(separator_),
          onSelect(onSelect_) {}
};

class GUIContextMenu : public GUIView {
public:
    GUIContextMenu();
    ~GUIContextMenu() override;

    void ShowAt(const Vector2& guiPos, const Vector2& viewportSize,
                std::vector<ContextMenuItem> items);
    void Hide();
    bool IsVisible() const { return m_visible; }
    const Rectangle& MenuRect() const { return m_menuRect; }

    bool OnPointerMove(const Vector2& guiPos);
    bool OnPointerDown(const Vector2& guiPos, int button = 1);

    // GUIView overrides
    void DrawRect(RenderingContext* context, const Rectangle& rect,
                  const Matrix4& transform) override;
    void TouchBegan(const FWTouch& touch) override;

private:
    void EnsureResourcesInitialized();
    void RebuildGeometry(const Vector2& guiPos, const Vector2& viewportSize);
    int HitTestItem(const Vector2& guiPos) const;
    void DrawSolidRect(const Rectangle& rect, const Color& color);
    void DrawBorderedPanel(const Rectangle& rect, const Color& fillColor,
                           const Color& borderColor, float borderWidth);
    float DrawGlyphRun(float x, float y, const std::string& text,
                       const Color& color, float shadowAlphaScale);
    float ComputeBaselineY(float boxY, float boxH) const;

    bool m_visible;
    bool m_resourcesInitialized;
    int m_hoveredIndex;
    std::vector<ContextMenuItem> m_items;
    std::vector<Rectangle> m_itemRects;
    Rectangle m_menuRect;

    boost::shared_ptr<Font> m_font;
    boost::intrusive_ptr<Texture> m_whiteTexture;
    Sprite m_quadSprite;
    Sprite m_textSprite;
};

} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)

#endif // CAVER_TEXT_GUICONTEXTMENU_H
