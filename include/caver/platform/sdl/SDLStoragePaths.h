// SDL3 user storage, async file prefetch, native file dialogs, system theme,
// and taskbar/dock window progress helpers. Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_PLATFORM_SDL_SDLSTORAGEPATHS_H
#define CAVER_PLATFORM_SDL_SDLSTORAGEPATHS_H

#if defined(CAVER_DESKTOP) && !defined(CAVER_ORIGINAL) && !defined(__ANDROID__)

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

struct SDL_Storage;
struct SDL_Window;

namespace Caver {
namespace Platform {
namespace SDL {

struct FileDialogFilter {
    const char* name;
    const char* pattern;
};

typedef std::function<void(bool cancelled, const std::vector<std::string>& paths, int filterIndex)> FileDialogCallback;
typedef std::function<void(bool ok, std::vector<uint8_t>&& data)> AsyncPrefetchCallback;

// User storage (SDL_OpenUserStorage / SDL_StorageReady / SDL_ReadStorageFile / SDL_WriteStorageFile).
SDL_Storage* OpenUserStorage(const char* org, const char* app);
bool IsStorageReady(SDL_Storage* storage);
void CloseStorage(SDL_Storage* storage);
bool ReadStorageFile(SDL_Storage* storage, const char* path, std::vector<uint8_t>& outData);
bool WriteStorageFile(SDL_Storage* storage, const char* path, const void* data, size_t size);

// Asynchronous file prefetch (SDL_AsyncIOFromFile / SDL_ReadAsyncIO / SDL_GetAsyncIOResult).
bool PrefetchFileAsync(const std::string& path, AsyncPrefetchCallback cb);
int PollAsyncIO();

// Native file open/save dialogs (SDL_ShowOpenFileDialog / SDL_ShowSaveFileDialog).
void ShowOpenFileDialog(SDL_Window* window,
                        const std::vector<FileDialogFilter>& filters,
                        const char* defaultLocation,
                        bool allowMany,
                        FileDialogCallback cb);

void ShowSaveFileDialog(SDL_Window* window,
                        const std::vector<FileDialogFilter>& filters,
                        const char* defaultLocation,
                        FileDialogCallback cb);

// System theme & window progress.
bool IsSystemDarkTheme();
bool SetWindowProgress(SDL_Window* win, int state, float progress);

} // namespace SDL
} // namespace Platform
} // namespace Caver

#endif // CAVER_DESKTOP && !CAVER_ORIGINAL && !__ANDROID__

#endif // CAVER_PLATFORM_SDL_SDLSTORAGEPATHS_H
