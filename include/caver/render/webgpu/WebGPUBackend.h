// WebGPU backend public interface (Phase 1 Rewrite).
// Credit: Quantum Creeper / Aevora Labs.
//
// Mirrors the non-intrusive side-table design of GL3Backend.h and
// VulkanBackend.h: backend state lives in a map keyed by RenderingContext*
// (WebGPUBackend.cpp), so the golden RenderingContext layout (sizeof 0x128)
// never changes.
//
// BindGroup layout (matches Vulkan's Set 0/1/2 + dynamic push UBO):
//   Group 0 = material texture + sampler
//   Group 1 = shadow atlas depth texture + comparison sampler
//   Group 2 = LightingUBO (dynamic uniform buffer)
//   Group 3 = DrawPushUBO (dynamic uniform buffer replacing push constants)
#ifndef CAVER_RENDER_WEBGPUBACKEND_H
#define CAVER_RENDER_WEBGPUBACKEND_H

#ifdef CAVER_WEBGPU

#include "../../core/Rectangle.h"
#include "WebGPUPipelines.h"
#include "WebGPUSurface.h"
#include <webgpu/webgpu.h>
#include <cstdint>

namespace Caver {

namespace Render { enum class LightingEnvironment; }

struct Sky3DConfig;
struct GltfMaterial;
#if defined(__EMSCRIPTEN__) // Caver browser port
enum class GL3ModelPass;
#else // Caver browser port
enum GL3ModelPass;
#endif // Caver browser port

class RenderingContext;
class Texture;
class VertexArrayObject;

// ---- Lifecycle & Surface -------------------------------------------------

bool WebGPUIsWebGPUContext(RenderingContext* context);
bool WebGPUBackendIsProVanilla(RenderingContext* context);
int WebGPUProVanillaMSAASamples();

// Initializes WebGPU backend using a caller-provided WGPUDevice/WGPUQueue
// (preferred on WASM where device creation is async) or native surface handle.
bool WebGPUBackendInit(RenderingContext* context,
                       WGPUInstance instance,
                       WGPUAdapter adapter,
                       WGPUDevice device,
                       WGPUQueue queue,
                       WGPUSurface surface,
                       uint32_t width,
                       uint32_t height);

void WebGPUBackendWaitIdle(RenderingContext* context);
void WebGPUBackendShutdown(RenderingContext* context);
void WebGPUBackendSuspendSurface(RenderingContext* context);
bool WebGPUBackendIsActive(RenderingContext* context);
bool WebGPUBackendSetSurface(RenderingContext* context, WGPUSurface surface,
                             uint32_t width, uint32_t height);
bool WebGPUBackendResize(RenderingContext* context, uint32_t width, uint32_t height);

// ---- Frame & Clear -------------------------------------------------------

bool WebGPUBackendBeginFrame(RenderingContext* context);
bool WebGPUBackendEndFrame(RenderingContext* context);
void WebGPUBackendSetClearColor(RenderingContext* context,
                                unsigned char r, unsigned char g,
                                unsigned char b, unsigned char a);
void WebGPUBackendClear(RenderingContext* context, bool color, bool depth, bool stencil);

// ---- Sky3D & Material Pass -----------------------------------------------

void WebGPUBackendDrawSky3D(RenderingContext* context, const float* invViewProj,
                            const Sky3DConfig& config);
void WebGPUBackendSetModelPass(RenderingContext* context, GL3ModelPass pass);
void WebGPUBackendSetGltfMaterial(RenderingContext* context,
                                   const GltfMaterial* material, float alpha);

// ---- GUI Draw Transport --------------------------------------------------

void WebGPUBackendUseVariant(RenderingContext* context, int variant);
void WebGPUBackendUseFFP(RenderingContext* context);
void WebGPUBackendBeginGUIDraw(RenderingContext* context, int variant);
void WebGPUBackendEndGUIDraw(RenderingContext* context);
bool WebGPUBackendHasVariant(RenderingContext* context);
void WebGPUBackendRecordAttrib(RenderingContext* context, int index, int size,
                               int type, bool normalized, int stride,
                               const void* ptr);
void WebGPUBackendCommitDraw(RenderingContext* context, int count, int first);
void WebGPUBackendUploadGUIIndices(RenderingContext* context, int count,
                                   int type, const void* indices);
void WebGPUBackendUploadColor(RenderingContext* context, unsigned char r,
                              unsigned char g, unsigned char b, unsigned char a);
void WebGPUBackendUploadMVP(RenderingContext* context, const float* proj,
                            const float* modelView);
void WebGPUBackendUploadAlpha(RenderingContext* context, float alpha);
void WebGPUBackendDrawGUI(RenderingContext* context, int mode, int first, int count);
void WebGPUBackendDrawGUIIndexed(RenderingContext* context, int mode, int count,
                                 int type, const void* indices);

// ---- Render State --------------------------------------------------------

void WebGPUBackendBindTexture(RenderingContext* context, Texture* texture);
void WebGPUBackendSetViewport(RenderingContext* context,
                              float x, float y, float width, float height);
void WebGPUBackendSetScissor(RenderingContext* context,
                             float x, float y, float width, float height);
void WebGPUBackendDisableScissor(RenderingContext* context);
void WebGPUBackendSetBlendFunc(RenderingContext* context, unsigned int src, unsigned int dst);
void WebGPUBackendSetBlendingEnabled(RenderingContext* context, bool enabled);
void WebGPUBackendSetCullFaceEnabled(RenderingContext* context, bool enabled);
void WebGPUBackendSetDepthTestEnabled(RenderingContext* context, bool enabled);
void WebGPUBackendSetDepthWriteEnabled(RenderingContext* context, bool enabled);

// ---- Textures (wired in Phase 2 WebGPUTexture) ---------------------------

bool WebGPUBackendUploadTextureBlocks(RenderingContext* context, Texture* texture,
                                      int width, int height, int format,
                                      int mipLevels, const void* data, int size);
bool WebGPUBackendUploadTexture(RenderingContext* context, Texture* texture,
                                int width, int height, int format,
                                const void* rgba8Data, int dataSize);
bool WebGPUBackendUpdateRGBA8(RenderingContext* context, Texture* texture,
                              int width, int height, const void* rgba8Data);
bool WebGPUBackendHasTexture(RenderingContext* context, Texture* texture);
void WebGPUBackendForgetTexture(RenderingContext* context, Texture* texture);

// ---- Lighting & Material State -------------------------------------------

void WebGPUBackendSetMaterialAmbient(RenderingContext* context, const float* rgba);
void WebGPUBackendSetMaterialDiffuse(RenderingContext* context, const float* rgba);
void WebGPUBackendSetMaterialAmbientAndDiffuse(RenderingContext* context, const float* rgba);
void WebGPUBackendSetMaterialEmission(RenderingContext* context, const float* rgba);
void WebGPUBackendSetGlobalAmbient(RenderingContext* context, const float* rgba);
void WebGPUBackendSetDirLight(RenderingContext* context, int index,
                              const float* dir, const float* diffuse,
                              const float* specular);
void WebGPUBackendDisableDirLight(RenderingContext* context, int index);
void WebGPUBackendSetPointLights(RenderingContext* context, int count,
                                 const float* posRadius, const float* colors);
void WebGPUBackendSetDarkness(RenderingContext* context, float intensity,
                              const float* color);
void WebGPUBackendSetFlash(RenderingContext* context, bool active,
                           const float* rgba);
void WebGPUBackendSetRescaleNormal(RenderingContext* context, bool enabled);

// ---- World Draw, Immediate Draw & VAO Cache ------------------------------

void WebGPUBackendBeginWorldDraw(RenderingContext* context);
void WebGPUBackendEndWorldDraw(RenderingContext* context);
bool WebGPUBackendWorldDrawActive(RenderingContext* context);
void WebGPUBackendSetWorldAttribs(RenderingContext* context, bool hasNormal,
                                  bool hasTexCoord, bool hasColor);
void WebGPUBackendBindWorldDraw(RenderingContext* context, const float* proj,
                                const float* modelView);
void WebGPUBackendIssueDraw(RenderingContext* context, int mode, int first, int count);
void WebGPUBackendIssueDrawIndexed(RenderingContext* context, int mode, int count,
                                   int type, const void* indices);
void WebGPUBackendSetVAODescriptors(RenderingContext* context,
                                    VertexArrayObject* vao);

void WebGPUBackendBeginImmediateDraw(RenderingContext* context);
void WebGPUBackendBeginImmediateDrawMulti(RenderingContext* context);
bool WebGPUBackendImmediateDrawActive(RenderingContext* context);
bool WebGPUBackendImmediateDrawMulti(RenderingContext* context);
void WebGPUBackendRecordImmediateAttrib(RenderingContext* context, int index,
                                        int size, int type, bool normalized,
                                        int stride, const void* ptr);
void WebGPUBackendBindImmediateDraw(RenderingContext* context, const float* proj,
                                    const float* modelView);
void WebGPUBackendBindImmediateDrawElements(RenderingContext* context,
                                            const float* proj,
                                            const float* modelView);
void WebGPUBackendFinishImmediateDraw(RenderingContext* context);

void WebGPUBackendForgetVAO(RenderingContext* context, VertexArrayObject* vao);
bool WebGPUBackendUploadVAOBuffers(RenderingContext* context,
                                   VertexArrayObject* vao,
                                   const void* vertexData, int vertexBytes,
                                   const void* indexData, int indexBytes);

// ---- Scene, Shadow, Post, Thumbnail & Quality ----------------------------

void WebGPUBackendSetBiome(RenderingContext* context, int biomeId);
void WebGPUBackendSetLightingEnvironment(RenderingContext* context,
                                         Render::LightingEnvironment environment);
int WebGPUBackendGetBiome(RenderingContext* context);
void WebGPUBackendSetCameraViewMatrix(RenderingContext* context, const float* view16);

void WebGPUBackendBeginScene(RenderingContext* context, int width = 0, int height = 0);
void WebGPUBackendEndScene(RenderingContext* context);
bool WebGPUBackendSceneActive(RenderingContext* context);

void WebGPUBackendBeginShadowPass(RenderingContext* context,
                                  float dirX, float dirY, float dirZ,
                                  const float* lightVP16);
void WebGPUBackendEndShadowPass(RenderingContext* context);
bool WebGPUBackendShadowPassActive(RenderingContext* context);
bool WebGPUBackendHasShaderShadows(RenderingContext* context);

void WebGPUBackendBeginThumbnail(RenderingContext* context,
                                 int width = 256, int height = 256);
void WebGPUBackendEndThumbnail(RenderingContext* context);
bool WebGPUBackendThumbnailActive(RenderingContext* context);
void WebGPUBackendSetPreviewMode(RenderingContext* context, bool enabled);
void WebGPUBackendGetSwapchainSize(RenderingContext* context, int* outW, int* outH);

enum class WebGPUQualityMode { Auto, Performance, Balanced, High, ProVanilla };
WebGPUQualityMode WebGPUGetQualityMode();
const char* WebGPUQualityModeName(WebGPUQualityMode mode);

} // namespace Caver

#endif // CAVER_WEBGPU
#endif // CAVER_RENDER_WEBGPUBACKEND_H
