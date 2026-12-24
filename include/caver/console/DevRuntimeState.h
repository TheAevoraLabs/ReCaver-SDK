// ReCaver Ephemeral Developer Runtime State
// Credit: Quantum Creeper / Aevora Labs
// Cross-scene singleton holding volatile dev state (gamemode, perflog,
// flightSpeed). Never serialized to PlayerProfile or save files.

#ifndef CAVER_CONSOLE_DEVRUNTIMESTATE_H
#define CAVER_CONSOLE_DEVRUNTIMESTATE_H

namespace Caver {
namespace Console {

enum class GameMode {
    Survival = 0,
    Creative = 1,
    Spectator = 2
};

class DevRuntimeState {
public:
    static DevRuntimeState& Get();

    GameMode GetGameMode() const;
    void SetGameMode(GameMode mode);

    bool IsCreative() const { return GetGameMode() == GameMode::Creative; }
    bool IsSurvival() const { return GetGameMode() == GameMode::Survival; }
    bool IsSpectator() const { return GetGameMode() == GameMode::Spectator; }

    bool IsPerfLogEnabled() const;
    void SetPerfLogEnabled(bool enabled);

    float GetFlightSpeed() const;
    void SetFlightSpeed(float speed);

    void Reset();

private:
    DevRuntimeState();
    DevRuntimeState(const DevRuntimeState&) = delete;
    DevRuntimeState& operator=(const DevRuntimeState&) = delete;

    GameMode m_gameMode;
    bool m_perfLogEnabled;
    float m_flightSpeed;
};

} // namespace Console
} // namespace Caver

#endif // CAVER_CONSOLE_DEVRUNTIMESTATE_H
