// ReCaver Ephemeral Developer Runtime State
// Credit: Quantum Creeper / Aevora Labs
// Cross-scene singleton holding volatile dev state (gamemode, spectator, perflog,
// flightSpeed). Never serialized to PlayerProfile or save files.

#ifndef CAVER_CONSOLE_DEVRUNTIMESTATE_H
#define CAVER_CONSOLE_DEVRUNTIMESTATE_H

namespace Caver {
namespace Console {

enum class GameMode {
    Survival = 0,
    Creative = 1
};

class DevRuntimeState {
public:
    static DevRuntimeState& Get();

    GameMode GetGameMode() const { return m_gameMode; }
    void SetGameMode(GameMode mode) { m_gameMode = mode; }

    bool IsCreative() const { return m_gameMode == GameMode::Creative; }
    bool IsSurvival() const { return m_gameMode == GameMode::Survival; }

    bool IsSpectator() const { return m_spectator; }
    void SetSpectator(bool spectator) { m_spectator = spectator; }

    bool IsPerfLogEnabled() const { return m_perfLogEnabled; }
    void SetPerfLogEnabled(bool enabled) { m_perfLogEnabled = enabled; }

    float GetFlightSpeed() const { return m_flightSpeed; }
    void SetFlightSpeed(float speed);

    void Reset();

private:
    DevRuntimeState();
    DevRuntimeState(const DevRuntimeState&) = delete;
    DevRuntimeState& operator=(const DevRuntimeState&) = delete;

    GameMode m_gameMode;
    bool m_spectator;
    bool m_perfLogEnabled;
    float m_flightSpeed;
};

} // namespace Console
} // namespace Caver

#endif // CAVER_CONSOLE_DEVRUNTIMESTATE_H
