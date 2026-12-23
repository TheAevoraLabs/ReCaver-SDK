#pragma once
#include <stdint.h>
#include "ModSupport.h"
#if CAVER_MOD_ENABLED
#if defined(_WIN32)
#define CAVER_OBSERVE_API __declspec(dllexport)
#else
#define CAVER_OBSERVE_API __attribute__((visibility("default")))
#endif
#ifdef __cplusplus
extern "C" {
#endif
// Read-only game-thread observations after an authoritative simulation tick.
// Strings, arrays and structs are borrowed for the call only. IDs are
// monotonic during an observation session; never serialize native pointers.
enum CaverObservedFlagsV1 {
    CAVER_OBS_HIDDEN=1, CAVER_OBS_ACTIVE=2, CAVER_OBS_FLIPPED=4,
    CAVER_OBS_HERO=8, CAVER_OBS_ORIENTATION=16, CAVER_OBS_HEALTH=32,
    CAVER_OBS_DEAD=64, CAVER_OBS_CUT=128, CAVER_OBS_BROKEN=256, CAVER_OBS_DOOR_OPEN=512
};
typedef struct CaverObservedSoundV1 {const char* name;float delay,volume;} CaverObservedSoundV1;
typedef struct CaverObservedTickV1 {
    uint64_t tick, sceneEpoch;
    float dt;
    const char* scene;
    const char* engine;
    float cameraPosition[3], cameraRotation[4], cameraProjection[16];
    uint64_t assetFingerprint,assetSize;
    int32_t mana,coins,xp,level,health,maxHealth,maxMana,treasuresFound;
    const char* modRequirements;
    uint32_t flagCount;
    const char* const* levelFlags;
    uint32_t soundCount;
    const CaverObservedSoundV1* sounds;
} CaverObservedTickV1;
// Parameters for runtime-generated native terrain, not copied asset geometry.
typedef struct CaverObservedGroundV1 {
    uint32_t flags,count,edgeCount,tangentCount;
    float points[128],edges[128],tangents[192];
    float height,depth,surfacePeriod,frontPeriod,lipHeight,lipInset,lipOverhang,baseY;
    const char* surfaceTexture;
    const char* frontTexture;
} CaverObservedGroundV1;
typedef struct CaverObservedObjectV1 {
    uint64_t id,parent;
    uint32_t authoredIndex; // 1-based scene asset ordinal; zero for runtime objects.
    const char* identifier;
    const char* templateLibrary;
    const char* templateName;
    uint32_t flags;
    float position[3],velocity[3],orientation[4],rotation,scale,angularVelocity;
    int32_t health,maxHealth;
    const CaverObservedGroundV1* ground;
} CaverObservedObjectV1;
typedef struct CaverObservedBoneV1 { float position[3],rotation[4]; } CaverObservedBoneV1;
typedef struct CaverObservedModelV1 {
    uint64_t object;
    int32_t component;
    const char* name;
    float world[16];
    uint32_t visualFlags; // bit 0 loaded, bit 1 hidden, bit 2 flash
    float diffuse[4],modulated[4],emission;
    uint8_t flash[4];
    uint32_t boneCount;
    const CaverObservedBoneV1* bones;
} CaverObservedModelV1;
typedef struct CaverObservedParticleV1 {
    uint32_t type,color;
    float position[3],velocity[3],rotation,rotationVelocity,size,endSize,scale[2],alpha,life,age;
} CaverObservedParticleV1;
typedef struct CaverObservedParticleTypeV1 { const char* texture;float rect[4],corners[8],uv[8]; } CaverObservedParticleTypeV1;
typedef struct CaverObservedParticlesV1 {
    uint64_t object;int32_t component;
    uint32_t localSystem,count,typeCount,fade;
    float fadeSizeStart;
    const CaverObservedParticleV1* particles;
    const CaverObservedParticleTypeV1* types;
} CaverObservedParticlesV1;
typedef struct CaverObservedTrailVertexV1 {float position[3],uv[2],life;uint32_t color,baseColor;} CaverObservedTrailVertexV1;
typedef struct CaverObservedWeaponFxV1 {
    uint64_t object;int32_t component;uint32_t kind,count; // kind 1 glow, 2 trail
    const char* texture;
    float values[8]; // native glow color, width, length, strength; trail metadata
    float world[16]; // authoritative glow socket transform; identity for world-space trails
    const CaverObservedTrailVertexV1* vertices;
} CaverObservedWeaponFxV1;
typedef struct CaverSceneObserverV1 {
    uint32_t size,version;
    void* context;
    void (*begin)(void*,const CaverObservedTickV1*);
    void (*object)(void*,const CaverObservedObjectV1*);
    void (*model)(void*,const CaverObservedModelV1*);
    void (*particles)(void*,const CaverObservedParticlesV1*);
    void (*weaponFx)(void*,const CaverObservedWeaponFxV1*);
    void (*end)(void*);
} CaverSceneObserverV1;
typedef struct CaverSceneBridgeAbiV1 {
    uint32_t version,tickSize,objectSize,modelSize,particleSize,groundSize,observerSize;
    uint32_t soundSize,particleTypeSize,particleVertexSize,weaponFxSize,trailVertexSize;
} CaverSceneBridgeAbiV1;
// Capability handshake is independent of engine release/build numbers.
CAVER_OBSERVE_API const CaverSceneBridgeAbiV1* recaver_scene_bridge_abi_v1();
CAVER_OBSERVE_API uint64_t recaver_observe_scene_v1(const CaverSceneObserverV1*);
CAVER_OBSERVE_API int recaver_unobserve_scene_v1(uint64_t token);
#ifdef __cplusplus
}
namespace Caver {
class Scene; class SceneObject; class GameViewController;
namespace Mod {
void DispatchSceneObservation(GameViewController&,float dt,uint64_t tick);
void IndexObservedObject(Scene*,SceneObject*,uint32_t authoredIndex);
void ForgetObservedObject(Scene*,SceneObject*);
void ForgetObservedScene(Scene*);
void ClearSceneObservers();
void BeginObservedTick();
void EndObservedTick();
void RecordObservedSound(const char*,float delay,float volume);
bool FingerprintSceneAsset(const char*,uint64_t&,uint64_t&);
SceneObject* FindObservedAuthored(Scene*,uint32_t authoredIndex);
}
}
#endif
#endif
