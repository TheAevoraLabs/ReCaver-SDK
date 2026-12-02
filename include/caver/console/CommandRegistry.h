// ReCaver Command Registry, Tokenizer & Autocomplete
// Credit: Quantum Creeper / Aevora Labs
// Data-driven command specification, syntax-highlighting tokenizer, tab completion,
// and /help generator for the in-game developer console.

#ifndef CAVER_CONSOLE_COMMANDREGISTRY_H
#define CAVER_CONSOLE_COMMANDREGISTRY_H

#include <functional>
#include <string>
#include <vector>

struct lua_State;

namespace Caver {

class GameViewController;
class ProgramState;

namespace Console {

enum class ArgType {
    Enum,
    Bool,
    Float,
    Int,
    Vec3,
    RestString
};

struct ArgSpec {
    std::string name;
    ArgType type;
    bool required;
    std::vector<std::string> enumValues;
    std::string description;

    ArgSpec() : type(ArgType::RestString), required(true) {}
    ArgSpec(const std::string& n, ArgType t, bool req,
            const std::vector<std::string>& enums = std::vector<std::string>(),
            const std::string& desc = std::string())
        : name(n), type(t), required(req), enumValues(enums), description(desc) {}
};

struct CommandContext {
    GameViewController* viewController;
    lua_State* luaState;
    ProgramState* programState;
    std::string rawInput;

    CommandContext()
        : viewController(nullptr), luaState(nullptr), programState(nullptr) {}
};

struct CommandResult {
    bool ok;
    std::string output;

    CommandResult() : ok(true) {}
    CommandResult(bool success, const std::string& out) : ok(success), output(out) {}
};

typedef std::function<CommandResult(const std::vector<std::string>& args, const CommandContext& ctx)> CommandHandler;

struct CommandSpec {
    std::string name;
    std::vector<std::string> aliases;
    std::string summary;
    std::vector<ArgSpec> args;
    CommandHandler handler;
};

enum class TokenKind {
    CommandValid,
    CommandInvalid,
    ArgValid,
    ArgInvalid,
    Number,
    String,
    LuaCode
};

struct TokenSpan {
    std::string text;
    TokenKind kind;

    TokenSpan() : kind(TokenKind::LuaCode) {}
    TokenSpan(const std::string& t, TokenKind k) : text(t), kind(k) {}
};

class CommandRegistry {
public:
    static CommandRegistry& Get();

    void Register(const CommandSpec& spec);
    bool Unregister(const std::string& name);

    const CommandSpec* Find(const std::string& nameOrAlias) const;
    std::vector<const CommandSpec*> ListAll() const;

    // Tokenizes an input line into colored spans for FontText rendering.
    std::vector<TokenSpan> Tokenize(const std::string& input) const;

    // Returns tab-completion candidates for the current cursor/end-of-line token.
    std::vector<std::string> Complete(const std::string& input) const;

    // Replaces the trailing token of input with the chosen completion string.
    std::string ApplyCompletion(const std::string& input, const std::string& completion) const;

    // Generates formatted help text for all commands or a specific command.
    std::string GenerateHelp(const std::string& commandName = std::string()) const;

    // Parses and executes a '/' command line.
    CommandResult Execute(const std::string& input, const CommandContext& ctx) const;

private:
    CommandRegistry() {}
    CommandRegistry(const CommandRegistry&) = delete;
    CommandRegistry& operator=(const CommandRegistry&) = delete;

    std::vector<CommandSpec> m_specs;
};

} // namespace Console
} // namespace Caver

#endif // CAVER_CONSOLE_COMMANDREGISTRY_H
