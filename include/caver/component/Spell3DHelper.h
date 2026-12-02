#ifndef CAVER_COMPONENT_SPELL3D_HELPER_H
#define CAVER_COMPONENT_SPELL3D_HELPER_H

// Shared 3D spatial combat & particle helpers for Hiro's 4 vanilla magic spells
// when cast inside a 3D world session (IsWorld3DActive() == true).
// 2D sessions never call into this path.
// Copyright (c) Quantum Creeper / Aevora Labs.

#include <cmath>
#include <vector>

#include "../core/Color.h"
#include "../core/Vector3.h"
#include "../physics/World3DSession.h"
#include "../render/Particle3D.h"
#include "../scene/Scene.h"
#include "../scene/SceneObject.h"
#include "CharController3DComponent.h"
#include "DamageComponent.h"
#include "EntityComponent.h"
#include "HealthComponent.h"

namespace Caver {
namespace Spell3D {

inline Vector3 ForwardDir3D(SceneObject* caster) {
    if (caster) {
        if (auto* ctrl3d = static_cast<CharController3DComponent*>(
                caster->ComponentWithInterface(CharController3DComponent::Interface()))) {
            const float yaw = ctrl3d->GetYaw();
            return Vector3(std::sin(yaw), 0.0f, std::cos(yaw));
        }
        if (auto* entity = static_cast<EntityComponent*>(
                caster->ComponentWithInterface(EntityComponent::Interface()))) {
            return Vector3(entity->m_facingDirection < 0 ? -1.0f : 1.0f, 0.0f, 0.0f);
        }
    }
    return Vector3(1.0f, 0.0f, 0.0f);
}

inline SceneObject* ResolveObject(void* userData) {
    if (!userData)
        return nullptr;
    ReferenceCountedObject* rco = static_cast<ReferenceCountedObject*>(userData);
    if (SceneObject* obj = dynamic_cast<SceneObject*>(rco))
        return obj;
    if (Component* comp = dynamic_cast<Component*>(rco))
        return comp->m_object;
    return nullptr;
}

inline int ApplySphereDamage(Scene* scene, SceneObject* caster, const Vector3& center,
                             float radius, int damageAmount, const Vector3& knockDir,
                             bool coneOnly = false, const Vector3& coneFwd = Vector3()) {
    if (!scene || !scene->UsesJoltPhysics())
        return 0;
    World3DSession* world = scene->GetWorld3DSession();
    if (!world)
        return 0;

    std::vector<OverlapHit3D> hits = world->OverlapSphere(center, radius, ~0u);
    std::vector<SceneObject*> damaged;
    int hitCount = 0;

    for (size_t i = 0; i < hits.size(); ++i) {
        SceneObject* target = ResolveObject(hits[i].userData);
        if (!target || target == caster)
            continue;
        bool seen = false;
        for (size_t k = 0; k < damaged.size(); ++k) {
            if (damaged[k] == target) { seen = true; break; }
        }
        if (seen)
            continue;
        damaged.push_back(target);

        if (coneOnly) {
            Vector3 toT(target->m_position.x - center.x, 0.0f, target->m_position.z - center.z);
            float len = std::sqrt(toT.x * toT.x + toT.z * toT.z);
            if (len > 1e-3f) {
                float dot = (toT.x / len) * coneFwd.x + (toT.z / len) * coneFwd.z;
                if (dot < 0.35f)
                    continue;
            }
        }

        auto* health = static_cast<HealthComponent*>(
            target->ComponentWithInterface(HealthComponent::Interface()));
        if (!health || health->m_dead)
            continue;

        DamageImpact impact{};
        impact.m_object.reset(target);
        impact.m_position = Vector2(target->m_position);
        impact.m_direction = Vector2(knockDir.x, 0.0f);
        impact.m_impact = Vector4{knockDir.x * 6.0f, 4.0f, knockDir.z * 6.0f, 0.0f};
        health->TakeDamageWithImpact(&impact);
        if (!health->m_dead && damageAmount > 0)
            health->TakeDamage(damageAmount);
        ++hitCount;
    }
    return hitCount;
}

inline void EmitBurst(const Vector3& center, int count, float speed, float size,
                      float lifetime, const Color& color) {
    const int n = count > 0 ? count : 1;
    const float goldenAngle = 2.39996323f;
    for (int i = 0; i < n; ++i) {
        // Fibonacci sphere distribution for true 3D spherical bursts
        const float y = 1.0f - (2.0f * (static_cast<float>(i) + 0.5f)) / static_cast<float>(n);
        const float r = std::sqrt(std::max(0.0f, 1.0f - y * y));
        const float theta = goldenAngle * static_cast<float>(i);
        const Vector3 dir(std::cos(theta) * r, y * 0.85f + 0.15f, std::sin(theta) * r);
        const float spdVar = speed * (0.65f + 0.55f * ((i * 37) % 11) / 10.0f);
        Particle3D::EmitEx(center, Vector3(dir.x * spdVar, dir.y * spdVar, dir.z * spdVar),
                           size, size * 0.2f, lifetime, color, true, -220.0f, 3.0f);
    }
}

inline void EmitShockwaveRing3D(const Vector3& center, int count, float speed,
                                float startSize, float endSize, float lifetime,
                                const Color& color, bool additive = true) {
    const int n = count > 0 ? count : 1;
    for (int i = 0; i < n; ++i) {
        const float ang = static_cast<float>(i) * (6.2831853f / static_cast<float>(n));
        const Vector3 vel(std::cos(ang) * speed, 8.0f, std::sin(ang) * speed);
        Particle3D::EmitEx(center, vel, startSize, endSize, lifetime, color, additive, 0.0f, 3.8f);
    }
}

inline void EmitConeFlame3D(const Vector3& origin, const Vector3& fwd, float speed,
                            float spreadRad, int count, float startSize, float endSize,
                            float lifetime, const Color& color, bool additive, float gravityY) {
    static unsigned int s_seed = 0x13579BDFu;
    const auto nextRand = []() -> float {
        s_seed = s_seed * 1664525u + 1013904223u;
        return static_cast<float>((s_seed >> 8) & 0xFFFFu) / 65535.0f;
    };
    const Vector3 right(-fwd.z, 0.0f, fwd.x);
    const Vector3 up(0.0f, 1.0f, 0.0f);
    for (int i = 0; i < count; ++i) {
        const float a = nextRand() * 6.2831853f;
        const float r = std::tan(spreadRad * (0.25f + 0.75f * nextRand()));
        const float rx = std::cos(a) * r;
        const float ry = std::sin(a) * r;
        Vector3 dir(fwd.x + right.x * rx + up.x * ry,
                    fwd.y + right.y * rx + up.y * ry,
                    fwd.z + right.z * rx + up.z * ry);
        const float len = std::sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        if (len > 1e-4f) { dir.x /= len; dir.y /= len; dir.z /= len; }
        const float spd = speed * (0.75f + 0.5f * nextRand());
        Particle3D::EmitEx(origin, Vector3(dir.x * spd, dir.y * spd, dir.z * spd),
                           startSize, endSize, lifetime, color, additive, gravityY, 1.8f);
    }
}

} // namespace Spell3D
} // namespace Caver

#endif // CAVER_COMPONENT_SPELL3D_HELPER_H
