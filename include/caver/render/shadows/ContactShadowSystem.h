// ContactShadowSystem.h — Independent, cached, receiver-aware contact
// shadow subsystem for ReCaver (Pro Vanilla & Remastered).
// Preserves ShadowComponent ABI and legacy fallback intact.
// Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_RENDER_SHADOWS_CONTACTSHADOWSYSTEM_H
#define CAVER_RENDER_SHADOWS_CONTACTSHADOWSYSTEM_H

#include "ContactShadowSettings.h"
#include "../../scene/FastVector.h"
#include "../../scene/Scene.h"

namespace Caver {

class CollisionShapeComponent;
class RenderingContext;
class Scene;
class ShadowComponent;

class ContactShadowSystem {
public:
    // Collects visible ShadowComponents, resolves multi-receiver projections
    // (with caching in Enhanced mode or legacy fallback in Original mode),
    // and submits the batched ShadowVertex draw call.
    static void RenderSceneShadows(Scene* scene,
                                   RenderingContext* context,
                                   const Matrix4& cameraMatrix,
                                   const Rectangle& visibleRect,
                                   FastVector<ShadowVertex>* outVertices);

    // Cache invalidation hooks (safe to call from destructors / lifecycle).
    static void InvalidateCaster(const ShadowComponent* caster);
    static void InvalidateReceiver(const CollisionShapeComponent* receiver);
    static void InvalidateScene(const Scene* scene);
    static void InvalidateAll();
    static void NotifyDynamicGroundMoved();
};

} // namespace Caver

#endif // CAVER_RENDER_SHADOWS_CONTACTSHADOWSYSTEM_H
