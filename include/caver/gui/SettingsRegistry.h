#pragma once

#ifdef _WIN32
#define CAVER_SETTINGS_API __declspec(dllexport)
#else
#define CAVER_SETTINGS_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Register from the engine thread. The engine copies id and label. The plugin
 * owns userdata and persists the value. Return nonzero from write on success.
 * Unregister before freeing userdata or unloading the module. */
typedef struct CaverSettingV1 {
    const char* id;
    const char* label;
    int minimum;
    int maximum;
    int (*read)(void* userdata);
    int (*write)(void* userdata, int value);
    void* userdata;
} CaverSettingV1;

CAVER_SETTINGS_API int recaver_settings_register_v1(const CaverSettingV1* setting);
CAVER_SETTINGS_API int recaver_settings_unregister_v1(const char* id);

/* Optional pause-screen hint for a registered setting. Set before opening
 * the view. Copies one line (64 bytes max). NULL or empty clears it.
 * Unregistering the setting also removes its hint. */
CAVER_SETTINGS_API int recaver_settings_pause_hint_v1(const char* id, const char* text);

/* Optional presentation for a registered setting. Strings are copied.
 * Choices are ordered from minimum to maximum, or omitted for switches. */
CAVER_SETTINGS_API int recaver_settings_present_v1(const char* id, const char* group,
                                                   const char* const* choices, int count);

#ifdef __cplusplus
}

#include <string>
#include <vector>

namespace Caver {
namespace SettingsRegistry {
std::vector<std::string> Ids();
bool HasExtensions();
std::string PauseHint();
std::string Group(const std::string& id);
bool IsSwitch(const std::string& id);
bool Describe(const std::string& id, std::string& label, std::string& value);
bool Advance(const std::string& id);
void Clear();
}
}
#endif
#undef CAVER_SETTINGS_API
