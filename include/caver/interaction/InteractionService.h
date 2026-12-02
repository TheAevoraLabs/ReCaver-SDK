// Contextual Interaction Service for CaverEngine.
// Credit: Quantum Creeper / Aevora Labs.

#ifndef CAVER_INTERACTION_INTERACTION_SERVICE_H
#define CAVER_INTERACTION_INTERACTION_SERVICE_H

#if !defined(CAVER_ORIGINAL)

#include <map>
#include <string>

namespace Caver {

class GameSceneController;

namespace Interaction {

enum class InteractionKind {
    None = 0,
    Use,
    Pickup,
    Throw,
    Talk,
    EnterPortal,
    Custom
};

struct InteractionPrompt {
    InteractionKind kind = InteractionKind::None;
    std::string actionLabel;
    std::string keyBadge;
    std::string targetName;
    int priority = 0;
    bool available = false;
};

const char* InteractionKindName(InteractionKind kind);

class InteractionService {
public:
    static InteractionService& Get();

    void UpdateFromScene(GameSceneController* sc, bool isDesktop);
    InteractionPrompt CurrentPrompt() const;

    void SetCustomPrompt(const std::string& id,
                         const std::string& label,
                         const std::string& key,
                         int priority);
    void ClearCustomPrompt(const std::string& id);
    void ClearAllCustomPrompts();

private:
    InteractionService() = default;
    InteractionService(const InteractionService&) = delete;
    InteractionService& operator=(const InteractionService&) = delete;

    InteractionPrompt m_scenePrompt;
    std::map<std::string, InteractionPrompt> m_customPrompts;
};

} // namespace Interaction
} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)

#endif // CAVER_INTERACTION_INTERACTION_SERVICE_H
