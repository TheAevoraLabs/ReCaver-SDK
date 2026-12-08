#ifndef CAVER_LINUX_CUTSCENE_H
#define CAVER_LINUX_CUTSCENE_H

#if defined(__linux__) && !defined(__ANDROID__)
#include <string>

namespace Caver {
class RenderingContext;

namespace LinuxCutscene {
bool Play(const std::string& path, float volume);
void Update();
void Stop();
bool Draw(RenderingContext* context);
}
}
#endif

#endif
