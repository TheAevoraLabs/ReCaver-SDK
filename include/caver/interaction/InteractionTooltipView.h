// Modern PC/Console Contextual Interaction Tooltip Pill View.
// Credit: Quantum Creeper / Aevora Labs.

#ifndef CAVER_INTERACTION_INTERACTION_TOOLTIP_VIEW_H
#define CAVER_INTERACTION_INTERACTION_TOOLTIP_VIEW_H

#if !defined(CAVER_ORIGINAL)

#include <boost/intrusive_ptr.hpp>
#include <boost/shared_ptr.hpp>
#include <string>

#include "InteractionService.h"
#include "../core/Color.h"
#include "../gui/GUIView.h"
#include "../render/Sprite.h"

namespace Caver {

class Font;
class GameSceneView;
class RenderingContext;
class Texture;

namespace Interaction {

class InteractionTooltipView : public GUIView {
public:
    explicit InteractionTooltipView(GameSceneView* ownerSceneView = nullptr);
    ~InteractionTooltipView() override;

    void Update(float deltaTime) override;
    void DrawRect(RenderingContext* context, const Rectangle& rect,
                  const Matrix4& transform) override;
    void LayoutSubviews() override;

private:
    void EnsureResourcesInitialized();
    bool ShouldSuppressTooltip() const;
    float MeasureTextWidth(const std::string& text) const;
    float ComputeBaselineY(float boxY, float boxH) const;
    void DrawSolidRect(const Rectangle& rect, const Color& color);
    void DrawBorderedPanel(const Rectangle& rect,
                           const Color& fillColor,
                           const Color& borderColor,
                           float borderWidth = 1.0f);
    float DrawGlyphRun(float x, float y, const std::string& text,
                       const Color& color, float shadowAlphaScale = 0.85f);

    GameSceneView* m_ownerSceneView;
    bool m_resourcesInitialized;

    InteractionPrompt m_lastVisiblePrompt;
    float m_alpha;

    boost::shared_ptr<Font> m_font;
    boost::intrusive_ptr<Texture> m_whiteTexture;
    Sprite m_quadSprite;
    Sprite m_textSprite;
};

} // namespace Interaction
} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)

#endif // CAVER_INTERACTION_INTERACTION_TOOLTIP_VIEW_H
