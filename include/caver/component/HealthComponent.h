// Recovered from libswordigo.so (1.4.13) evidence — see docs/CORE_HEADERS.md.
// Health pool component; ARM64 sizeof 0xC0 (proven by Create()'s
// operator new(0xC0)). Member offsets are proven from the ctor,
// InitWithComponent, LoadFromProtobufMessage and TakeDamage bodies.
#ifndef CAVER_HEALTHCOMPONENT_H
#define CAVER_HEALTHCOMPONENT_H

#if defined(CAVER_SDK_STOCK_1413_ARMV7_COMBAT_LAYOUT) && \
    (!defined(__ANDROID__) || !defined(__arm__) || !defined(CAVER_ORIGINAL) || defined(CAVER_EXPT) || defined(CAVER_MOD_SUPPORT))
#error "Stock ARMv7 combat layout requires Android ARMv7 CAVER_ORIGINAL without CAVER_MOD_SUPPORT"
#endif
#include <cstring>
#include "Component.h"
#include "../core/Vector2.h"
#include "../core/Color.h"

namespace Caver {

class RenderingContext;
class Matrix4;
class Camera;
class DamageImpact;
class Sprite;

// Semantic names recovered from serialized team values and damage gates.
enum class HealthType : int { Enemy = 0, Friendly = 1 };

class HealthComponent : public Component {
public:
    static std::string ClassName();
    HealthComponent();
    virtual ~HealthComponent();

    static HealthComponent* Create();
    static long Interface();

    virtual Component* Clone() const;                                       // returns HealthComponent* (raw new)
    // NOT an override: the vtable slot 3 holds Component::InitWithComponent.
    // This is a non-virtual overload taking the narrowed type (its mangled
    // name uses EPKS0_ — the parameter is const HealthComponent*).
    void InitWithComponent(const HealthComponent* other);
    virtual void LoadFromProtobufMessage(const Proto::Component& message);
    virtual void SaveToProtobufMessage(Proto::Component* message) const;
    virtual bool ShouldSave();                                              // true
    virtual void GetBindings(std::vector<Binding>* bindings);
    virtual void GetEnumValuesForBindedProperty(int property, std::vector<BindingValue>* values);
    virtual BindingValue ValueForBindedProperty(int property);
    virtual void SetValueForBindedProperty(int property, const BindingValue& value);
    virtual void Prepare();
    void RegisterLibrary();
    virtual void PerformBindedAction(int action);                           // empty
    virtual int componentCategories() const;                                // 2
    virtual bool ImplementsInterface(long interfaceId);
    virtual void RegisterInterfaces(ComponentManager* manager);
    virtual std::string className() const;                                  // "HealthComponent"

    virtual void Update(float deltaTime);
    void Draw(RenderingContext* context, const Matrix4& matrix);
    void DrawHealthBar(RenderingContext* context, const Camera* camera, const Rectangle& rect);

    int TakeDamage(int damage);
    void ApplyFireArmorDamageToObject(SceneObject* object);
    int TakeDamageWithImpact(DamageImpact* impact);    // golden body returns the damage dealt

    // Named, inline accessors over historical SDK storage. No new data,
    // virtual slots, exported functions, or alternate union members.
    int& baseMaxHealth() { return m_field124; }
    int baseMaxHealth() const { return m_field124; }
    int& healthTypeValue() { return m_field128; }
    int healthTypeValue() const { return m_field128; }
    HealthType healthType() const { return static_cast<HealthType>(m_field128); }
    void setHealthType(HealthType type) { m_field128 = static_cast<int>(type); }
    float& immunityTimeRemaining() { return m_field140; }
    float immunityTimeRemaining() const { return m_field140; }
    float& incomingDamageMultiplier() { return m_field144; }
    float incomingDamageMultiplier() const { return m_field144; }
    // Legacy Vector2 ABI contains two signed integer representations,
    // not floating-point values. Centralize the byte-safe conversion.
    int fireArmorTrinketCount() const { return ReadArmorCount(m_field148.x); }
    int iceArmorTrinketCount() const { return ReadArmorCount(m_field148.y); }
    void setFireArmorTrinketCount(int count) { WriteArmorCount(m_field148.x, count); }
    void setIceArmorTrinketCount(int count) { WriteArmorCount(m_field148.y, count); }
    int& shadowArmorTrinketCount() { return m_field156; }
    int shadowArmorTrinketCount() const { return m_field156; }
    float& regenerationElapsed() { return m_field160; }
    float regenerationElapsed() const { return m_field160; }
    float& damageFlashTimeRemaining() { return m_field164.x; }
    float damageFlashTimeRemaining() const { return m_field164.x; }
    float& damageFlashIntensity() { return m_field164.y; }
    float damageFlashIntensity() const { return m_field164.y; }
    Color& damageFlashColor() { return m_field172; }
    const Color& damageFlashColor() const { return m_field172; }
    Sprite*& damageFlashSprite() { return m_field176; }
    Sprite* damageFlashSprite() const { return m_field176; }

    boost::intrusive_ptr<Component> m_field104; // +104 — the owner's EntityInfoComponent, cached by Prepare (proven)
    bool m_dead;                // +112
    int m_maxHealth;            // +116
    int m_currentHealth;        // +120
    int m_field124;             // +124 — base maximum health before entity-level scaling
    int m_field128;             // +128 — health-type serialized numeric value
    Vector2 m_barOffset;        // +132 — the proto extension's bar_offset; ctor default (0, 50). Load/Save move it as one 8-byte unit
    float m_field140;           // +140 — remaining hit-immunity seconds
    float m_field144;           // +144 — incoming damage multiplier (armor)
    Vector2 m_field148;         // +148 — legacy SDK storage for fire/ice armor trinket counts
    int m_field156;             // +156 — shadow armor trinket count / regeneration gate
    float m_field160;           // +160 — elapsed regeneration seconds
    Vector2 m_field164;         // +164 — fade pair (x = time left, y = intensity; Draw gates on x, scales the flash color by y)
    Color m_field172;           // +172 — damage-flash color
    Sprite* m_field176;         // +176 — damage-flash sprite, lazily created by Draw (sizeof Sprite 0x58, proven)
    bool m_damagedFlag;         // +184 — set by TakeDamage
#if defined(CAVER_SDK_STOCK_1413_ARMV7_COMBAT_LAYOUT)
    char _pad185[3];            // stock ARMv7 allocation is 132
#else
    char _pad185[7];            // historical native tail, retained on all ABIs
#endif
private:
    static int ReadArmorCount(const float& slot) {
        static_assert(sizeof(int) == sizeof(float), "Armor count ABI width changed");
        int count;
        std::memcpy(&count, &slot, sizeof(count));
        return count;
    }
    static void WriteArmorCount(float& slot, int count) {
        std::memcpy(&slot, &count, sizeof(count));
    }
};

} // namespace Caver

#endif
