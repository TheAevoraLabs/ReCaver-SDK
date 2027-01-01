// One translation unit using all three of the independent stock layout options.
#include <caver/scene/GameSceneController.h>
#include <caver/render/Texture.h>
#include <caver/component/DamageComponent.h>
#include <caver/component/HealthComponent.h>
#include <cstddef>
using namespace Caver;
static_assert(sizeof(GameSceneController) == 268, "scene controller allocation");
static_assert(offsetof(GameSceneController, m_scene) == 16, "scene");
static_assert(offsetof(GameSceneController, m_cameraController) == 28, "camera");
static_assert(offsetof(GameSceneController, m_heroObject) == 164, "hero");
static_assert(offsetof(GameSceneController, m_equipmentManager) == 184, "equipment");
static_assert(offsetof(GameSceneController, m_target) == 248, "target");
static_assert(offsetof(GameSceneController, m_experienceTimer) == 256, "timer");
static_assert(offsetof(GameSceneController, m_field388) == 264, "last word");
static_assert(sizeof(HealthComponent) == 132 && sizeof(DamageImpact) == 52, "combat");
