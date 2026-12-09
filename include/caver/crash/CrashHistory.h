#pragma once

#include <cstddef>
#include <string>

namespace Caver {
namespace Crash {

// Initialize while the application is healthy, before installing its handler.
void PrepareHistory(const std::string& documentsDirectory);
std::string LatestHistoryPath();
bool ClearEngineCache();

// Fixed-buffer operations also used by POSIX signal handlers.
constexpr size_t kHistoryPathCapacity = 4096;
bool MakeHistoryPath(char (&path)[kHistoryPathCapacity]);
void PublishLatestHistory(const char* path);

#if defined(__ANDROID__)
void InstallAndroidCrashHistory();
#endif

} // namespace Crash
} // namespace Caver
