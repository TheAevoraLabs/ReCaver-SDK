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
bool RegisterPowerVisual(const std::string& skillName, const std::string& iconTexture,
                         Animation animation);
bool RegisterTrinketAccent(const std::string& itemName, Color color);
void UnregisterPowerVisual(const std::string& skillName);
void UnregisterTrinketAccent(const std::string& itemName);
} }
#endif
#endif
