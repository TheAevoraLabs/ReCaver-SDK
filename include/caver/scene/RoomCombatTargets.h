// Process-local, opt-in combat target selection for the dedicated room worker.
#ifndef CAVER_ROOM_COMBAT_TARGETS_H
#define CAVER_ROOM_COMBAT_TARGETS_H

#include "SceneObject.h"
#include <limits>
#include <vector>

namespace Caver { class CollisionShapeComponent; }

namespace Caver { namespace RoomCombat {
struct Targets {
    const Scene* scene = nullptr;
    std::vector<SceneObject*> bodies;
    const CollisionShapeComponent* encounterTrigger = nullptr;
};
inline const Targets*& Current() {
    // The worker, its scene and the bodies all run on the simulation thread.
    static thread_local const Targets* current = nullptr;
    return current;
}
class Scope {
    const Targets* previous_;
public:
    explicit Scope(const Targets& targets) : previous_(Current()) { Current() = &targets; }
    ~Scope() { Current() = previous_; }
    Scope(const Scope&) = delete;
    Scope& operator=(const Scope&) = delete;
};
inline const Targets* For(const Scene* scene) {
    const auto* current = Current();
    return current && current->scene == scene ? current : nullptr;
}
inline bool IsBody(const SceneObject* body) {
    const auto* targets = body ? For(body->m_scene) : nullptr;
    if (!targets) return false;
    for (const auto* player : targets->bodies)
        if (player == body) return true;
    return false;
}
// A room hurtbox remains non-solid; one audited encounter sensor may treat
// its native collision enter as a hero contact without affecting physics.
inline bool AllowsEncounterContact(const CollisionShapeComponent* trigger,
                                   const SceneObject* owner, const SceneObject* body) {
    if (!owner || !body || body->m_scene != owner->m_scene) return false;
    const auto* targets = For(owner->m_scene);
    if (!targets || targets->encounterTrigger != trigger) return false;
    for (const auto* player : targets->bodies)
        if (player == body) return true;
    return false;
}
inline SceneObject* Nearest(const SceneObject& origin, const Targets& targets,
                            float radius = std::numeric_limits<float>::infinity()) {
    float best = radius * radius;
    SceneObject* result = nullptr;
    for (auto* body : targets.bodies) {
        if (!body || body == &origin || body->m_scene != targets.scene) continue;
        const auto& a = origin.m_position;
        const auto& b = body->m_position;
        const auto dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
        const auto distance = dx*dx + dy*dy + dz*dz;
        if (distance < best) { best = distance; result = body; }
    }
    return result;
}
} } // namespace Caver::RoomCombat
#endif
