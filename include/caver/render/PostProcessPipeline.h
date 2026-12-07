// PostProcessPipeline for CaverEngine OpenGL 3.3 Core (nightly only).
//
// Frame flow (all HDR until the composite):
//   BeginScene  -> MSAA R11G11B10F (fallback RGBA16F) scene FBO
//   EndSceneAndComposite:
//     1. MSAA resolve (colour + depth)
//     2. Half-res R8 AO (S4AO Low/Med or GTAO High/Ultra) + 2-pass bilateral blur
//     3. Bloom pyramid (DualFilter 4/5-lvl or 6-lvl Karis + tent upsample)
//     4. Composite: lens CA, multi-bounce AO, bloom, Filmic/ACES/AgX tonemap, grade -> LDR
//     5. Display pass: FXAA, sharpen, vignette, grain + IGN dither -> default framebuffer
//
// Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_RENDER_POSTPROCESSPIPELINE_H
#define CAVER_RENDER_POSTPROCESSPIPELINE_H

#ifdef CAVER_DESKTOP_EXPERIMENTAL

#include "FrameBufferObject.h"
#include "RenderBackendPreference.h"
#include <chrono>
#include "shaders/gen/effects/ao_blur.glsl.gen.h"
#include "shaders/gen/effects/glow.glsl.gen.h"
#include "shaders/gen/effects/post_composite.glsl.gen.h"
#include "shaders/gen/effects/post_final.glsl.gen.h"
#include "shaders/gen/effects/ssao.glsl.gen.h"

namespace Caver {

class RenderingContext;

namespace Render {

enum class AOTier {
    Off = 0,
    S4AOLow = 1,
    S4AOMed = 2,
    GTAOHigh = 3,
    GTAOUltra = 4
};

enum class BloomTier {
    Off = 0,
    DualFilter4 = 1,
    KarisDual6 = 2
};

enum class Tonemapper {
    Shoulder = 0,
    Filmic = 1,
    ACES = 2,
    AgX = 3
};

class PostProcessPipeline {
public:
    PostProcessPipeline();
    ~PostProcessPipeline();

    bool Init(int width, int height);
    void Destroy();
    void Resize(int width, int height);
    void SetOutputViewport(int x, int y, int width, int height);
    void SetRenderScale(float scale);
    float RenderScale() const { return m_renderScale; }
    float EffectiveRenderScale(int outputWidth, int outputHeight) const;

    // Call before 3D world scene draws (binds MSAA HDR FBO)
    void BeginScene(RenderingContext* context);

    // Call after 3D world scene draws and before 2D GUI (resolves MSAA, runs the
    // whole post stack, renders to FBO 0)
    void EndSceneAndComposite(RenderingContext* context);

    // The projection the lit world was drawn with (column-major). Lets SSAO rebuild
    // exact view-space positions from depth. Cheap: call it per lit draw.
    void SetSceneProjection(const float* proj16);

    // ---- Tuning ---------------------------------------------------------
    void SetBloomEnabled(bool enabled) { m_bloomEnabled = enabled; }
    bool BloomEnabled() const { return m_bloomEnabled; }
    void SetBloomIntensity(float intensity) { m_bloomIntensity = intensity; }
    void SetBloomThreshold(float threshold) { m_bloomThreshold = threshold; }
    void SetBloomScatter(float scatter) { m_bloomScatter = scatter; }
    void SetExposure(float exposure) { m_exposure = exposure; }
    void SetVibrance(float vibrance) { m_vibrance = vibrance; }
    void SetSaturation(float saturation) { m_saturation = saturation; }
    void SetContrast(float contrast) { m_contrast = contrast; }

    void SetSSAOEnabled(bool enabled) { m_ssaoEnabled = enabled; }
    bool SSAOEnabled() const { return m_ssaoEnabled; }
    // radius in world units, intensity 0..1, power (contrast of the occlusion)
    void SetSSAOParams(float radius, float intensity, float power) {
        m_aoRadius = radius; m_aoIntensity = intensity; m_aoPower = power;
    }
    // linear view depth where AO starts / finishes fading (keeps backdrops AO-free)
    void SetSSAOFade(float start, float end) { m_aoFadeStart = start; m_aoFadeEnd = end; }

    void SetFXAAEnabled(bool enabled) { m_fxaaEnabled = enabled; }
    bool FXAAEnabled() const { return m_fxaaEnabled; }
    void SetSharpen(float amount) { m_sharpen = amount; }
    void SetVignette(float strength) { m_vignette = strength; }
    void SetGrain(float amount) { m_grain = amount; }
    void SetChromaticAberration(float amount) { m_chroma = amount; }

    void SetMSAASamples(int samples);
    int MSAASamples() const { return m_msaaSamples; }

    void SetQualityPreset(Caver::GraphicsQualityPreset preset);
    Caver::GraphicsQualityPreset QualityPreset() const { return m_preset; }

    void SetAOTier(AOTier tier);
    AOTier GetAOTier() const { return m_aoTier; }
    void SetBloomTier(BloomTier tier, int levels = 0);
    BloomTier GetBloomTier() const { return m_bloomTier; }
    void SetTonemapper(Tonemapper tm) { m_tonemapper = tm; }
    Tonemapper GetTonemapper() const { return m_tonemapper; }
    void SetDitherEnabled(bool enabled) { m_ditherEnabled = enabled; }
    bool DitherEnabled() const { return m_ditherEnabled; }
    void SetFastLuminance(bool enabled) { m_fastLuminance = enabled; }
    bool FastLuminance() const { return m_fastLuminance; }
    void SetContactShadowsEnabled(bool enabled) { m_contactShadows = enabled; }
    bool ContactShadowsEnabled() const { return m_contactShadows; }

    // 0 = off, 1 = AO only, 2 = bloom only (also settable via env CAVER_POSTFX_DEBUG=ao|bloom)
    void SetDebugView(int mode) { m_debugView = mode; }

    // Pro Vanilla bypasses enhanced effects. Optional SDR MSAA is resolved
    // into the window before the UI draws.
    void SetVanillaMode(bool enabled);
    bool VanillaMode() const { return m_vanillaMode; }
    int VanillaMSAASamples() const { return m_vanillaSamples; }

    void SetBiome(int biomeId) { m_biomeId = biomeId; }
    int Biome() const { return m_biomeId; }

    bool IsActive() const { return m_active; }
    int Width() const { return m_width; }
    int Height() const { return m_height; }

private:
    void InitTriangleVAO();
    void InitShaders();
    void RenderFullscreenTriangle();
    void ComputeInverseProjection(float* invProj16, bool* isOrtho) const;
    bool CreateHDRTargets(int width, int height, int samples);

    int m_width;
    int m_height;
    int m_aoWidth;
    int m_aoHeight;
    float m_renderScale;
    bool m_renderScaleExplicit;
    bool m_active;
    bool m_vanillaMode;
    int m_msaaSamples;
    Caver::GraphicsQualityPreset m_preset;
    FBOColorFormat m_hdrFormat;

    // Tuning state
    bool m_bloomEnabled;
    BloomTier m_bloomTier;
    int m_bloomLevels;
    float m_bloomIntensity;
    float m_bloomThreshold;
    float m_bloomKnee;
    float m_bloomScatter;
    Tonemapper m_tonemapper;
    bool m_fastLuminance;
    bool m_contactShadows;
    float m_exposure;
    float m_vibrance;
    float m_saturation;
    float m_contrast;
    bool m_ssaoEnabled;
    AOTier m_aoTier;
    float m_aoRadius;
    float m_aoIntensity;
    float m_aoPower;
    float m_aoFadeStart;
    float m_aoFadeEnd;
    bool m_fxaaEnabled;
    bool m_ditherEnabled;
    float m_sharpen;
    float m_vignette;
    float m_grain;
    float m_chroma;
    int m_debugView;
    int m_biomeId;

    // Captured scene projection (0 = none yet, use built-in default)
    float m_sceneProj[16];
    bool m_haveSceneProj;

    static const int kBloomLevels = 6;

    // FBO hierarchy
    FrameBufferObject m_vanillaSceneFBO;
    bool m_vanillaMSAARequested = false;
    int m_vanillaSamples = 1;
    FrameBufferObject m_msaaSceneFBO;      // MSAA R11G11B10F (or RGBA16F) + Depth24Stencil8
    FrameBufferObject m_resolvedSceneFBO;  // 1x R11G11B10F (or RGBA16F) + Depth24Stencil8 texture
    FrameBufferObject m_aoFBO[2];          // half-res R8 AO ping-pong
    FrameBufferObject m_bloomDown[kBloomLevels];      // 1/2 ... 1/64
    FrameBufferObject m_bloomUp[kBloomLevels - 1];    // 1/32 ... 1/2
    FrameBufferObject m_ldrFBO;            // 1x RGBA8 (tonemapped, pre-display)

    // ShaderGL3 programs
    SsaoShaderGL3 m_shaderSSAO;
    AoBlurShaderGL3 m_shaderAOBlur;
    GlowShaderGL3 m_shaderGlow;
    PostCompositeShaderGL3 m_shaderComposite;
    PostFinalShaderGL3 m_shaderFinal;

    // Fullscreen triangle
    unsigned int m_triVAO;
    unsigned int m_triVBO;

    int m_outX = 0;
    int m_outY = 0;
    int m_outW = 0;
    int m_outH = 0;
    int m_pendingWidth = 0;
    int m_pendingHeight = 0;
    bool m_hasPendingResize = false;
    std::chrono::steady_clock::time_point m_pendingResizeTime;
};

} // namespace Render
} // namespace Caver

#endif // CAVER_DESKTOP_EXPERIMENTAL

#endif // CAVER_RENDER_POSTPROCESSPIPELINE_H
