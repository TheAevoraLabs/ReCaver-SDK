// ReCaver Shared Lua Console Executor
// Credit: Quantum Creeper / Aevora Labs
// Shared Lua evaluation, print() capture, watchdog, and state resolution for
// both TCP TerminalServer and the in-game CommandConsoleOverlay.

#ifndef CAVER_TERMINAL_LUACONSOLEEXECUTOR_H
#define CAVER_TERMINAL_LUACONSOLEEXECUTOR_H

#include <string>

struct lua_State;

namespace Caver {

class GameViewController;
class ProgramState;

namespace Terminal {

struct LuaExecResult {
    bool success;
    std::string output;
    std::string returnValues;
    std::string error;

    LuaExecResult() : success(true) {}
    bool HasReturnValues() const { return !returnValues.empty(); }
};

class LuaConsoleExecutor {
public:
    typedef void (*BroadcastCallback)(const std::string& message);

    // Registers a fallback broadcast sink for uncaptured print() calls (e.g. TerminalServer).
    static void SetBroadcastCallback(BroadcastCallback cb);

    // Resolves the active lua_State (preferring Scene::m_rootState, falling back to ModLoader/fallbackL).
    static lua_State* ResolveActiveLuaState(GameViewController* viewController,
                                            lua_State* fallbackL,
                                            ProgramState** outProgramState = nullptr);

    // Ensures global print() on L routes through the shared capture/broadcast hook.
    static void EnsurePrintHook(lua_State* L);

    // Evaluates Lua code (trying "return <code>" first, then statement fallback) with
    // print() capture, hero/hiro binding, and instruction watchdog.
    static LuaExecResult Execute(const std::string& code,
                                 lua_State* L,
                                 ProgramState* programState = nullptr,
                                 GameViewController* viewController = nullptr,
                                 int watchdogInstructions = 250000);

    // Formats a single Lua stack value into a human-readable string.
    static std::string FormatValue(lua_State* L, int idx);

    // Formats a LuaExecResult for ANSI terminal output (TerminalServer).
    static std::string FormatAnsiResult(const LuaExecResult& result);

    // Formats a LuaExecResult for plain in-game console output.
    static std::string FormatPlainResult(const LuaExecResult& result);
};

} // namespace Terminal
} // namespace Caver

#endif // CAVER_TERMINAL_LUACONSOLEEXECUTOR_H
