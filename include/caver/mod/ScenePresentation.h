#pragma once
#include "SceneObservation.h"
#if CAVER_MOD_ENABLED
#ifdef __cplusplus
extern "C" {
#endif
// Presentation-only scene. No gameplay ticks, scripts, damage or save state
// are executed in this scene. One owner token, game thread, no borrowed rows retained.
CAVER_OBSERVE_API uint64_t recaver_open_presentation_v1();
CAVER_OBSERVE_API int recaver_present_frame_v1(uint64_t,const CaverObservedTickV1*,
    const CaverObservedObjectV1*,uint32_t,const CaverObservedModelV1*,uint32_t,
    const CaverObservedParticlesV1*,uint32_t,const CaverObservedWeaponFxV1*,uint32_t);
CAVER_OBSERVE_API int recaver_present_sound_v1(uint64_t,const CaverObservedSoundV1*);
CAVER_OBSERVE_API void recaver_close_presentation_v1(uint64_t);
CAVER_OBSERVE_API const char* recaver_presentation_error_v1();
typedef struct CaverPresentationStatsV1 {
    uint64_t frames,draws,modelDraws,objects,bones,particles,groundSpawns,sceneLoads,mismatches;
    uint32_t liveStateUnchanged,profileTimeUnchanged;
} CaverPresentationStatsV1;
CAVER_OBSERVE_API int recaver_presentation_stats_v1(uint64_t,CaverPresentationStatsV1*);
#ifdef __cplusplus
}
namespace Caver {
class GameSceneController; class RenderingContext; class ModelComponent; class WeaponGlowComponent; struct Matrix4;
namespace Mod {
bool IsPresentationScene(const Scene*);
bool PresentationActive(const GameViewController&);
bool DrawPresentation(const GameSceneController&,RenderingContext*,const Matrix4&);
bool PresentationModelMatrix(const ModelComponent&,Matrix4&);
bool PresentationGlowMatrix(const WeaponGlowComponent&,Matrix4&);
void ClearPresentation();
void ForgetPresentationOwner(const GameViewController*);
}
}
#endif
#endif
