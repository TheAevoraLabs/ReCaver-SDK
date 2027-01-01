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
