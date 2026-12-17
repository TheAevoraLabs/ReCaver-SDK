// Render backend preference (CaverVulkan Phase 8). Credit: Quantum
// Creeper / Aevora Labs.
//
// The Settings Panel RENDER tab offers a backend selector (VULKAN CORE
// vs OPENGL 3.3 vs OPENGL ES1). A live in-session switch is not real:
// the backend is fixed when the window/surface is created (desktop:
// SDL window kind + context; Android: MainActivity EGL vs
// VulkanActivity VulkanSurfaceView), so the selector records a
// persisted preference and the switch happens at the next boundary:
//   - Desktop: the preference applies on the next launch
//     (DesktopMain reads it before creating the window; CLI
//     --backend es1|gl3|vulkan and --vulkan override it).
//   - Android: the tap also switches activities immediately
//     (RenderBackendRequestActivitySwitch starts the other activity
//     and finishes this one; the game restarts into the new backend).
//     A cold launch reads the same file in MainActivity.onCreate and
//     forwards straight to VulkanActivity when it says "vulkan".
//
// Storage is a one-token text file, render_backend.txt, next to
// options.gopt in DocumentsDirectoryPath() (<exe>/Documents on
// desktop, <files>/Documents on Android — the same file the Java
// layer reads at launch). A new file on purpose: GameOptions is a
// golden layout (sizeof 0x68, static_assert) and must not gain a
// field.
#ifndef CAVER_RENDER_RENDERBACKENDPREFERENCE_H
#define CAVER_RENDER_RENDERBACKENDPREFERENCE_H

#include <string>

namespace Caver {

enum RenderBackendPreference {
    kRenderBackendES1 = 0,     // OpenGL ES 1.x fixed function (default)
    kRenderBackendGL3 = 1,     // OpenGL 3.3 core (desktop experimental)
    kRenderBackendVulkan = 2,  // Vulkan 1.0 (CaverVulkan)
    kRenderBackendCount = 3
};

// Display name for the settings panel button, e.g. "VULKAN CORE".
const char* RenderBackendPreferenceName(RenderBackendPreference backend);
// Token stored in render_backend.txt, e.g. "vulkan".
const char* RenderBackendPreferenceToken(RenderBackendPreference backend);
// True when `token` (whitespace-tolerant) names a backend.
bool RenderBackendPreferenceFromToken(const std::string& token,
                                     RenderBackendPreference* out);

// Desktop Nightly hides deprecated renderers unless explicitly enabled.
bool DeprecatedRenderersEnabled(const std::string& directory);
bool SaveDeprecatedRenderers(const std::string& directory, bool enabled);

// Next backend in the cycle of backends this build can actually run:
//   desktop Nightly: ES1 -> [opt-in GL3] -> Vulkan -> ES1
//   desktop experimental only:    ES1 -> GL3 -> ES1
//   Vulkan only (Android):        ES1 -> Vulkan -> ES1
//   neither:                      ES1 only (a tap is a no-op)
RenderBackendPreference RenderBackendNextPreference(
    RenderBackendPreference current);

// Reads <directory>/render_backend.txt (one token, "es1" / "gl3" /
// "vulkan"). False when the file is missing, unreadable, names an
// unknown token, or names a backend this build cannot run — in all
// of those cases there is NO preference and the caller must keep its
// default (desktop Nightly uses Vulkan). Explicit CLI overrides remain available.
bool RenderBackendPreferenceLoad(const std::string& directory,
                                 RenderBackendPreference* out);
// The backend actually running in this process (from the current
// RenderingContext): Vulkan when the context is a Vulkan context,
// GL3 when a GL3 backend exists (desktop experimental only), else
// ES1. The settings panel shows this when no preference is stored.
RenderBackendPreference RenderBackendActivePreference();
// Writes the token. False when the file cannot be written.
bool RenderBackendPreferenceSave(const std::string& directory,
                                 RenderBackendPreference backend);

// Android only: asks the Java layer to finish the current activity
// and start the activity for `useVulkan` (MainActivity <->
// VulkanActivity). No-op on desktop and on builds without
// CAVER_VULKAN: there the preference applies on the next launch
// instead. Implemented in engine/platform/NativeJNI.cpp on Android;
// the no-op lives here for every other build.
void RenderBackendRequestActivitySwitch(bool useVulkan);

#ifdef CAVER_DESKTOP
void QueueDesktopRendererChange(RenderBackendPreference backend);
bool TakeDesktopRendererChange(RenderBackendPreference* backend);
#endif

// Graphics quality presets for the GL3 / Vulkan remastered pipeline.
// Persisted in graphics_preset.txt next to options.gopt (never touches
// golden GameOptions layout).
enum GraphicsQualityPreset {
    kGraphicsPresetProVanilla = 0,
    kGraphicsPresetPerformance = 1,
    kGraphicsPresetBalanced = 2,
    kGraphicsPresetHigh = 3,
    kGraphicsPresetUltra = 4,
    kGraphicsPresetCount = 5
};

const char* GraphicsQualityPresetName(GraphicsQualityPreset preset);
const char* GraphicsQualityPresetToken(GraphicsQualityPreset preset);
bool GraphicsQualityPresetFromToken(const std::string& token,
                                    GraphicsQualityPreset* out);
GraphicsQualityPreset GraphicsQualityNextPreset(GraphicsQualityPreset current);
bool GraphicsQualityPresetFromEnv(GraphicsQualityPreset* out);
bool GraphicsQualityPresetLoad(const std::string& directory,
                               GraphicsQualityPreset* out);
bool GraphicsQualityPresetSave(const std::string& directory,
                               GraphicsQualityPreset preset);

bool ProVanillaMSAAEnabled();
bool SetProVanillaMSAAEnabled(bool enabled);

} // namespace Caver

#endif // CAVER_RENDER_RENDERBACKENDPREFERENCE_H
