#ifndef CAVER_GUI_SKILL_EMBLEM_STYLE_H
#define CAVER_GUI_SKILL_EMBLEM_STYLE_H
#if !defined(CAVER_ORIGINAL)
#include "../core/Color.h"
#include <string>
namespace Caver { namespace SkillEmblems {
// Desktop HUD styling API. Call on the engine/UI thread, e.g. mod init.
// Values are copied; unregister on unload to restore the built-in defaults.
// Colors are straight RGB (alpha ignored). Icons use the engine texture library.
enum class Animation : unsigned char { Pulse, Ember, Travel, Rift };
// Desktop presentation only; mobile stock HUD is unchanged. Set on UI thread.
// Environment CAVER_SKILL_INDICATOR selects the initial mode.
enum class Presentation : unsigned char { Integrated, Separate, Original, Hidden };
Presentation GetPresentation();
void SetPresentation(Presentation mode);
// Set and persist the preference for the current profile. False on write failure.
bool SavePresentation(Presentation mode);
const char* PresentationName(Presentation mode);
bool RegisterPowerVisual(const std::string& skillName, const std::string& iconTexture,
                         Animation animation);
bool RegisterTrinketAccent(const std::string& itemName, Color color);
void UnregisterPowerVisual(const std::string& skillName);
void UnregisterTrinketAccent(const std::string& itemName);
} }
#endif
#endif
