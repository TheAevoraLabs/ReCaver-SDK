#ifndef CAVER_SCENE_COLLISION_MESSAGE_H
#define CAVER_SCENE_COLLISION_MESSAGE_H
#include "../physics/CollisionShape.h"
namespace Caver {
class CollisionShapeComponent;
// The existing message 7 payload, shared with typed collision receivers.
struct CollisionMessage {
    CollisionShapeComponent* first;
    CollisionShapeComponent* second;
    CollisionInfo info;
};
}
#endif
