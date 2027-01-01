#include <caver/scene/ObjectTemplate.h>
#include <caver/component/Component.h>
#include <caver/core/GameEventManager.h>
#include <caver/gui/GameViewController.h>
#include <caver/gui/GUIWindow.h>
#include <cstddef>
#include <type_traits>

using namespace Caver;
constexpr bool wide = sizeof(void*) == 8;
static_assert(sizeof(SceneObject) == (wide ? 312 : 228), "SceneObject size");
static_assert(sizeof(ObjectTemplate) == (wide ? 328 : 236), "ObjectTemplate size");
static_assert(offsetof(SceneObject, m_parent) == (wide ? 48 : 24), "parent");
static_assert(offsetof(SceneObject, m_position) == (wide ? 128 : 72), "position");
static_assert(offsetof(SceneObject, m_components) == (wide ? 208 : 152), "components");
static_assert(offsetof(Component, m_parentComponentIdentifier) == (wide ? 36 : 20), "parent ID");
static_assert(offsetof(Component, m_fromTemplate) == (wide ? 48 : 28), "inheritance");
static_assert(std::is_convertible<GameViewController*, IGameEventResponder*>::value, "responder");
#if defined(__arm__)
static_assert(kSceneObjectLayoutV2 == ((sizeof(SceneObject) << 16) | offsetof(SceneObject, m_components)),
              "layout revision must match the actual scene declaration");
#endif

#include <caver/component/BoneControlledCollisionShapeComponent.h>
static_assert(std::is_base_of<ShapeComponent, CollisionShapeComponent>::value, "shape interface");
static_assert(offsetof(CollisionShapeComponent, m_shape) == (wide ? 104 : 56), "base shape");
static_assert(offsetof(CollisionShapeComponent, m_gridEntry) == (wide ? 440 : 272), "grid entry");
static_assert(offsetof(BoneControlledCollisionShapeComponent, m_modelOutlet) == (wide ? 504 : 324), "model outlet");
static_assert(sizeof(BoneControlledCollisionShapeComponent) == (wide ? 568 : 356), "bone shape");
#if defined(__arm__)
static_assert(kCollisionLayoutV2 == 0x01440038u, "collision contract");
#endif

#include <caver/component/MonsterDeathControllerComponent.h>
static_assert(sizeof(MonsterDeathControllerComponent) == (wide ? 192 : 124), "death controller");
