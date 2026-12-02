#pragma once

#include <string>

namespace Caver {

class ProgramState;

struct ConsoleResult {
    bool success;
    std::string output;
};

// Evaluate a synchronous console chunk on the thread that owns the scene VM.
ConsoleResult EvaluateConsoleLua(ProgramState& program, const std::string& source);

}
