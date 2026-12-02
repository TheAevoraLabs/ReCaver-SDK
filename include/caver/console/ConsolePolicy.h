// ReCaver Console Policy & 4-Tier Kill-Switch
// Credit: Quantum Creeper / Aevora Labs
// Controls whether the in-game developer console and commands are enabled:
//   Tier 1: Compile-time (#if !defined(CAVER_ORIGINAL))
//   Tier 2: Process-launch (--no-console CLI flag or CAVER_CONSOLE=0 env var)
//   Tier 3: Public C++ init API (SetEnabled(bool), LockPolicy())
//   Tier 4: Mod / Lua veto & per-command block / OnCommand hook

#ifndef CAVER_CONSOLE_CONSOLEPOLICY_H
#define CAVER_CONSOLE_CONSOLEPOLICY_H

#include <functional>
#include <string>
#include <vector>

#if !defined(CAVER_ORIGINAL)
#define CAVER_CONSOLE_ENABLED 1
#else
#define CAVER_CONSOLE_ENABLED 0
#endif

namespace Caver {
namespace Console {

typedef std::function<bool(const std::string& rawInput, std::string& outError)> CommandHookFn;

// Tier 2: Process-launch initialization (scans argv for --no-console and env CAVER_CONSOLE=0).
void InitFromArgsAndEnv(int argc, char** argv);
void DisableFromCommandLine();
bool IsDisabledByEnvOrCli();

// Tier 3: Public C++ runtime control & policy lock.
void SetEnabled(bool enabled);
void LockPolicy();
bool IsPolicyLocked();

// Tier 4: Mod / Lua veto & per-command blocking.
void SetModVetoed(bool vetoed, const std::string& modId = std::string());
bool IsModVetoed();
const std::string& GetVetoModId();

void BlockCommand(const std::string& commandName);
void UnblockCommand(const std::string& commandName);
bool IsCommandBlocked(const std::string& commandName);
std::vector<std::string> GetBlockedCommands();
void ClearModRestrictions();

// Tier 4: Optional OnCommand filter hook (returns false to cancel execution).
void SetCommandHook(CommandHookFn hook);
bool RunCommandHook(const std::string& rawInput, std::string& outError);

// Master query combining all 4 tiers.
bool IsEnabled();
const char* GetDisableReason();

} // namespace Console
} // namespace Caver

#endif // CAVER_CONSOLE_CONSOLEPOLICY_H
