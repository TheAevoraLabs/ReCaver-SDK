// ReCaver Embedded TCP Terminal Server
// Credit: Quantum Creeper / Aevora Labs
// Provides interactive Lua REPL and script streaming over TCP on desktop and mobile.

#ifndef CAVER_TERMINALSERVER_H
#define CAVER_TERMINALSERVER_H

#include "../../platform/OS.h"

#include <string>
#include <vector>
#include <queue>
#include <mutex>
#include <thread>
#include <atomic>
#include <cstdint>
#include <chrono>

struct lua_State;

namespace Caver {

class GameViewController;
class ProgramState;

namespace Terminal {

class TerminalServer {
public:
    static TerminalServer& Get();

    // Starts listening on first available port in [portStart, portEnd].
    bool Start(int portStart = 1337, int portEnd = 1345);
    void Stop();

    // Called once per frame on the main engine thread.
    void Tick(float deltaTime, GameViewController* viewController, lua_State* L = nullptr);

    int GetPort() const { return m_port; }
    bool IsRunning() const { return m_running; }
    void Broadcast(const std::string& message);

private:
    TerminalServer();
    ~TerminalServer();
    TerminalServer(const TerminalServer&);
    TerminalServer& operator=(const TerminalServer&);

    void NetworkThreadFunc();
    void HandleClientData(Caver::OS::SocketHandle clientFd, const char* data, size_t size);
    void ExecuteCommand(const std::string& command, lua_State* L, ProgramState* programState, GameViewController* viewController);

    std::atomic<bool> m_running;
    std::atomic<bool> m_startAttempted;
    std::atomic<int> m_port;
    Caver::OS::SocketHandle m_serverFd;
    Caver::OS::SocketHandle m_activeClientFd;
    std::thread m_networkThread;

    // Start/Stop serialize; recursive permits replacing a finished thread.
    std::recursive_mutex m_lifecycleMutex;
    std::mutex m_fdMutex;
    std::mutex m_stateMutex;
    std::mutex m_queueMutex;
    // Queue is bounded and tagged to the accepting session.
    struct QueuedCommand { uint64_t session; std::string code; };
    std::queue<QueuedCommand> m_commandQueue;
    uint64_t m_session = 0; // protected by m_fdMutex
    bool m_authenticated = false; // protected by m_fdMutex; only network thread writes
    std::chrono::steady_clock::time_point m_authDeadline{}, m_nextAccept{};
    std::string m_token, m_tokenPath;
#ifndef _WIN32
    int m_tokenDir = -1;
#endif
    bool CreateSessionToken();
    void RemoveSessionToken();
    size_t m_expectedPayload = 0; // network thread only
    void DisconnectClient();
    bool Enqueue(Caver::OS::SocketHandle clientFd, const std::string& code);
    std::string m_inputAccumulator;
    std::string m_currentSceneName;
    float m_fps;
};

} // namespace Terminal
} // namespace Caver

#endif // CAVER_TERMINALSERVER_H
