#ifndef CAVER_RENDER_VULKANLOG_H
#define CAVER_RENDER_VULKANLOG_H

#include <cstdarg>
#include <cstdio>
#include <cstring>
#ifdef __ANDROID__
#include <android/log.h>
#endif

namespace Caver {

inline void VulkanLog(const char* format, ...)
    __attribute__((format(printf, 1, 2)));

inline void VulkanLog(const char* format, ...) {
    va_list args;
    va_start(args, format);
#ifdef __ANDROID__
    int priority = ANDROID_LOG_INFO;
    if (std::strncmp(format, "[ERROR]", 7) == 0)
        priority = ANDROID_LOG_ERROR;
    else if (std::strncmp(format, "[WARN]", 6) == 0)
        priority = ANDROID_LOG_WARN;
    __android_log_vprint(priority, "CaverVulkan", format, args);
#else
    std::vfprintf(stderr, format, args);
#endif
    va_end(args);
}

} // namespace Caver

#endif
