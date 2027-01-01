#ifndef CAVER_SCENE_COLLISION_MESSAGE_H
#define CAVER_SCENE_COLLISION_MESSAGE_H

#include <cstddef>
#include "../physics/CollisionShape.h"

namespace Caver {
class Component;
class CollisionShapeComponent;

// Scene collision (7) and parent forwarding (9). Both shapes are borrowed
// for synchronous dispatch. Keep the class name used by HandleGroundCollision.
struct CollisionMessageData {
    CollisionShapeComponent* first;
    CollisionShapeComponent* second;
    CollisionInfo info;
};
using CollisionMessage = CollisionMessageData;

// Ground contact (21) carries the current retest result. A 3D wall report
// originates at a Body3DComponent and has no opposing 2D shape.
struct GroundContact {
    Component* source;
    CollisionShapeComponent* second;
    CollisionInfo info;
};

static_assert(sizeof(CollisionInfo) == 40 && alignof(CollisionInfo) == 4, "contact report");
static_assert(offsetof(CollisionInfo, m_velocity) == 8 &&
              offsetof(CollisionInfo, m_otherVelocity) == 16 &&
              offsetof(CollisionInfo, m_normal) == 24 &&
              offsetof(CollisionInfo, m_depth) == 32 &&
              offsetof(CollisionInfo, m_valid) == 36, "contact fields");
static_assert(sizeof(CollisionMessageData) == CAVER_LAYOUT_VALUE(56, 48) &&
              sizeof(GroundContact) == sizeof(CollisionMessageData), "collision payload size");
static_assert(alignof(CollisionMessageData) == alignof(void*) &&
              alignof(GroundContact) == alignof(void*), "collision payload alignment");
static_assert(offsetof(CollisionMessageData, second) == sizeof(void*) &&
              offsetof(GroundContact, second) == sizeof(void*) &&
              offsetof(CollisionMessageData, info) == 2 * sizeof(void*) &&
              offsetof(GroundContact, info) == 2 * sizeof(void*), "collision payload prefix");
}
#endif
