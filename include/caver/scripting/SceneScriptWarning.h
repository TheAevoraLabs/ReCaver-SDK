#pragma once

#if !defined(CAVER_ORIGINAL)
#include "../console/ConsolePolicy.h"
#include "../core/SceneTransitionPreparation.h"
#include "../terminal/TerminalServer.h"

#include <android/log.h>
#include <cstdio>

namespace Caver {

inline bool LogSceneScriptWarning(const char* stage, const char* error)
{
    const auto* preparation = SceneTransitionPreparation::Current();
    if (!preparation)
        return false;

    const std::string message = "[Scene Lua warning] " + preparation->scenePath +
        " (" + stage + "): " + (error ? error : "unknown Lua error") + "\n";
#ifdef __ANDROID__
    __android_log_print(ANDROID_LOG_WARN, "CaverLua", "%s", message.c_str());
#else
    std::fputs(message.c_str(), stderr);
#endif
    if (Console::IsEnabled()) {
        auto& terminal = Terminal::TerminalServer::Get();
        if (terminal.IsRunning())
            terminal.Broadcast(message);
    }
    return true;
}

} // namespace Caver
#endif
