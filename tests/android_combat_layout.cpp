#include "caver/component/HealthComponent.h"
#include "caver/component/DamageComponent.h"
#include <cstddef>
#include <type_traits>
using namespace Caver;
#if !defined(__ANDROID__) || !defined(_LIBCPP_VERSION)
#error Use the supported Android NDK libc++ targets for the recovered offsets.
#endif
#define ABI_OFFSET(Type, member, arm64, arm32) \
    static_assert(offsetof(Type, member) == (sizeof(void*) == 8 ? arm64 : arm32), #Type "::" #member)
#if defined(CAVER_SDK_STOCK_1413_ARMV7_COMBAT_LAYOUT)
static_assert(sizeof(HealthComponent) == 132, "Stock ARMv7 HealthComponent allocation");
static_assert(sizeof(DamageComponent) == 132, "Stock ARMv7 DamageComponent allocation");
static_assert(sizeof(DamageImpact) == 52, "Stock ARMv7 DamageImpact vector stride");
#else
static_assert(sizeof(HealthComponent) == (sizeof(void*) == 8 ? 192 : 136), "Native health ABI");
static_assert(sizeof(DamageComponent) == (sizeof(void*) == 8 ? 208 : 136), "Native damage ABI");
static_assert(sizeof(DamageImpact) == (sizeof(void*) == 8 ? 64 : 56), "Native impact ABI");
#endif
ABI_OFFSET(HealthComponent, m_field104,104,56);
ABI_OFFSET(HealthComponent, m_dead,112,60);
ABI_OFFSET(HealthComponent, m_maxHealth,116,64);
ABI_OFFSET(HealthComponent, m_currentHealth,120,68);
ABI_OFFSET(HealthComponent, m_field124,124,72);
ABI_OFFSET(HealthComponent, m_field128,128,76);
ABI_OFFSET(HealthComponent, m_barOffset,132,80);
ABI_OFFSET(HealthComponent, m_field140,140,88);
ABI_OFFSET(HealthComponent, m_field144,144,92);
ABI_OFFSET(HealthComponent, m_field148,148,96);
ABI_OFFSET(HealthComponent, m_field156,156,104);
ABI_OFFSET(HealthComponent, m_field160,160,108);
ABI_OFFSET(HealthComponent, m_field164,164,112);
ABI_OFFSET(HealthComponent, m_field172,172,120);
ABI_OFFSET(HealthComponent, m_field176,176,124);
ABI_OFFSET(HealthComponent, m_damagedFlag,184,128);
ABI_OFFSET(DamageComponent, m_impacts,104,56);
ABI_OFFSET(DamageComponent, m_blockableImpacts,128,68);
ABI_OFFSET(DamageComponent, m_ignoreTargetImmunity,152,80);
ABI_OFFSET(DamageComponent, m_minDamage,156,84);
ABI_OFFSET(DamageComponent, m_damageRange,160,88);
ABI_OFFSET(DamageComponent, m_field164,164,92);
ABI_OFFSET(DamageComponent, m_field168,168,96);
ABI_OFFSET(DamageComponent, m_damageType,172,100);
ABI_OFFSET(DamageComponent, m_specialDamageType,176,104);
ABI_OFFSET(DamageComponent, m_field180,180,108);
ABI_OFFSET(DamageComponent, m_field184,184,112);
ABI_OFFSET(DamageComponent, m_field188,188,116);
ABI_OFFSET(DamageComponent, m_physicalDamageFactor,192,120);
ABI_OFFSET(DamageComponent, m_magicDamageFactor,196,124);
ABI_OFFSET(DamageComponent, m_standAlone,200,128);
ABI_OFFSET(DamageComponent, m_canBeBlocked,201,129);
ABI_OFFSET(DamageImpact, m_component,0,0);
ABI_OFFSET(DamageImpact, m_object,8,4);
ABI_OFFSET(DamageImpact, m_position,16,8);
ABI_OFFSET(DamageImpact, m_direction,24,16);
ABI_OFFSET(DamageImpact, m_distanceSquared,32,24);
ABI_OFFSET(DamageImpact, m_blocked,36,28);
ABI_OFFSET(DamageImpact, m_consumed,37,29);
ABI_OFFSET(DamageImpact, m_field40,40,32);
ABI_OFFSET(DamageImpact, m_impact,44,36);
static_assert(DamageTypeEnemy == DamageType_V0 && DamageTypeFriendly == DamageType_V1, "Legacy enum aliases");
static_assert(SpecialDamageTypeNone == SpecialDamageType_V0 && SpecialDamageTypeClub == SpecialDamageType_V1 && SpecialDamageTypeBomb == SpecialDamageType_V2, "Legacy special damage enum aliases");
static_assert(std::is_same<decltype(HealthComponent::m_field148), Vector2>::value, "Legacy SDK representation retained");
