// ReCaver Command Router
// Credit: Quantum Creeper / Aevora Labs
// Routes '/' prefixed input to CommandRegistry and non-'/' input to LuaConsoleExecutor,
// enforcing ConsolePolicy at entry.

#ifndef CAVER_CONSOLE_COMMANDROUTER_H
#define CAVER_CONSOLE_COMMANDROUTER_H

#include <string>

struct lua_State;

namespace Caver {

class GameViewController;

namespace Console {

struct RouteResult {
    bool executed;
    bool isCommand;
    bool ok;
    std::string output;

    RouteResult() : executed(false), isCommand(false), ok(true) {}
};

class CommandRouter {
public:
    static CommandRouter& Get();

    // Routes input: '/' -> CommandRegistry, otherwise -> LuaConsoleExecutor.
    RouteResult Execute(const std::string& input,
                        GameViewController* viewController,
                        lua_State* fallbackL = nullptr);

private:
    CommandRouter() {}
    CommandRouter(const CommandRouter&) = delete;
    CommandRouter& operator=(const CommandRouter&) = delete;
};

} // namespace Console
} // namespace Caver

#endif // CAVER_CONSOLE_COMMANDROUTER_H
