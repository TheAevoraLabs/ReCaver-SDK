#pragma once
#include "ModSupport.h"

#if CAVER_MOD_ENABLED
#include "../core/GameState.h"
#include "../scene/GameSceneController.h"
#include "../scene/Scene.h"
#include "../scene/SceneObject.h"

namespace Caver { namespace Mod {

// Engine-only, single-scene ownership. Never install the guest's camera or
// register a second Character library on the leader's scene. Game-thread
// creation and destruction must occur outside scene traversal.
class PlayerSlot final {
    GameSceneController controller_;
    static PlayerSlot*& Active() {
        static thread_local PlayerSlot* current = nullptr;
        return current;
    }
    GameSceneController* leader_ = nullptr;
    bool sharedCoins_ = false;

    static void Credit(GameState& state, int value) {
        int& balance = state.m_characterState.m_currentCoins;
        const int64_t total = balance + int64_t(value) * (state.m_coinDoublerEnabled ? 2 : 1);
        balance = total > 999 ? 999 : static_cast<int>(total);
    }
public:
    PlayerSlot() = default;
    PlayerSlot(const PlayerSlot&) = delete;
    PlayerSlot& operator=(const PlayerSlot&) = delete;

    bool AttachGuest(GameSceneController& leader, const Vector3& spawn, bool sharedCoins = false, const CharacterState* saved = nullptr) {
        if (Active() || controller_.m_scene || !leader.m_scene || !leader.m_gameState ||
            !leader.m_heroObject || leader.m_scene->UsesJoltPhysics() ||
            leader.m_scene->ObjectWithIdentifier("guest"))
            return false;

        auto& guest = controller_;
        guest.m_scene = leader.m_scene;
        guest.m_gameState.reset(new GameState(leader.m_gameState->m_gameData));
        guest.m_gameState->m_currentLevelName = leader.m_gameState->m_currentLevelName;
        auto& progress = guest.m_gameState->m_characterState;
        if (saved) progress = *saved;
        else {
            // The solo level-load path seeds new heroes at level one.
            // A zero-level player qualifies for the level-up modal at zero XP.
            progress.m_experienceLevel = 1;
            progress.m_experiencePoints = progress.ExperiencePointsRequiredForLevel(1);
        }
        GameSceneController::InitializeGameplayCamera(guest.m_cameraController, 1.f);
        GameSceneController::SeedHeroCamera(guest.m_cameraController, spawn);
        guest.m_heroSpawnPosition = spawn;
        // Rename before insertion so Scene.Find("hero") remains unambiguous.
        guest.CreateHeroObjectAt(spawn, 1, false);
        if (!guest.m_heroObject || !guest.m_charController || !guest.m_heroEntity)
            return false;
        guest.m_heroObject->SetIdentifier("guest");
        guest.AddHeroObjectToScene();
        if (guest.m_heroObject->m_scene != guest.m_scene.get()) return false;
        leader_ = &leader;
        sharedCoins_ = sharedCoins;
        Active() = this;
        return true;
    }

    static bool Owns(SceneObject* actor) {
        auto* slot = Active();
        return slot && (slot->controller_.m_heroObject == actor ||
                        slot->leader_->m_heroObject == actor);
    }

    static void GrantCoin(SceneObject* actor, int value, bool personal = false) {
        auto* slot = Active();
        if (!Owns(actor) || value <= 0) return;
        if ((slot->sharedCoins_ && !personal) || actor == slot->controller_.m_heroObject)
            Credit(*slot->controller_.m_gameState, value);
        if ((slot->sharedCoins_ && !personal) || actor == slot->leader_->m_heroObject)
            Credit(*slot->leader_->m_gameState, value);
    }

    GameSceneController& Controller() { return controller_; }

    ~PlayerSlot() {
        if (Active() == this) Active() = nullptr;
        // Adopt the reference taken by CreateHeroObjectAt. The stock
        // controller destructor does not release that reference.
        boost::intrusive_ptr<SceneObject> actor(controller_.m_heroObject, false);
        controller_.m_heroObject = nullptr;
        if (actor && actor->m_scene == controller_.m_scene.get() && actor->m_scene)
            controller_.m_scene->RemoveObject(actor, true);
    }
};

} }
#endif
