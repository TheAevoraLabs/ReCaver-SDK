// OS.h -- Pure OS-agnostic Caver::OS platform abstraction frontends.
// Credit: Quantum Creeper / Aevora Labs.
//
// No platform headers (<windows.h>, <dlfcn.h>, <sys/stat.h>, etc.) are
// included here; implementations live in OS_posix.cpp and OS_win32.cpp.

#ifndef CAVER_PLATFORM_OS_H
#define CAVER_PLATFORM_OS_H

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace Caver {
namespace OS {

enum class OSFileType {
    Unknown = 0,
    File,
    Directory,
    Link,
    Socket,
    Fifo,
    CharDevice,
    BlockDevice,
    Other
};

struct OSFileStat {
    OSFileType type;
    uint32_t permissions; // POSIX-style 0777 mode bits
    uint64_t dev;
    uint64_t ino;
    uint64_t nlink;
    uint64_t uid;
    uint64_t gid;
    uint64_t rdev;
    uint64_t atime;
    uint64_t mtime;
    uint64_t ctime;
    uint64_t size;
    uint64_t blocks;
    uint64_t blksize;

    OSFileStat()
        : type(OSFileType::Unknown),
          permissions(0),
          dev(0),
          ino(0),
          nlink(0),
          uid(0),
          gid(0),
          rdev(0),
          atime(0),
          mtime(0),
          ctime(0),
          size(0),
          blocks(0),
          blksize(0) {}

    bool IsFile() const { return type == OSFileType::File; }
    bool IsDirectory() const { return type == OSFileType::Directory; }

    const char* ModeString() const {
        switch (type) {
            case OSFileType::File: return "file";
            case OSFileType::Directory: return "directory";
            case OSFileType::Link: return "link";
            case OSFileType::Socket: return "socket";
            case OSFileType::Fifo: return "named pipe";
            case OSFileType::CharDevice: return "char device";
            case OSFileType::BlockDevice: return "block device";
            default: return "other";
        }
    }
};

struct OSResolvedFrame {
    uint64_t address;
    std::string moduleName;
    std::string rawSymbol;
    std::string demangledSymbol;
    std::string fileLine;
    uint64_t offset;

    OSResolvedFrame() : address(0), offset(0) {}
};

typedef void (*Win32CrashLogCallback)(const char* exceptionName,
                                      uint64_t faultAddress,
                                      const uint64_t* addresses,
                                      size_t addressCount);

namespace DynamicLibrary {
void* Open(const char* name);
void* GetSymbol(void* handle, const char* sym);
void Close(void* handle);
uintptr_t GetModuleBase(const char* name);
} // namespace DynamicLibrary

namespace Memory {
void* AlignedAlloc(size_t size, size_t alignment);
void AlignedFree(void* ptr);
bool ProtectRWX(void* addr, size_t len);
void FlushInstructionCache(void* addr, size_t len);
} // namespace Memory

namespace FS {
bool Stat(const char* path, OSFileStat* out);
bool MakeDir(const char* path, uint32_t mode = 0770);
bool SetFileTimes(const char* path, uint64_t atime, uint64_t mtime);
bool OpenFolder(const char* path);
bool OpenURL(const char* url);
bool StrCaseEq(const char* a, const char* b);
int GetProcessId();
} // namespace FS

namespace Process {
bool SpawnDetached(const char* exe, const char* arg1 = nullptr);
std::string Demangle(const char* mangled);
void ResolveAddresses(const char* binaryPath,
                      uintptr_t binaryBase,
                      const std::vector<uint64_t>& addrs,
                      std::vector<OSResolvedFrame>& outFrames);
void InstallWin32CrashHandler(const char* binaryPath,
                              Win32CrashLogCallback logCallback);
bool LookupEmbeddedSymbol(uintptr_t addr,
                          std::string* outName,
                          uintptr_t* outSymAddr);
uintptr_t FindEmbeddedSymbolAddress(const char* name);
} // namespace Process

namespace Net {
typedef uintptr_t SocketHandle;
static const SocketHandle InvalidSocket = static_cast<SocketHandle>(-1);
} // namespace Net

// Convenience forwarding aliases directly in Caver::OS.
using Memory::AlignedAlloc;
using Memory::AlignedFree;
using Memory::ProtectRWX;
using Memory::FlushInstructionCache;

using FS::Stat;
using FS::MakeDir;
using FS::SetFileTimes;
using FS::OpenFolder;
using FS::OpenURL;
using FS::StrCaseEq;
using FS::GetProcessId;

using Process::SpawnDetached;
using Process::Demangle;
using Process::ResolveAddresses;
using Process::InstallWin32CrashHandler;
using Process::LookupEmbeddedSymbol;
using Process::FindEmbeddedSymbolAddress;

using Net::SocketHandle;
using Net::InvalidSocket;

} // namespace OS
} // namespace Caver

#endif // CAVER_PLATFORM_OS_H
