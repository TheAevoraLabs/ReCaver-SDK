// Compile-only regression for CAVER_ORIGINAL ARMv7 assertion failures.
// This establishes declaration consistency, not all stock object layouts.
#include <caver/gui/GameViewController.h>
#include <caver/core/EntityClass.h>
#if !defined(__ANDROID__) || !defined(_LIBCPP_VERSION) || !defined(CAVER_ORIGINAL)
#error "Use matching Android NDK libc++ and CAVER_ORIGINAL"
#endif
#include <caver/component/BushControllerComponent.h>
#include <caver/component/ChargingMonsterControllerComponent.h>
#include <caver/component/GenericMonsterControllerComponent.h>
#include <caver/component/ShootingMonsterControllerComponent.h>
#include <caver/component/WalkingMonsterControllerComponent.h>
#include <caver/component/ParticleObjectComponent.h>
#include <caver/component/PhysicsPlatformComponent.h>
#include <caver/component/CharControllerComponent.h>
#include <caver/scene/CollisionMessage.h>

static_assert(offsetof(Caver::GroundContact, info) + offsetof(Caver::CollisionInfo, m_normal)
              == (sizeof(void*) == 4 ? 32 : 40), "message 21 normal");
static_assert(offsetof(Caver::CollisionMessageData, info) + offsetof(Caver::CollisionInfo, m_valid)
              == (sizeof(void*) == 4 ? 44 : 52), "message 7 validity");
#include <caver/gui/AttributePointsView.h>
