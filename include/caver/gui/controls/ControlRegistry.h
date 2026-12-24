#ifndef CAVER_GUI_CONTROLS_CONTROL_REGISTRY_H
#define CAVER_GUI_CONTROLS_CONTROL_REGISTRY_H

// Canonical registry for all gameplay, 3D, HUD, and desktop-forwarded controls.
// Every overlay control and desktop key binding must be registered here so
// ConfigureOverlayView, GameOverlayView, and desktop key badges stay in sync.
// Copyright (c) Quantum Creeper / Aevora Labs.

#include <string>
#include <vector>

namespace Caver {
namespace Controls {

enum ControlModeMask {
    ControlMode_2D   = 1 << 0,
    ControlMode_3D   = 1 << 1,
    ControlMode_Both = ControlMode_2D | ControlMode_3D
};

struct ControlDescriptor {
    std::string identifier;
    std::string displayName;
    std::string desktopKeys;
    int modeMask;
    bool interactive;
    bool usesControlBounds;
    bool showEverywhere;
};

class ControlRegistry {
public:
    static ControlRegistry& Instance() {
        static ControlRegistry s_instance;
        return s_instance;
    }

    void RegisterControl(const ControlDescriptor& desc) {
        for (size_t i = 0; i < m_controls.size(); ++i) {
            if (m_controls[i].identifier == desc.identifier) {
                m_controls[i] = desc;
                return;
            }
        }
        m_controls.push_back(desc);
    }

    bool UnregisterControl(const std::string& identifier) {
        for (size_t i = 0; i < m_controls.size(); ++i) {
            if (m_controls[i].identifier == identifier) {
                m_controls.erase(m_controls.begin() + static_cast<std::ptrdiff_t>(i));
                return true;
            }
        }
        return false;
    }

    const ControlDescriptor* Find(const std::string& identifier) const {
        for (size_t i = 0; i < m_controls.size(); ++i) {
            if (m_controls[i].identifier == identifier)
                return &m_controls[i];
        }
        return 0;
    }

    const std::vector<ControlDescriptor>& All() const {
        return m_controls;
    }

private:
    ControlRegistry() {
        RegisterDefaults();
    }

    void RegisterDefaults() {
#if defined(RUBY_CAVER) && RUBY_CAVER
        RegisterControl(ControlDescriptor{"previewHero", "Control Preview Hero", "H", ControlMode_Both, false, false, false});
#endif
        RegisterControl(ControlDescriptor{"analogPad",   "Analog Pad",     "WASD / SHIFT", ControlMode_3D,   true,  true,  false});
        RegisterControl(ControlDescriptor{"left",        "Move Left",      "A / <",     ControlMode_2D,   true,  true,  false});
        RegisterControl(ControlDescriptor{"right",       "Move Right",     "D / >",     ControlMode_2D,   true,  true,  false});
        RegisterControl(ControlDescriptor{"jump",        "Jump",           "SPACE",     ControlMode_Both, true,  true,  false});
        RegisterControl(ControlDescriptor{"swing",       "Attack",         "J",         ControlMode_Both, true,  true,  false});
        RegisterControl(ControlDescriptor{"skill",       "Magic",          "L",         ControlMode_Both, true,  true,  false});
        RegisterControl(ControlDescriptor{"skillToggle", "Skill Slot",     "Q / 1-6",   ControlMode_Both, true,  false, true});
        RegisterControl(ControlDescriptor{"menu",        "Pause",          "ESC",       ControlMode_Both, true,  false, true});
        RegisterControl(ControlDescriptor{"consumables", "Potion",         "C",         ControlMode_Both, true,  true,  false});
        RegisterControl(ControlDescriptor{"items",       "Item Slots",     "",          ControlMode_Both, false, false, true});
        RegisterControl(ControlDescriptor{"health",      "Health",         "",          ControlMode_Both, false, false, true});
        RegisterControl(ControlDescriptor{"exp",         "Experience Bar", "",          ControlMode_Both, false, false, true});
        RegisterControl(ControlDescriptor{"target",      "Target Info",    "",          ControlMode_Both, false, false, true});
#if !defined(CAVER_ORIGINAL)
#if defined(CAVER_DESKTOP)
        RegisterControl(ControlDescriptor{"gameSettings", "Game Settings", "F4", ControlMode_Both, false, false, false});
#endif
        RegisterControl(ControlDescriptor{"interact",    "Interact",       "E",             ControlMode_Both, false, false, false});
        RegisterControl(ControlDescriptor{"console",     "Console",        "/ / ~ / F2",    ControlMode_Both, false, false, false});
        RegisterControl(ControlDescriptor{"f3_debug",    "Debug HUD",      "F3 / Shift+F3", ControlMode_Both, false, false, false});
        RegisterControl(ControlDescriptor{"original_debug", "Original Debug HUD", "Ctrl+F3", ControlMode_Both, false, false, false});
        RegisterControl(ControlDescriptor{"ui_up",       "Navigate Up",    "UP / W",        ControlMode_Both, false, false, false});
        RegisterControl(ControlDescriptor{"ui_down",     "Navigate Down",  "DOWN / S",      ControlMode_Both, false, false, false});
        RegisterControl(ControlDescriptor{"ui_left",     "Navigate Left",  "LEFT / A",      ControlMode_Both, false, false, false});
        RegisterControl(ControlDescriptor{"ui_right",    "Navigate Right", "RIGHT / D",     ControlMode_Both, false, false, false});
        RegisterControl(ControlDescriptor{"ui_confirm",  "Confirm",        "ENTER / SPACE", ControlMode_Both, false, false, false});
        RegisterControl(ControlDescriptor{"ui_cancel",   "Back / Reset",   "BACKSPACE",     ControlMode_Both, false, false, false});
        RegisterControl(ControlDescriptor{"skillEmblem", "Active Powerup", "",              ControlMode_Both, false, false, true});
#endif
    }

    std::vector<ControlDescriptor> m_controls;
};

} // namespace Controls
} // namespace Caver

#endif // CAVER_GUI_CONTROLS_CONTROL_REGISTRY_H
