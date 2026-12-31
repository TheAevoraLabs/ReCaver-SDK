// Combatch Combat+ -- Refactored C++14 Example Mod for ReCaver-SDK
// Extracted and simplified from CombatchPlus (armor resolver, combo ranks,
// kill-streak slow-mo cinematics, and NativeHook diagnostics).
// Credit: Quantum Creeper / Aevora Labs

#include "CombatchCombat.h"

#include <caver/component/HealthComponent.h>
#include <caver/mod/ModEvents.h>
#include <caver/mod/ModLoader.h>
#include <caver/mod/ModSupport.h>

#if !CAVER_MOD_ENABLED
#error "Build this native example with CAVER_MOD_SUPPORT=1, never CAVER_ORIGINAL"
#endif
#include <caver/mod/NativeHook.h>
#include <caver/render/RenderingContext.h>
#include <caver/scene/Scene.h>
#include <caver/scene/SceneObject.h>

#include <algorithm>
#include <cstdio>

namespace CombatchExample {

namespace {

bool IsHeroOrHeroChild(const Caver::SceneObject* obj) {
    if (!obj) return false;
    if (obj->m_identifier == "hero") return true;
    if (obj->m_parent && obj->m_parent->m_identifier == "hero") return true;
    return false;
}

Caver::HealthComponent* FindHealth(Caver::SceneObject* obj) {
    if (!obj) return nullptr;
    for (size_t i = 0; i < obj->m_components.size(); ++i) {
        if (auto* hc = dynamic_cast<Caver::HealthComponent*>(obj->m_components[i].get())) {
            return hc;
        }
    }
    return nullptr;
}

bool IsLastLivingEnemy(Caver::Scene* scene, const Caver::SceneObject* dyingTarget) {
    if (!scene || !dyingTarget) return false;
    std::vector<boost::intrusive_ptr<Caver::SceneObject> > objects;
    scene->GetAllObjects(&objects);
    for (size_t i = 0; i < objects.size(); ++i) {
        Caver::SceneObject* obj = objects[i].get();
        if (!obj || obj == dyingTarget || IsHeroOrHeroChild(obj)) continue;
        Caver::HealthComponent* hc = FindHealth(obj);
        if (hc && hc->m_currentHealth > 0.0f && hc->m_maxHealth > 0.0f) {
            return false;
        }
    }
    return true;
}

struct RankStyle {
    const char* letter;
    const char* label;
    Caver::Color color;
};

RankStyle RankForCombo(int hits) {
    if (hits >= 50) return { "SSS", "GODLIKE",   Caver::Color(255, 70, 210, 255) };
    if (hits >= 30) return { "SS",  "SAVAGE",    Caver::Color(255, 95, 60, 255) };
    if (hits >= 20) return { "S",   "OVERDRIVE", Caver::Color(255, 205, 45, 255) };
    if (hits >= 15) return { "A",   "BRUTAL",    Caver::Color(255, 145, 40, 255) };
    if (hits >= 10) return { "B",   "FIERCE",    Caver::Color(0, 225, 255, 255) };
    if (hits >= 5)  return { "C",   "CHAIN",     Caver::Color(90, 240, 175, 255) };
    return                 { "D",   "HIT",       Caver::Color(200, 225, 245, 255) };
}

} // namespace

CombatPlusMod& CombatPlusMod::Get() {
    static CombatPlusMod instance;
    return instance;
}

CombatPlusMod::CombatPlusMod()
    : m_initialized(false)
    , m_comboHits(0)
    , m_comboTimer(0.0f)
    , m_comboMaxWindow(3.2f)
    , m_killStreak(0)
    , m_totalKills(0)
    , m_killTimer(0.0f)
    , m_cinematicTimer(0.0f)
    , m_cinematicDuration(0.0f)
    , m_cinematicTimeScale(1.0f)
    , m_cinematicZoom(1.0f)
    , m_cinematicShake(0.0f)
    , m_bannerTimer(0.0f)
    , m_bannerDuration(0.0f)
    , m_bannerColor(255, 205, 45, 255)
{
    m_lastWallTime = std::chrono::steady_clock::now();
}

void CombatPlusMod::RegisterArmor(const std::string& itemId, const std::string& modelName, float reduction) {
    ArmorEntry entry;
    entry.itemId = itemId;
    entry.modelName = modelName;
    entry.damageReduction = reduction;
    m_armors.push_back(entry);
}

const ArmorEntry* CombatPlusMod::FindArmor(const std::string& itemId) const {
    for (size_t i = 0; i < m_armors.size(); ++i) {
        if (m_armors[i].itemId == itemId) {
            return &m_armors[i];
        }
    }
    return nullptr;
}

void CombatPlusMod::Initialize() {
    if (m_initialized) return;
    m_initialized = true;

    std::fprintf(stderr, "[CombatchPlus] Initializing (%s)\n",
                 Caver::Mod::NativeHook::GetInfo());

    RegisterArmor("", "hiro", 0.0f);
    RegisterArmor("platearmor", "hiro_plated", 0.25f);
    RegisterArmor("magicarmor", "hiro_magicplated", 0.25f);
    RegisterArmor("reionna", "hiro_reionna", 0.25f);
    RegisterArmor("rai", "hiro_rai", 0.25f);
    RegisterArmor("moc", "hiro_moc", 0.35f);

    Caver::Mod::Events::OnResolveArmorModel([this](const std::string& armorItemName) -> std::string {
        const ArmorEntry* cfg = this->FindArmor(armorItemName);
        if (cfg) {
            return cfg->modelName;
        }
        if (armorItemName.rfind("hiro_", 0) == 0) {
            return armorItemName;
        }
        return "";
    });

    Caver::Mod::Events::OnSceneLoaded([this](Caver::Scene*, const std::string& levelName) {
        std::fprintf(stderr, "[CombatchPlus] Scene loaded: %s\n", levelName.c_str());
        this->ResetRun();
    });

    Caver::Mod::Events::OnHeroSwing([](Caver::SceneObject*, int comboIndex, int facing) {
        if (comboIndex >= 2) {
            std::fprintf(stderr, "[CombatchPlus] Finisher swing combo=%d facing=%d\n",
                         comboIndex, facing);
        }
    });

    Caver::Mod::Events::OnHeroCastSkill([](Caver::SceneObject*, const std::string& spell, int) {
        std::fprintf(stderr, "[CombatchPlus] Skill cast: %s\n", spell.c_str());
    });

    Caver::Mod::Events::OnEntityTakeDamageWithSource(
        [this](Caver::SceneObject* attacker, Caver::SceneObject* target, float* damage) -> bool {
            this->OnHit(attacker, target, damage);
            return true;
        }
    );

    Caver::Mod::Events::OnPostUpdate([this](float dt) {
        this->OnUpdate(dt);
    });

    Caver::Mod::Events::OnPostRender([this](Caver::RenderingContext* ctx) {
        this->OnRender(ctx);
    });
}

void CombatPlusMod::Shutdown() {
    if (!m_initialized) return;
    ResetRun();
    m_initialized = false;
    std::fprintf(stderr, "[CombatchPlus] Shutdown complete.\n");
}

void CombatPlusMod::ResetRun() {
    m_comboHits = 0;
    m_comboTimer = 0.0f;
    m_killStreak = 0;
    m_killTimer = 0.0f;
    m_cinematicTimer = 0.0f;
    m_bannerTimer = 0.0f;
    Caver::Mod::SetTimeScale(1.0f);
    Caver::Mod::SetCinematicCamera(false, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
}

void CombatPlusMod::TriggerSlowMo(float durationSec, float timeScale,
                                  const Caver::Vector3& focus, float zoomScale, float shake) {
    m_cinematicDuration = durationSec;
    m_cinematicTimer = durationSec;
    m_cinematicTimeScale = timeScale;
    m_cinematicFocus = focus;
    m_cinematicZoom = zoomScale;
    m_cinematicShake = shake;
    Caver::Mod::SetTimeScale(timeScale);
    Caver::Mod::SetCinematicCamera(true, focus.x, focus.y, focus.z, zoomScale, shake);
}

void CombatPlusMod::OnHit(Caver::SceneObject* attacker, Caver::SceneObject* target, float* damage) {
    if (!target || !damage || *damage <= 0.0f) return;
    if (!IsHeroOrHeroChild(attacker) || IsHeroOrHeroChild(target)) return;

    m_comboHits++;
    m_comboTimer = m_comboMaxWindow;

    // Bonus combo scaling above 10 hits
    if (m_comboHits >= 10) {
        *damage *= 1.15f;
    }

    RankStyle rank = RankForCombo(m_comboHits);
    if (m_comboHits == 5 || m_comboHits == 10 || m_comboHits == 20 || m_comboHits == 30 || m_comboHits == 50) {
        m_bannerTitle = std::string(rank.letter) + " - " + rank.label;
        m_bannerColor = rank.color;
        m_bannerDuration = 1.6f;
        m_bannerTimer = m_bannerDuration;
    }

    Caver::HealthComponent* hc = FindHealth(target);
    if (hc && hc->m_currentHealth > 0.0f && (*damage >= hc->m_currentHealth)) {
        m_totalKills++;
        m_killStreak++;
        m_killTimer = 4.5f;

        Caver::Scene* scene = Caver::Mod::ModLoader::Get().Context().scene;
        if (IsLastLivingEnemy(scene, target)) {
            TriggerSlowMo(0.75f, 0.25f, target->m_position, 1.18f, 4.0f);
        } else if (m_killStreak >= 3) {
            TriggerSlowMo(0.35f, 0.45f, target->m_position, 1.10f, 2.5f);
        }
    }
}

void CombatPlusMod::OnUpdate(float scaledDt) {
    auto now = std::chrono::steady_clock::now();
    float wallDt = std::chrono::duration<float>(now - m_lastWallTime).count();
    m_lastWallTime = now;
    if (wallDt < 0.0f || wallDt > 0.1f) wallDt = 0.016f;

    if (m_comboTimer > 0.0f) {
        m_comboTimer -= scaledDt;
        if (m_comboTimer <= 0.0f) {
            m_comboHits = 0;
        }
    }

    if (m_killTimer > 0.0f) {
        m_killTimer -= scaledDt;
        if (m_killTimer <= 0.0f) {
            m_killStreak = 0;
        }
    }

    if (m_bannerTimer > 0.0f) {
        m_bannerTimer -= wallDt;
    }

    if (m_cinematicTimer > 0.0f) {
        m_cinematicTimer -= wallDt;
        if (m_cinematicTimer <= 0.0f) {
            Caver::Mod::SetTimeScale(1.0f);
            Caver::Mod::SetCinematicCamera(false, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
        } else {
            float t = m_cinematicTimer / std::max(0.001f, m_cinematicDuration);
            float scale = m_cinematicTimeScale + (1.0f - m_cinematicTimeScale) * (1.0f - t);
            Caver::Mod::SetTimeScale(scale);
        }
    }
}

void CombatPlusMod::OnRender(Caver::RenderingContext* ctx) {
    if (!ctx) return;
    // Render lightweight combo state or extend with FontLibrary / GUILuaButton overlays.
    (void)m_bannerTitle;
    (void)m_bannerColor;
}

} // namespace CombatchExample

extern "C" {

#if defined(_WIN32)
__declspec(dllexport)
#else
__attribute__((visibility("default")))
#endif
void recaver_mod_init(void) {
    CombatchExample::CombatPlusMod::Get().Initialize();
}

#if defined(_WIN32)
__declspec(dllexport)
#else
__attribute__((visibility("default")))
#endif
void recaver_mod_shutdown(void) {
    CombatchExample::CombatPlusMod::Get().Shutdown();
}

} // extern "C"
