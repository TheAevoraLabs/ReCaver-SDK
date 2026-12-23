#ifndef CAVER_GUI_DESKTOP_SKILL_EMBLEM_H
#define CAVER_GUI_DESKTOP_SKILL_EMBLEM_H

// Display-only HUD emblem for the active powerup on desktop, anchored beside
// the ManaBar. Built on Input::GameInputButton with interaction disabled so
// ControlRegistry and GameInputButtonRegistry track it cleanly without button
// chrome. Credit: Quantum Creeper / Aevora Labs.

#if !defined(CAVER_ORIGINAL)

#include "../input/GameInputButton.h"

#include <boost/shared_ptr.hpp>
#include <string>

namespace Caver {

class Skill;
class OverlayButton;

class DesktopSkillEmblem : public Input::GameInputButton {
public:
    DesktopSkillEmblem();
    ~DesktopSkillEmblem() override;

    void TouchBegan(const FWTouch& touch) override;
    void TouchEnded(const FWTouch& touch) override;
    void TouchCancelled(const FWTouch& touch) override;

    void SetSkill(const boost::shared_ptr<Skill>& skill);
    void SetTrinket(const std::string& itemName);
    // Retains the original functional toggle; swaps only its visual frames.
    bool SetIntegratedPanel(OverlayButton& panel, bool enabled);
    void SetManaState(int currentMana, int manaCost);
    void TriggerSwapPop();
    void TriggerCastFlare();

    void Update(float deltaTime) override;
    void DrawRect(RenderingContext* context, const Rectangle& rect,
                  const Matrix4& transform) override;

private:
    Color AccentColorForSkill(const std::string& name) const;
    void ApplyVisualScale(float scale);

    std::string m_skillName;
    int m_manaCost;
    int m_currentMana;
    float m_animTime;
    float m_swapTimer;
    float m_castTimer;
};

} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)
#endif // CAVER_GUI_DESKTOP_SKILL_EMBLEM_H
