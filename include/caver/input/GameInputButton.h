#ifndef CAVER_INPUT_GAME_INPUT_BUTTON_H
#define CAVER_INPUT_GAME_INPUT_BUTTON_H

// Unified input-backed button and widget registry for CaverEngine (ReCaver).
// Connects touch/GUIButton rendering, desktop keyboard/gamepad dispatch,
// ConfigureOverlayView preview/rebinding, and Lua/native mod buttons.
// Credit: Quantum Creeper / Aevora Labs.

#if !defined(CAVER_ORIGINAL)

#include "../core/Rectangle.h"
#include "../gui/GUIButton.h"
#include "../gui/controls/ControlRegistry.h"

#include <cstdint>
#include <functional>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

namespace Caver {

class GUIView;

namespace Input {

class GameInputButton;

struct GameInputButtonDescriptor {
    std::string actionId;
    std::string displayLabel;
    std::string controlRegistryId;
    uint32_t modeMask;
    bool show_everywhere;
    bool showInGameplay;
    bool interactive;
    bool usesControlBounds;
    GUIView* view;
    GameInputButton* button;

    GameInputButtonDescriptor()
        : modeMask(Controls::ControlMode_Both),
          show_everywhere(false),
          showInGameplay(true),
          interactive(false),
          usesControlBounds(false),
          view(nullptr),
          button(nullptr) {}
};

class GameInputButton : public GUIButton {
public:
    explicit GameInputButton(const std::string& actionId = std::string(),
                             GUIButtonType type = (GUIButtonType)0);
    ~GameInputButton() override;

    void TouchBegan(const FWTouch& touch) override;
    void TouchEnded(const FWTouch& touch) override;
    void TouchCancelled(const FWTouch& touch) override;

    // Identical press/release/highlight path for both Touch and Desktop bindings.
    void TriggerPress();
    void TriggerRelease();
    void SetBindingState(bool down);

    bool IsPressed() const { return (state & 1) != 0; }
    bool IsDisabled() const { return (state & 2) != 0; }

    void SetActionId(const std::string& id);
    void SetDisplayLabel(const std::string& label);
    void SetShowEverywhere(bool show);
    void SetShowInGameplay(bool show);
    void SetModeMask(uint32_t mask);
    void SetUsesControlBounds(bool uses);
    void SetConfiguredFrame(float x, float y, float width, float height);
    void SetTextures(const std::string& normalTexture,
                     const std::string& pressedTexture = std::string());

    void RegisterSelf();
    void UnregisterSelf();
    bool IsRegistered() const { return m_registered; }

    std::string actionId;
    std::string displayLabel;
    bool show_everywhere;
    bool showInGameplay;
    uint32_t modeMask;
    bool usesControlBounds;
    Rectangle configuredFrame;
    bool hasConfiguredFrame;
    std::function<void()> onPress;
    std::function<void()> onRelease;

private:
    void SyncDescriptorToControlRegistry() const;

    bool m_registered;
};

class GameInputButtonRegistry {
public:
    static GameInputButtonRegistry& Instance();

    void RegisterButton(GameInputButton* button);
    void UnregisterButton(GameInputButton* button);

    void RegisterWidget(const GameInputButtonDescriptor& desc);
    void UnregisterWidget(const std::string& actionId);
    void UnregisterView(const GUIView* view);

    void ForEachButton(const std::function<void(GameInputButton*)>& fn) const;
    void ForEach(const std::function<void(const GameInputButtonDescriptor&)>& fn) const;

    GameInputButton* FindById(const std::string& actionId) const;
    bool FindDescriptorById(const std::string& actionId,
                            GameInputButtonDescriptor* outDesc) const;

    bool ShouldShowInGameplay(const std::string& actionId,
                              bool touchControlsAvailable) const;

    uint64_t Generation() const;
    void NotifyChanged();

    void AddChangeListener(void* owner, const std::function<void()>& callback);
    void RemoveChangeListener(void* owner);

private:
    GameInputButtonRegistry();
    ~GameInputButtonRegistry();

    GameInputButtonRegistry(const GameInputButtonRegistry&) = delete;
    GameInputButtonRegistry& operator=(const GameInputButtonRegistry&) = delete;

    static GameInputButtonDescriptor BuildButtonDescriptor(GameInputButton* button);

    mutable std::recursive_mutex m_mutex;
    std::vector<GameInputButton*> m_buttons;
    std::vector<GameInputButtonDescriptor> m_widgets;
    std::vector<std::pair<void*, std::function<void()>>> m_listeners;
    uint64_t m_generation;
};

} // namespace Input
} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)

#endif // CAVER_INPUT_GAME_INPUT_BUTTON_H
