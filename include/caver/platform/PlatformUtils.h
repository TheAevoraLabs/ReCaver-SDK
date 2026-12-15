// PlatformUtils.h — Cross-platform utility, clipboard, URL, quit, and
// soft-keyboard helpers. Credit: Quantum Creeper / Aevora Labs.

#ifndef CAVER_PLATFORM_PLATFORMUTILS_H
#define CAVER_PLATFORM_PLATFORMUTILS_H

#include <cstdint>
#include <string>

namespace Caver {

extern int FASTRANDOM_MAX;
void seed_fastrandom(int seed);
int fastrandom();
float frand();

#if defined(RUBY_CAVER) && RUBY_CAVER
std::uint64_t GetFastRandomState();
void RestoreFastRandomState(std::uint64_t state);
void ExchangeEditorResourcesPath(std::string& path);
#endif

std::string FindFileFromParentDirectories(const std::string& file,
                                          std::string startDirectory);
std::string ResourcesPath();
void SetResourcesPath(const std::string& path);
std::string SubdirectoryWithName(const std::string& path,
                                 const std::string& name,
                                 bool create = false);

std::string SHA1HashForString(const std::string& string);
std::string SHA1HashForBytes(const unsigned char* bytes, unsigned long length);

int OpenAAssetFileDescriptor(const std::string& path);
void SetWindowTitle(const std::string& title);

namespace Platform {

// Cross-platform clipboard, URL launch, and application exit helpers.
bool CopyToClipboard(const std::string& text,
                     const std::string& label = "Swordigo");
std::string GetClipboardText();
bool OpenURL(const std::string& url);
void QuitApplication();

// Cross-platform soft-keyboard / text-input helpers (SDL text input on
// desktop, JNI StartTextInputWithDelegate / StopTextInputWithDelegate on Android).
void OpenSoftKeyboard(const std::string& initialText = "");
void CloseSoftKeyboard();
std::string GetSoftKeyboardText();
bool IsSoftKeyboardDone();
bool IsSoftKeyboardOpen();

#ifndef CAVER_DESKTOP
bool IsDesktop();
bool IsFullscreen();
void SetFullscreen(bool fullscreen);
void ToggleFullscreen();
void GetCurrentResolution(int* width, int* height);
void SetResolution(int width, int height);
bool IsVSync();
void SetVSync(bool vsync);
#endif

} // namespace Platform

} // namespace Caver

#endif // CAVER_PLATFORM_PLATFORMUTILS_H
