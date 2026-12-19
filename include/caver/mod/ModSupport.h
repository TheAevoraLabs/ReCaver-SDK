// Caver::Mod compile-time gate. Credit: Quantum Creeper / Aevora Labs.
//
// The mod subsystem is strictly opt-in. It is enabled only when a build
// defines CAVER_MOD_SUPPORT and does NOT define CAVER_ORIGINAL:
//
//   CAVER_MOD_SUPPORT + (no CAVER_ORIGINAL)  -> mod code compiles in
//   CAVER_ORIGINAL                           -> mod code is preprocessed out
//   neither                                  -> mod code is preprocessed out
//
// Every mod translation unit and every engine-side call site wraps its
// body in `#if CAVER_MOD_ENABLED`, so a parity build against the golden
// libswordigo.so contains exactly zero mod code and zero extra fields.
#ifndef CAVER_MODSUPPORT_H
#define CAVER_MODSUPPORT_H

#if defined(CAVER_MOD_SUPPORT) && !defined(CAVER_ORIGINAL)
#define CAVER_MOD_ENABLED 1
#else
#define CAVER_MOD_ENABLED 0
#endif

#include <string>
#include <vector>

namespace Caver {
namespace Mod {

// Returns true if running under Relaunch / Launcher harness mode.
// Only launcher-specific virtual path resolution and legacy overrides branch on this.
// All extended Mod APIs (Character actions, Mini, fs, io, os, UI stubs) remain fully
// available in both standalone APK and launcher mode.
bool isLauncher();
void SetLauncherMode(bool enabled);

void SetLauncherExternalDir(const std::string& dir);
const std::string& GetLauncherExternalDir();

void SetLauncherAssetRoots(const std::vector<std::string>& roots);
void SetActiveModId(const std::string& modId);
const std::string& GetActiveModId();

// Ruby scene-tester mode (launches a single scene from an external resource directory)
bool isRuby();
void SetRubyMode(bool enabled);
void SetRubyResourceDir(const std::string& dir);
const std::string& GetRubyResourceDir();
void SetRubyBootScene(const std::string& scene);
const std::string& GetRubyBootScene();

// Virtual File System (VFS) resolution for launcher mode
bool ResolveVFSPath(const std::string& virtualPath, std::string* outDiskPath);
bool RedirectSavePath(const std::string& origPath, std::string* outSavePath);
bool GetModSavesDirectory(std::string* outDir);

void SetAndroidJavaVM(void* vm);
void* GetAndroidJavaVM();
void SetAndroidCacheDirPath(const std::string& dir);
const std::string& GetAndroidCacheDirPath();

void SetCurrentModDirectory(const std::string& dir);
const std::string& GetCurrentModDirectory();
void* GetAndroidActivity();
void* LoadAndroidDexClass(const char* dexPath, const char* className);

void SetTimeScale(float scale);
float GetTimeScale();
void SetCinematicCamera(bool active, float focusX, float focusY, float focusZ,
                        float zoomScale, float shakeIntensity);
bool GetCinematicCamera(float* focusX, float* focusY, float* focusZ,
                        float* zoomScale, float* shakeIntensity);

} // namespace Mod
} // namespace Caver

#endif
