// ReCaver Modular Minecraft-Style F3 Debug HUD Overlay
// Credit: Quantum Creeper / Aevora Labs

#ifndef CAVER_CONSOLE_F3DEBUGOVERLAY_H
#define CAVER_CONSOLE_F3DEBUGOVERLAY_H

#if !defined(CAVER_ORIGINAL)

#include <boost/intrusive_ptr.hpp>
#include <boost/shared_ptr.hpp>
#include <string>

#include "../core/Color.h"
#include "../gui/GUIView.h"
#include "../render/Sprite.h"

namespace Caver {

class Font;
class GameSceneView;
class RenderingContext;
class Texture;

namespace Console {

enum class F3Mode {
    Off = 0,
    Compact = 1,
    Expanded = 2
};

class F3DebugOverlay : public GUIView {
public:
    explicit F3DebugOverlay(GameSceneView* ownerSceneView = nullptr);
    ~F3DebugOverlay() override;

    static F3DebugOverlay* ActiveOverlay();

    F3Mode GetMode() const { return m_mode; }
    void SetMode(F3Mode mode);
    void ToggleCompact();
    void ToggleExpanded();
    bool IsVisible() const;

    void Update(float deltaTime) override;
    void DrawRect(RenderingContext* context, const Rectangle& rect,
                  const Matrix4& transform) override;
    void LayoutSubviews() override;
#if defined(__ANDROID__)
    bool PointInside(const Vector2& point) const override;
    void TouchBegan(const FWTouch& touch) override;
#endif

private:
    void EnsureResourcesInitialized();
    float MeasureTextWidth(const std::string& text) const;
    void DrawSolidRect(const Rectangle& rect, const Color& color);
    void DrawBorderedPanel(const Rectangle& rect, const Color& fillColor,
                           const Color& borderColor, float borderWidth = 1.0f);
    float DrawGlyphRun(float x, float y, const std::string& text,
                       const Color& color, float shadowAlphaScale = 0.85f);
    float ComputeBaselineY(float boxY, float boxH) const;
    void DrawFrameGraph(float rightEdgeX, float bottomY, float maxWidth);

    GameSceneView* m_ownerSceneView;
    F3Mode m_mode;
    bool m_resourcesInitialized;

    boost::shared_ptr<Font> m_font;
    boost::intrusive_ptr<Texture> m_whiteTexture;
    Sprite m_quadSprite;
    Sprite m_textSprite;
#if defined(__ANDROID__)
    Rectangle m_expandButtonRect;
#endif
};

} // namespace Console
} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)

#endif // CAVER_CONSOLE_F3DEBUGOVERLAY_H
