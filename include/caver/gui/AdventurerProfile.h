#pragma once
#include <stdint.h>
#ifdef _WIN32
#define CAVER_PROFILE_API __declspec(dllexport)
#else
#define CAVER_PROFILE_API __attribute__((visibility("default")))
#endif
#ifdef __cplusplus
extern "C" {
#endif
/* Register on the engine thread during managed native mod initialization.
 * All strings copied. Userdata stays owned by the registering module.
 * Callbacks run only on the engine thread while the owner is registered. */
typedef struct CaverProfileActionV1 {
    uint32_t struct_size;
    const char* id;
    const char* label;
    const char* icon;
    int32_t order;
    void (*activate)(void*);
    int (*enabled)(void*);
    void* userdata;
} CaverProfileActionV1;
typedef struct CaverPortraitConfigV1 {
    uint32_t struct_size;
    float yaw_radians;
    float zoom;
    float center_height; /* fraction of the model bounds from bottom */
    const char* animation;
} CaverPortraitConfigV1;
typedef struct CaverProfileTextV1 {
    uint32_t struct_size;
    const char* name;
    const char* location;
    const char* objective;
    const char* objective_detail;
} CaverProfileTextV1;
typedef int (*CaverProfileProviderV1)(CaverProfileTextV1*, void*);
CAVER_PROFILE_API int recaver_profile_register_action_v1(const CaverProfileActionV1*);
CAVER_PROFILE_API int recaver_profile_unregister_action_v1(const char*);
CAVER_PROFILE_API int recaver_profile_register_provider_v1(CaverProfileProviderV1, void*);
CAVER_PROFILE_API int recaver_profile_set_hero_v1(void* scene_object);
CAVER_PROFILE_API int recaver_profile_set_texture_v1(void* texture);
CAVER_PROFILE_API int recaver_profile_use_original_v1(int enabled);
CAVER_PROFILE_API int recaver_profile_set_portrait_config_v1(const CaverPortraitConfigV1*);
CAVER_PROFILE_API int recaver_profile_set_portrait_enabled_v1(int);
CAVER_PROFILE_API int recaver_profile_refresh_v1(void);
#ifdef __cplusplus
}
namespace Caver { class SceneObject; class Texture; namespace AdventurerProfile {
inline bool SetHiroObject(SceneObject* object) { return recaver_profile_set_hero_v1(object) != 0; }
inline bool SetPortraitTexture(Texture* texture) { return recaver_profile_set_texture_v1(texture) != 0; }
inline bool UseOriginalPauseMenu(bool useOriginal) { return recaver_profile_use_original_v1(useOriginal) != 0; }
inline bool ResetHiroObject() { return SetHiroObject(nullptr); }
inline bool RefreshHiroProfileView() { return recaver_profile_refresh_v1() != 0; }
inline bool SetPortraitConfig(const CaverPortraitConfigV1& config) { return recaver_profile_set_portrait_config_v1(&config) != 0; }
inline bool SetPortraitEnabled(bool enabled) { return recaver_profile_set_portrait_enabled_v1(enabled) != 0; }
inline bool RegisterProfileAction(const CaverProfileActionV1& action) { return recaver_profile_register_action_v1(&action) != 0; }
} }
#endif
#undef CAVER_PROFILE_API
