#ifndef CAVER_INPUT_INPUT_MAP_SERVICE_H
#define CAVER_INPUT_INPUT_MAP_SERVICE_H

// Unified context-aware input mapping service for CaverEngine.
// Loads embedded defaults, persists user overrides in recaver_controls.json,
// migrates legacy touch layouts, and synchronizes ControlRegistry badges.
// Credit: Quantum Creeper / Aevora Labs.

#if !defined(CAVER_ORIGINAL)

#include "InputCode.h"

#include <boost/shared_ptr.hpp>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <vector>

namespace Caver {

class GUIViewLayout;

namespace Input {

enum class InputContext : int {
    Gameplay2D = 0,
    Gameplay3D = 1,
    ContextualInteract = 2,
    ModalUI = 3,
    Console = 4
};

enum ModeMask : int {
    ModeMask_2D = 1 << 0,
    ModeMask_3D = 1 << 1,
    ModeMask_Both = ModeMask_2D | ModeMask_3D
};

enum BindingSlot : int {
    Slot_Primary = 0,
    Slot_Secondary = 1,
    Slot_Gamepad = 2
};

struct InputContextState {
    bool consoleOpen = false;
    bool modalOpen = false;
    bool contextualInteractAvailable = false;
    bool is3DMode = false;
};

struct ActionBinding {
    std::string actionId;
    std::string displayName;
    std::string controlRegistryId;
    int gameControlButton = 0;
    int modeMask = ModeMask_Both;
    InputContext context = InputContext::Gameplay2D;
    InputCode primary = InputCode::None;
    InputCode secondary = InputCode::None;
    InputCode gamepad = InputCode::None;
};

struct NativeInputActions;

class InputMapService {
public:
    static InputMapService& Get();

    bool Initialize();
    bool LoadFromFile(const std::string& path);
    bool SaveToFile(const std::string& path = std::string()) const;
    bool HasSavedControlsFile() const;
    std::string DefaultControlsFilePath() const;

    bool MigrateLegacyLayouts(const boost::shared_ptr<GUIViewLayout>& phoneLayout,
                              const boost::shared_ptr<GUIViewLayout>& padLayout);
    bool HasMigratedLegacyLayouts() const;

    bool BindAction(const std::string& actionId,
                    InputCode code,
                    int slot = Slot_Primary,
                    bool resolveConflicts = true);
    bool UnbindAction(const std::string& actionId, int slot = -1);
    void ResetToDefaults();

    bool RegisterDynamicAction(const ActionBinding& defaultBinding,
                               bool persistIfNew = true);
    bool UnregisterDynamicAction(const std::string& actionId);
    bool HasAction(const std::string& actionId) const;
    bool TriggerDynamicAction(const std::string& actionId, bool down);

    std::string FindConflictingAction(InputCode code,
                                      const std::string& excludeActionId,
                                      int modeMask) const;

    std::string GetPrimaryBadge(const std::string& actionId) const;
    std::string GetBindingLabel(const std::string& actionId) const;

    bool GetBinding(const std::string& actionId, ActionBinding* outBinding) const;
    bool GetBindingByControlId(const std::string& controlRegistryId,
                               ActionBinding* outBinding) const;
    std::vector<ActionBinding> GetAllBindings() const;

    InputContext ResolveActiveContext(const InputContextState& state) const;
    std::string LookupAction(InputCode code, const InputContextState& state) const;
    int GetGameControlButtonForCode(InputCode code, const InputContextState& state) const;
    bool IsCodeBoundToAction(InputCode code, const std::string& actionId) const;

    void SetActionDown(const std::string& actionId, bool down);
    bool IsActionDown(const std::string& actionId) const;
    void ClearAllActionStates();

    void SyncControlRegistry() const;

private:
    friend struct NativeInputActions;
    InputMapService();

    bool LoadEmbeddedDefaultsLocked();
    bool ParseJsonBindingsLocked(const std::string& json, bool isOverride);
    std::string SerializeJsonLocked() const;
    void SyncControlRegistryLocked() const;
    ActionBinding* FindBindingMutableLocked(const std::string& actionId);
    const ActionBinding* FindBindingLocked(const std::string& actionId) const;

    mutable std::mutex m_mutex;
    bool m_initialized = false;
    bool m_legacyLayoutsMigrated = false;
    int m_legacyPhoneSubviewCount = 0;
    int m_legacyPadSubviewCount = 0;
    std::vector<ActionBinding> m_bindings;
    std::set<std::string> m_downActions;
    std::set<std::string> m_dynamicActionIds;
    std::vector<ActionBinding> m_dynamicDefaults;
    std::map<std::string, ActionBinding> m_savedDynamicBindings;
};

} // namespace Input
} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)

#endif // CAVER_INPUT_INPUT_MAP_SERVICE_H
