// Combatch Combat+ -- Refactored C++14 Example Mod for ReCaver-SDK
// Credit: Quantum Creeper / Aevora Labs

#ifndef RECAVER_EXAMPLE_COMBATCH_COMBAT_H
#define RECAVER_EXAMPLE_COMBATCH_COMBAT_H

#include <caver/core/Color.h>
#include <caver/core/Vector3.h>

#include <chrono>
#include <string>
#include <vector>

namespace Caver {
class RenderingContext;
class SceneObject;
}

namespace CombatchExample {

struct ArmorEntry {
    std::string itemId;
    std::string modelName;
    float damageReduction;
};

class CombatPlusMod {
public:
    static CombatPlusMod& Get();

    void Initialize();
    void Shutdown();
    void ResetRun();

private:
    CombatPlusMod();

    void RegisterArmor(const std::string& itemId, const std::string& modelName, float reduction);
    const ArmorEntry* FindArmor(const std::string& itemId) const;

    void OnUpdate(float scaledDt);
    void OnRender(Caver::RenderingContext* ctx);
    void OnHit(Caver::SceneObject* attacker, Caver::SceneObject* target, float* damage);
    void TriggerSlowMo(float durationSec, float timeScale,
                       const Caver::Vector3& focus, float zoomScale, float shake);

    bool m_initialized;
    std::vector<ArmorEntry> m_armors;

    int m_comboHits;
    float m_comboTimer;
    float m_comboMaxWindow;

    int m_killStreak;
    int m_totalKills;
    float m_killTimer;

    float m_cinematicTimer;
    float m_cinematicDuration;
    float m_cinematicTimeScale;
    float m_cinematicZoom;
    float m_cinematicShake;
    Caver::Vector3 m_cinematicFocus;

    std::string m_bannerTitle;
    float m_bannerTimer;
    float m_bannerDuration;
    Caver::Color m_bannerColor;

    std::chrono::steady_clock::time_point m_lastWallTime;
};

} // namespace CombatchExample

#endif // RECAVER_EXAMPLE_COMBATCH_COMBAT_H
