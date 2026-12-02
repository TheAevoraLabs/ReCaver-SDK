#ifndef CAVER_PLAYERINPUT_H
#define CAVER_PLAYERINPUT_H

namespace Caver {

struct PlayerInputState {
    float moveX = 0.0f;   // -1..1 (strafe/left-right)
    float moveY = 0.0f;   // -1..1 (forward/backward)
    float lookX = 0.0f;   // delta yaw
    float lookY = 0.0f;   // delta pitch
    bool jump = false;
    bool attack = false;
    bool magic = false;
    bool floatingPad = false;
    bool fastRun = false;
    bool isAnalog = false;
    bool jumpPressed = false;
    bool attackPressed = false;
};

enum class PlayerAction { Jump, Attack, Magic, FastRun };

class PlayerInput {
public:
    static PlayerInput& Shared();

    void SetMove(float moveX, float moveY);
    void SetAnalogMove(float moveX, float moveY);
    void AddLook(float deltaYaw, float deltaPitch);
    void SetActions(bool jump, bool attack, bool magic);
    void SetButtonAction(PlayerAction action, bool pressed);
    void SetFastRun(bool fastRun);
    void SetFloatingPad(bool floating);
    void ResetFrameDeltas();
    void ResetAll();

    const PlayerInputState& State() const { return m_state; }
    PlayerInputState& MutableState() { return m_state; }

private:
    PlayerInput() = default;
    PlayerInput(const PlayerInput&) = delete;
    PlayerInput& operator=(const PlayerInput&) = delete;

    PlayerInputState m_state;
    PlayerInputState m_keyboard;
    PlayerInputState m_touch;
    void UpdateMove();
    void UpdateActions();
};

} // namespace Caver

#endif // CAVER_PLAYERINPUT_H
