#ifndef CAVER_EXPERIENCEBAR_H
#define CAVER_EXPERIENCEBAR_H

#include "caver/core/NativeLayout.h"
#include <string>
#include <boost/shared_ptr.hpp>

#include "GUIView.h"
#include "GUISlider.h"
#include "FontText.h"

namespace Caver {

class GameState;
class GUIAnimation;

class ExperienceBar : public GUIView {
public:
    ExperienceBar();
    ~ExperienceBar() override;

    void LayoutSubviews() override;
    void Update(float deltaTime) override;
    void DrawRect(RenderingContext* context, const Rectangle& rect,
                  const Matrix4& transform) override;

    void InitWithGameState(const boost::shared_ptr<GameState>& gameState);
    void UpdateExperience();
    void SetExperience(int level, int currentExp, int prevLevelExp, int nextLevelExp);
    void UpdateText();
    void SetOverlayMode(bool autoFadeOut, bool compactText) {
        m_autoFadeOut = autoFadeOut;
        m_compactText = compactText;
    }

    boost::shared_ptr<GUISlider> slider() const { return m_slider; }
    int level() const { return m_level; }
    int currentExp() const { return m_currentExp; }

    boost::shared_ptr<GUISlider> m_slider;       // +256
    boost::shared_ptr<GameState> m_gameState;    // +272
    bool m_levelUpMode;                          // +288 (level up mode in CharacterView)
    char _pad289[3];                             // +289..291
    int m_level;                                 // +292
    int m_currentExp;                            // +296
    int m_prevLevelExp;                          // +300
    int m_nextLevelExp;                          // +304
    int m_expToGain;                             // +308
    FontText m_fontText[3];                      // +312, +552, +792
    bool m_autoFadeOut;                          // +1032 (auto-fadeout HUD mode)
    bool m_compactText;                          // +1033 (compact "+XP" HUD text format)
    char _pad1034[6];                            // +1034..1039
    boost::shared_ptr<GUIAnimation> m_animation; // +1040
};

#if !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(ExperienceBar) == CAVER_LAYOUT_VALUE(1056, 796), "ExperienceBar layout mismatch");
#endif

} // namespace Caver

#endif // CAVER_EXPERIENCEBAR_H
