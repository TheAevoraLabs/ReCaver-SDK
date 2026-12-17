#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Game thread only. Begin copies the lists. Object and program pointers are
// borrowed from the active scene. A nonpositive hold lasts until cancellation.
typedef struct CaverSelectivePauseOptionsV1 {
    void* sceneController;
    void* callerProgram;
    double transitionSeconds;
    double holdSeconds;
    int keepPlayerActive;
    void* const* activeObjects;
    size_t activeObjectCount;
    const char* const* activeIds;
    size_t activeIdCount;
    int pauseEffects;
    int pauseMusic;
    int modulateAudio;
    const char* const* excludedEffects;
    size_t excludedEffectCount;
    const char* const* excludedMusic;
    size_t excludedMusicCount;
} CaverSelectivePauseOptionsV1;

// Only one pause may own the scene. Zero indicates failure. An expired handle
// cannot cancel another pause. A null object queries the world time scale.
typedef struct CaverSelectivePauseV1 {
    uint64_t (*begin)(const CaverSelectivePauseOptionsV1* options);
    void (*cancel)(uint64_t handle);
    int (*query)(uint64_t handle, const void* object, float* scale, double* elapsedSeconds);
} CaverSelectivePauseV1;

#ifdef _WIN32
__declspec(dllexport)
#else
__attribute__((visibility("default")))
#endif
const CaverSelectivePauseV1* recaver_selective_pause_v1(void);

#ifdef __cplusplus
}
#endif
