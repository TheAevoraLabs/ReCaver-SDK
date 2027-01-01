// Vulkan backend public interface (CaverVulkan Phases 1-2).
// Credit: Quantum Creeper / Aevora Labs.
//
// Mirrors the non-intrusive side-table design of GL3Backend.h: backend
// state lives in a map keyed by RenderingContext pointer
// (VulkanBackend.cpp), so the RenderingContext layout (golden-verified
// sizeof 0x128) never changes. All functions are free functions in
// namespace Caver, taking RenderingContext* first.
//
// Decided layouts (the docs contradict themselves; these are the
// fork's choices, recorded here so later phases build to one layout):
//   - Descriptor sets follow VULKAN_CODE_SNIPPETS.md section 6: Set 0 =
//     material texture, Set 1 = shadow map, Set 2 = LightingUBO. (The
//     architecture doc's Set 0 = global uniforms / Set 1 = textures /
//     Set 2 = shadow layout is superseded.)
//   - Push constants: 128-byte VERTEX block (MVP + modelView), per
//     Snippets section 5. No fragment push constants (the arch doc's
//     128-byte fragment block is superseded; the Snippets section 6
//     fragment shader takes everything through descriptor sets).
//   - Frames in flight: kMaxFramesInFlight = 2, double-buffered (the
//     plan's value; the arch doc's "triple buffer" is superseded).
//   - Present mode: Android FIFO; desktop MAILBOX preferred, FIFO
//     fallback.
//   - MSAA: 4x where supported, matching the GL3 High preset.
//   - Loader: hand-written dlopen loader (VulkanLoader.h), no volk,
//     no link-time libvulkan.
//
// Desktop Vulkan includes swapchain and draw transport, a shadow atlas,
// procedural 3D sky, imported glTF materials, and multi-pass HDR post.
#ifndef CAVER_RENDER_VULKANBACKEND_H
#define CAVER_RENDER_VULKANBACKEND_H

#ifdef CAVER_VULKAN

#include "../../core/Rectangle.h"
#include "VulkanLighting.h"
#include <vulkan/vulkan_core.h>

namespace Caver {

namespace Render { enum class LightingEnvironment; }

struct Sky3DConfig;
struct GltfMaterial;


class RenderingContext;
class Camera;
struct Matrix4;
class Texture;
class VertexArrayObject;

// ---- Lifecycle (Phases 1-2, implemented) --------------------------

// True when the context runs the Vulkan backend (m_api ==
// RenderingAPIVulkan). Engine TUs use this to guard raw GL calls
// that must not run without a GL context. RenderingAPIVulkan is
// defined unconditionally in RenderingContext.h, so this is safe
// to call from any TU.
bool VulkanIsVulkanContext(RenderingContext* context);
bool VulkanBackendIsProVanilla(RenderingContext* context);
int VulkanProVanillaMSAASamples();

// Creates the loader, instance, physical/logical device, VMA
// allocator and, when a native window handle is supplied, the surface
// + swapchain. `nativeWindowHandle` is borrowed on every platform
// (the caller keeps owning it): Android ANativeWindow* (acquired by
// the JNI layer via ANativeWindow_fromSurface, released by that layer
// after shutdown) and desktop SDL_Window* (owned by DesktopWindow).
// The backend destroys the VkSurfaceKHR it creates, never the window.
//   - Android: ANativeWindow*
//   - Desktop: SDL_Window* (owned by DesktopWindow)
//   - Probe:   null (device-only init, no surface/swapchain)
// False on any failure: the caller must fall back to the ES1 backend
// (loudly), exactly like the GL3 init-failure path in DesktopMain.
// Safe to call more than once for the same context (second call is a
// no-op true when already initialized).
bool VulkanBackendInit(RenderingContext* context, void* nativeWindowHandle);
// Creates a UI surface without scene HDR, shadows or scene MSAA.
bool VulkanBackendInitForGUI(RenderingContext* context, void* nativeWindowHandle);

// Render to a sampled image using a host-owned Vulkan device and queue.
bool VulkanBackendInitHosted(RenderingContext* context, VkInstance instance,
                             VkPhysicalDevice physicalDevice, VkDevice device, VkQueue queue,
                             unsigned int queueFamily, unsigned int width, unsigned int height,
                             bool enhanced);
VkImage VulkanBackendHostedImage(RenderingContext* context);
void VulkanBackendWaitIdle(RenderingContext* context);

// Destroys the swapchain, surface (Android-owned ANativeWindow only),
// device and instance. Safe on a context with no backend.
void VulkanBackendShutdown(RenderingContext* context);
void VulkanBackendSuspendSurface(RenderingContext* context);

// True while a backend exists for this context and finished init.
bool VulkanBackendIsActive(RenderingContext* context);
// Unlike IsActive, requires a complete usable surface generation.
bool VulkanBackendHasSurface(RenderingContext* context);

// Hands a native window to an already-initialized (device-only)
// backend and builds its surface + swapchain. The probe and the
// Android surface callback use this when the surface arrives after
// device init. False when there is no backend, or surface/swapchain
// creation fails.
bool VulkanBackendSetNativeWindow(RenderingContext* context,
                                  void* nativeWindowHandle);

// Resizes the active swapchain and dependent HDR post targets to match
// new window drawable dimensions.
bool VulkanBackendResize(RenderingContext* context, unsigned int width,
                         unsigned int height);

// Phase 1 gate output: logs the physical device name, vendor ID,
// Vulkan API version and memory heap sizes for this context's device.
bool VulkanBackendLogDeviceInfo(RenderingContext* context);

// ---- Frame API (Phases 2-4, implemented) --------------------------
//
// One frame is BeginFrame (acquire + begin the MSAA render pass) /
// EndFrame (end pass, submit + present). The desktop render loop and
// the Android VulkanSurfaceView thread drive frames this way.
// BeginFrame is idempotent (true when a frame is already begun — the
// desktop loop begins the frame and Scene::Draw calls BeginScene
// inside); EndFrame is a no-op false when no frame is begun.
// BeginScene/EndScene (below) are the same frame, exposed under the
// GL3 names for the Scene::Draw hookup; EndScene never presents.
// Called only during foreground scene activation on the rendering owner.
void VulkanBackendPrepareAtmosphericSky(RenderingContext* context, const Sky3DConfig& config);
void VulkanBackendDrawSky3D(RenderingContext* context, const float* invViewProj,
                            const Sky3DConfig& config, float seconds);
enum class GL3ModelPass;
GL3ModelPass VulkanBackendModelPass(RenderingContext* context);
void VulkanBackendSetModelPass(RenderingContext* context, GL3ModelPass pass);
struct VulkanTerrainBlendEdge {
    Texture* texture = nullptr;
    float uvScale = 1.f, uOffset = 0.f, edgeWeight = 0.f;
};
struct VulkanTerrainBlend {
    VulkanTerrainBlendEdge left, right;
    float minX = 0.f, maxX = 0.f, width = 0.f;
};
// Scoped native terrain draw state. nullptr resets it.
void VulkanBackendSetTerrainBlend(RenderingContext*, const VulkanTerrainBlend*);
// Returns previous native terrain draw scope; only Pro Vanilla consumes it.
bool VulkanBackendSetGroundSurfaceShading(RenderingContext* context, bool enabled);
void VulkanBackendSetGltfMaterial(RenderingContext* context, const GltfMaterial* material,
                                  const float* tint);
bool VulkanBackendBeginFrame(RenderingContext* context);
bool VulkanBackendEndFrame(RenderingContext* context);

// Clear-color state, driven by RenderingContext::SetClearColor. The
// default is the Phase 2 clear colour #14100D.
void VulkanBackendSetClearColor(RenderingContext* context, unsigned char r,
                                unsigned char g, unsigned char b,
                                unsigned char a);

// RenderingContext::Clear under Vulkan: a one-shot clear + present
// when no frame is in flight, a no-op when a frame is already begun
// (the pass clears then).
void VulkanBackendClear(RenderingContext* context, bool color, bool depth,
                        bool stencil);

// ---- 2D GUI scope (Phase 3, implemented) --------------------------
void VulkanBackendUseVariant(RenderingContext* context, int variant);
void VulkanBackendUseFFP(RenderingContext* context);
void VulkanBackendBeginGUIDraw(RenderingContext* context, int variant);
void VulkanBackendEndGUIDraw(RenderingContext* context);
bool VulkanBackendHasVariant(RenderingContext* context);
void VulkanBackendRecordAttrib(RenderingContext* context,
                               unsigned int engineIndex, int size,
                               unsigned int type, int stride,
                               const void* data);
void VulkanBackendCommitDraw(RenderingContext* context, int count,
                             const float* proj, const float* mv,
                             unsigned char r, unsigned char g,
                             unsigned char b, unsigned char a, float alpha);
// Uploads a client index buffer to a scratch IBO during a GUI variant
// draw (the DrawElements path); the draw itself is issued by
// VulkanBackendDrawGUIIndexed.
void VulkanBackendUploadGUIIndices(RenderingContext* context, int count,
                                   unsigned int type, const void* indices);
// The FlushPendingDrawState uploads: they cache the pending colour /
// MVP / alpha, which CommitDraw overwrites with its own arguments and
// DrawGUI pushes. A draw with no CommitDraw uses the cached values.
void VulkanBackendUploadColor(RenderingContext* context, unsigned char r,
                              unsigned char g, unsigned char b,
                              unsigned char a);
void VulkanBackendUploadMVP(RenderingContext* context, const float* proj,
                            const float* mv);
void VulkanBackendUploadAlpha(RenderingContext* context, float alpha);
// Issues the GUI draw prepared by CommitDraw: binds the pipeline for
// (variant, topology from `mode`), the ring vertex buffers, the
// texture descriptor set, pushes MVP + colour + alpha and draws
// `count` vertices starting at `first`. `mode` is the GL enum
// (4 TRIANGLES, 5 TRIANGLE_STRIP, 3 LINE_STRIP); anything else is
// skipped.
void VulkanBackendDrawGUI(RenderingContext* context, int mode, int first,
                          int count);
// Indexed GUI draw: the indices were uploaded by UploadGUIIndices.
void VulkanBackendDrawGUIIndexed(RenderingContext* context, int mode,
                                 int count);

// ---- GUI / world render state (Phase 3-4, implemented) ------------
// Render-state caches driven by RenderingContext: the GL calls are
// skipped under Vulkan (no GL context) and the state reaches the
// shaders through the pipeline key (world) or the push constants.
void VulkanBackendBindTexture(RenderingContext* context, Texture* texture);
void VulkanBackendSetViewport(RenderingContext* context, float x, float y,
                              float width, float height);
void VulkanBackendSetScissor(RenderingContext* context, float x, float y,
                             float width, float height);
void VulkanBackendDisableScissor(RenderingContext* context);
void VulkanBackendSetBlendFunc(RenderingContext* context, unsigned int src,
                               unsigned int dst);
void VulkanBackendSetBlendingEnabled(RenderingContext* context,
                                     bool enabled);
void VulkanBackendSetCullFaceEnabled(RenderingContext* context,
                                     bool enabled);
void VulkanBackendSetDepthTestEnabled(RenderingContext* context,
                                      bool enabled);
void VulkanBackendSetDepthWriteEnabled(RenderingContext* context,
                                       bool enabled);

// ---- Texture upload (Phase 4, implemented) ------------------------
// Uploads the final converted + POT-padded pixel buffer for `texture`
// (data in the texture's own format `pixelFormat`, codes 1-8 as in
// Texture::InitWithData). False when no backend is live (the texture
// renders as the white fallback). Drops `texture`'s side-table entry.
namespace BasisTexture { enum class BlockFormat; struct Blocks; }
BasisTexture::BlockFormat VulkanBackendTextureBlockFormat(RenderingContext* context);
bool VulkanBackendUploadTextureBlocks(RenderingContext* context, Texture* texture,
                                      const BasisTexture::Blocks& blocks, const int* sampler);
bool VulkanBackendUploadTexture(RenderingContext* context, Texture* texture,
                                const void* data, int width, int height,
                                int pixelFormat, const int* gltfSampler = nullptr);
bool VulkanBackendUpdateRGBA8(RenderingContext* context, Texture* texture,
                              const void* data, int width, int height);
bool VulkanBackendQueueRGBA8(RenderingContext* context, Texture* texture,
                             const void* data, int width, int height);
bool VulkanBackendHasTexture(RenderingContext* context, Texture* texture);
void VulkanBackendForgetTexture(RenderingContext* context,
                                Texture* texture);

// ---- World / material / lighting state (Phases 4-5, implemented) --
// All setters cache state; the values reach the shaders through the
// LightingUBO built by BindWorldDraw (Phase 4). The shadow fields
// carry the atlas matrix and params once a map exists (Phase 5).
void VulkanBackendSetMaterialAmbient(RenderingContext* context,
                                     const float* rgba);
void VulkanBackendSetMaterialDiffuse(RenderingContext* context,
                                     const float* rgba);
void VulkanBackendSetMaterialAmbientAndDiffuse(RenderingContext* context,
                                              const float* rgba);
void VulkanBackendSetMaterialEmission(RenderingContext* context,
                                      const float* rgba);
void VulkanBackendSetGlobalAmbient(RenderingContext* context,
                                   const float* rgba);
void VulkanBackendSetDirLight(RenderingContext* context, int index,
                              float dirX, float dirY, float dirZ,
                              const float* diffuse, const float* specular);
void VulkanBackendDisableDirLight(RenderingContext* context, int index);
void VulkanBackendSetPointLights(RenderingContext* context, int count,
                                 const float* posRadius4f,
                                 const float* colorIntensity4f,
                                 const VulkanLightSelection* selection = nullptr);
void VulkanBackendSetDarkness(RenderingContext* context, float intensity,
                              const float* rgb);
void VulkanBackendSetFlash(RenderingContext* context, bool active,
                           const float* rgba);
void VulkanBackendSetRescaleNormal(RenderingContext* context, bool enabled);

// ---- World-draw scope (Phase 4, implemented) ----------------------
// BindArrays opens the scope (BeginWorldDraw) after recording the
// bound VAO's descriptors; DrawArrays/DrawElements bind the world
// pipeline + push constants (BindWorldDraw) and issue the draw
// (IssueDraw / IssueDrawIndexed). Draw() closes the scope
// (EndWorldDraw).
void VulkanBackendBeginWorldDraw(RenderingContext* context);
void VulkanBackendEndWorldDraw(RenderingContext* context);
bool VulkanBackendWorldDrawActive(RenderingContext* context);
void VulkanBackendSetWorldAttribs(RenderingContext* context, bool hasNormal,
                                  bool hasColor);
void VulkanBackendBindWorldDraw(RenderingContext* context, const float* proj,
                                const float* mv, bool lightingEnabled,
                                bool texturingEnabled, unsigned char r,
                                unsigned char g, unsigned char b,
                                unsigned char a, float alpha);
// Issues the world draw bound by BindWorldDraw. `mode` must be 4
// (GL_TRIANGLES — every VAO draw in the tree uses it); anything else
// is skipped. IssueDrawIndexed takes the index argument exactly as
// DrawElements received it: a byte offset into the bound IBO when one
// is bound, else a client pointer (uploaded to the ring scratch IBO
// on the fly).
void VulkanBackendIssueDraw(RenderingContext* context, int mode, int first,
                            int count);
void VulkanBackendIssueDrawIndexed(RenderingContext* context, int mode,
                                   int count, unsigned int type,
                                   const void* indices);
// Records the bound VAO's interleaved layout for the next
// BindWorldDraw: `stride` is the shared interleaved stride,
// `colorFormat` a VulkanWorldColorFormat, `offsets[4]` the byte offset
// of each shader location (0 pos, 1 color, 2 uv, 3 normal) within the
// interleaved vertex (0 when the attribute is absent).
void VulkanBackendSetVAODescriptors(RenderingContext* context,
                                    VertexArrayObject* vaoObj, int stride,
                                    int colorFormat, const int* offsets);

// ---- Immediate draws (Phase 6 minimal transport) ------------------
// In-scene direct draws (Sprite, SkyDome, blob shadows, VFX star/
// glow ribbons) record client arrays here and draw them through the
// world pipeline: the attribs are repacked into one interleaved
// stride-32 ring region (position + normal + texcoord, tight color
// region when recorded), because the world pipeline bakes a single
// stride for all four bindings. The bind issues the draw itself, so
// RenderingContext routes immediate DrawArrays/DrawElements here
// instead of the VAO/GUI branches. Multi-draw scopes (MagicExplosion)
// share one recording across draws; single-shot scopes close in
// RenderingContext::DrawArrays/DrawElements, exactly like GL3.
void VulkanBackendBeginImmediateDraw(RenderingContext* context);
void VulkanBackendBeginImmediateDrawMulti(RenderingContext* context);
void VulkanBackendSetContactShadowProcedural(RenderingContext* context, bool enabled);
bool VulkanBackendImmediateDrawActive(RenderingContext* context);
bool VulkanBackendImmediateDrawMulti(RenderingContext* context);
void VulkanBackendRecordImmediateAttrib(RenderingContext* context,
                                        unsigned int engineIndex, int size,
                                        unsigned int type, int stride,
                                        const void* data);
void VulkanBackendBindImmediateDraw(RenderingContext* context,
                                    const float* proj, const float* mv,
                                    bool lightingEnabled,
                                    bool texturingEnabled, unsigned char r,
                                    unsigned char g, unsigned char b,
                                    unsigned char a, float alpha, int mode,
                                    int first, int count);
void VulkanBackendBindImmediateDrawElements(RenderingContext* context,
                                            const float* proj,
                                            const float* mv,
                                            bool lightingEnabled,
                                            bool texturingEnabled,
                                            unsigned char r, unsigned char g,
                                            unsigned char b, unsigned char a,
                                            float alpha, int mode, int count,
                                            unsigned int type,
                                            const void* indices);
void VulkanBackendFinishImmediateDraw(RenderingContext* context);

// ---- VAO side table (Phase 4, implemented) ------------------------
// Mirrors GL3BackendGetVAO/GetClientVBO/GetClientIBO/ForgetVAO: the
// VertexArrayObject layout is pinned (sizeof 72), so Vulkan buffer
// objects live in a side table keyed by VertexArrayObject*, exactly
// like the GL3 VAO table. GetVAO returns 1 when the side-table entry
// exists (created on demand) for `activeIdx`, 0 when there is no
// backend. GetClientVBO/IBO return 1 when a buffer is bound for the
// draw: the device buffer when CreateBufferObjects uploaded one, else
// a ring upload of the client data (re-uploaded every bind, GL3
// parity — client data can change every frame). UploadVAOBuffers is
// the CreateBufferObjects hook (device-local VBO + IBO via staging);
// UpdateVAOBuffer is the UpdateVertexBufferObjectData/SubData hook
// (ring-staged into the frame's command buffer when a frame is begun,
// one-shot otherwise).
unsigned int VulkanBackendGetVAO(RenderingContext* context,
                                 VertexArrayObject* vaoObj, int activeIdx);
unsigned int VulkanBackendGetClientVBO(RenderingContext* context,
                                       VertexArrayObject* vaoObj,
                                       const void* data, int size);
unsigned int VulkanBackendGetClientIBO(RenderingContext* context,
                                       VertexArrayObject* vaoObj,
                                       const void* data, int size);
void VulkanBackendForgetVAO(RenderingContext* context,
                            VertexArrayObject* vaoObj);
// True when the VAO side table holds a device IBO for `vaoObj`
// (CreateBufferObjects uploaded one). VertexArrayObject::Draw uses
// this under Vulkan to take the indexed path when the client index
// data was freed (DeleteClientSideBuffers) and m_ibo stayed 0 (no GL
// names exist under Vulkan, so the ES1 `m_ibo != 0` test never fires
// there); without it every indexed mesh fell through to DrawArrays
// with the index count as the vertex count.
bool VulkanBackendVAOHasDeviceIBO(RenderingContext* context,
                                  VertexArrayObject* vaoObj);
bool VulkanBackendUploadVAOBuffers(RenderingContext* context,
                                   VertexArrayObject* vaoObj,
                                   const void* vertexData, int vertexSize,
                                   const void* indexData, int indexSize,
                                   unsigned int indexType,
                                   bool doubleBuffered);
void VulkanBackendUpdateVAOBuffer(RenderingContext* context,
                                  VertexArrayObject* vaoObj,
                                  const void* data, int size, int offset,
                                  int activeIdx);

// ---- Biome / scene / shadow (Phases 4-5, implemented) --
void VulkanBackendSetBiome(RenderingContext* context, int biomeId);
void VulkanBackendSetLightingEnvironment(RenderingContext* context, Render::LightingEnvironment environment);
int VulkanBackendGetBiome(RenderingContext* context);
void VulkanBackendSetCameraViewMatrix(RenderingContext* context,
                                      const float* viewMatrix16f);
// BeginScene/EndScene: BeginScene begins the frame (idempotent —
// true when a frame is already begun) and marks the scene active;
// EndScene only clears the flag. Presentation happens at the loop's
// EndFrame, never here.
void VulkanBackendBeginScene(RenderingContext* context, int width = 0,
                             int height = 0);
void VulkanBackendEndScene(RenderingContext* context);
bool VulkanBackendSceneActive(RenderingContext* context);
// Optional render-thread-only paired view group, with at most two synchronous
// Scene::Draw calls into separate, non-overlapping viewports. This is an
// additive native C ABI; the engine owns the Vulkan render passes. Begin
// may decline if a GUI/post/thumbnail pass already owns the frame. End
// composites both worlds once, then replays each pane's native overlays
// at display resolution. No engine class layout is changed.
#if defined(_WIN32)
#define CAVER_MULTIVIEW_API __declspec(dllexport)
#else
#define CAVER_MULTIVIEW_API __attribute__((visibility("default")))
#endif
extern "C" CAVER_MULTIVIEW_API int recaver_vulkan_begin_multiview_v1(void* context);
extern "C" CAVER_MULTIVIEW_API void recaver_vulkan_end_multiview_v1(void* context);
#undef CAVER_MULTIVIEW_API
using VulkanDeferredSceneOverlay = void(*)(void*,RenderingContext*,const Matrix4&,Camera*,bool);
bool VulkanBackendDeferSceneOverlay(RenderingContext*,void* owner,const Matrix4&,const Camera&,
                                    bool worldBlackout,VulkanDeferredSceneOverlay);

void VulkanBackendBeginShadowPass(RenderingContext* context, float dirX,
                                  float dirY, float dirZ, float minX,
                                  float minY, float maxX, float maxY);
bool VulkanBackendShadowTileBounds(RenderingContext* context, Rectangle& bounds);
void VulkanBackendAdvanceShadowTile(RenderingContext* context);
bool VulkanBackendDrawContacts(RenderingContext* context);
void VulkanBackendEndShadowPass(RenderingContext* context);
// True while the shadow depth pass is open (BeginShadowPass began
// it); Scene::Draw skips the occluder draw when false (shadows off,
// atlas unavailable, or no frame in flight).
bool VulkanBackendShadowPassActive(RenderingContext* context);
bool VulkanBackendHasShaderShadows(RenderingContext* context);

// ---- Screenshot (Phase 4, implemented) ----------------------------
// BeginScreenshot ends the render pass and records the swapchain
// image copy (call while a frame is begun, after all draws, before
// EndFrame); EndScreenshot waits the frame fence and writes the PPM
// (call after EndFrame). False when no frame/screenshot is pending.
bool VulkanBackendBeginScreenshot(RenderingContext* context);
bool VulkanBackendEndScreenshot(RenderingContext* context,
                                const char* path);

// ---- Thumbnail / offscreen (Phase 8) ------------------------------
// Offscreen preview scope (the GL3 thumbnailFBO twin). Begin suspends
// the frame's main/display pass and opens a 1x RGBA8 + depth offscreen
// pass in the same command buffer; End closes it and resumes the main
// pass (LOAD). No swapchain image is touched, so the main frame can
// never be left in an invalid layout; world/GUI draws are refused while
// the scope is open (their pipelines target the MSAA pass). No frame in
// flight makes Begin a logged no-op. Safe to call in pairs; a missing
// End is closed by EndFrame.
void VulkanBackendBeginThumbnail(RenderingContext* context, int width = 256,
                                 int height = 256);
void VulkanBackendEndThumbnail(RenderingContext* context);
bool VulkanBackendThumbnailActive(RenderingContext* context);
bool VulkanBackendBeginPortrait(RenderingContext* context);
bool VulkanBackendPortraitReady(RenderingContext* context);
bool VulkanBackendBindPortraitTexture(RenderingContext* context,float* u,float* v);
void VulkanBackendSetEditorLighting(RenderingContext* context, int mode, float focusDistance);
int VulkanBackendEditorLighting(RenderingContext* context);
void VulkanBackendSetPreviewMode(RenderingContext* context, bool enabled);
void VulkanBackendGetSwapchainSize(RenderingContext* context, int* outW,
                                   int* outH);
void VulkanBackendGetThumbnailUVRect(RenderingContext* context, float* outUMax,
                                     float* outVMax);
// Always 0: Vulkan has no GL texture names. The offscreen target's
// colour view is exposed by VulkanBackendGetThumbnailView, declared in
// VulkanThumbnail.h (this header stays free of Vulkan types).
unsigned int VulkanBackendGetThumbnailTexture(RenderingContext* context);
// Binds the offscreen preview instead of a Texture for the committed GUI
// draws that follow: the thumbnail target is not a Texture (Vulkan has no
// GL names and Texture owns its own image), so the GUI samples it through
// a dedicated descriptor set. Every BindTexture clears it. False when no
// target exists yet.
bool VulkanBackendBindThumbnailTexture(RenderingContext* context);
void VulkanBackendDrawTexturedRect(RenderingContext* context,
                                   const Rectangle& rect,
                                   unsigned int textureId);

// ---- Post-process / profile globals (Phase 7) --------------------
// The Vulkan post chain (VulkanPostProcess) runs lazily inside the
// backend (prefilter -> 6-level bloom -> filmic composite -> FXAA
// display pass); these return the inert defaults until then.
#ifdef CAVER_DESKTOP
const char* VulkanPerformanceLabel(int index);
bool VulkanCyclePerformance(int index);
#endif
VulkanOverrides VulkanGetOverrides();
bool VulkanSetOverrides(const VulkanOverrides& settings);
const char* VulkanOptionValue(int index);
bool VulkanCycleOption(int index);
bool VulkanGetShadowsEnabled();
void VulkanSetShadowsEnabled(bool enabled);

enum VulkanShaderProfile {
    VulkanShaderProfile_Remastered = 0,
    VulkanShaderProfile_Vanilla = 1
};
enum class VulkanQualityMode { Auto, Performance, Balanced, High, ProVanilla };
VulkanQualityMode VulkanGetQualityMode();
const char* VulkanQualityModeName(VulkanQualityMode mode);
bool VulkanQualityModeLocked();
bool VulkanQualityModeNeedsRestart();
// True when a new render session is needed to rebuild the render passes.
bool VulkanCycleQualityMode();
bool VulkanCycleQualityMode(bool allowProfileChange);
bool VulkanSetQualityMode(VulkanQualityMode mode);

VulkanShaderProfile VulkanGetShaderProfile();
void VulkanSetShaderProfile(VulkanShaderProfile profile);

} // namespace Caver

#endif // CAVER_VULKAN

#endif // CAVER_RENDER_VULKANBACKEND_H
