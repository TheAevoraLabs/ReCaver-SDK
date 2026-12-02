// ReCaver Built-in Console Commands
// Credit: Quantum Creeper / Aevora Labs
// Registers /help, /gamemode, /spectator, /tp (/teleport), /lua, /recaver, /perflog.

#ifndef CAVER_CONSOLE_BUILTINCOMMANDS_H
#define CAVER_CONSOLE_BUILTINCOMMANDS_H

namespace Caver {
namespace Console {

// Idempotently registers all built-in console commands in CommandRegistry.
void RegisterBuiltinCommands();

} // namespace Console
} // namespace Caver

#endif // CAVER_CONSOLE_BUILTINCOMMANDS_H
