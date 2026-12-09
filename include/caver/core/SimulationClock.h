#pragma once

#include <cstdint>

namespace Caver {

// Runtime gameplay cadence. All access is on the application update thread.
class SimulationClock {
public:
    static constexpr double kDefaultRate = 60.0;
    static constexpr double kMinRate = 15.0;
    static constexpr double kMaxRate = 240.0;
    static constexpr double kMinSpeed = 0.05;
    static constexpr double kMaxSpeed = 4.0;
    static constexpr unsigned kMaxQueuedSteps = 600;

    static SimulationClock& Get();

    void BeginFrame(const void* owner, double elapsed, double gameplayScale);
    void RecordRender() { if (m_owner) ++m_measureFrames; }
    bool TakeTick(float& dt);
    void Release(const void* owner);
    void DiscardTime();

    bool SetRate(double rate);
    bool SetSpeed(double speed);
    void SetFrozen(bool frozen);
    bool QueueSteps(unsigned count);
    void Reset();

    double Rate() const { return m_rate; }
    double Speed() const { return m_speed; }
    double MeasuredRate() const { return m_measuredRate; }
    double MeasuredFps() const { return m_measuredFps; }
    double DroppedSeconds() const { return m_droppedSeconds; }
    uint64_t TickCount() const { return m_totalTicks; }
    bool IsFrozen() const { return m_frozen; }
    unsigned QueuedSteps() const { return m_pendingSteps; }
    float PresentationFraction() const;

private:
    static constexpr unsigned kMaxTicksPerFrame = 8;
    const void* m_owner = nullptr;
    double m_rate = kDefaultRate;
    double m_speed = 1.0;
    double m_elapsed = 0.0;
    double m_measureTime = 0.0;
    double m_measuredRate = 0.0;
    double m_measuredFps = 0.0;
    double m_droppedSeconds = 0.0;
    unsigned m_measureFrames = 0;
    unsigned m_measureTicks = 0;
    unsigned m_frameTicks = 0;
    unsigned m_pendingSteps = 0;
    uint64_t m_totalTicks = 0;
    bool m_frozen = false;
    bool m_canTick = false;
    bool m_hasTick = false;
};

} // namespace Caver
