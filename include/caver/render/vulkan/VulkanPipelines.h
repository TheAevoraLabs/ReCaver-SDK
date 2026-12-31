// Vulkan pipelines, descriptor sets and the LightingUBO
// (CaverVulkan Phases 3-4). Credit: Quantum Creeper / Aevora Labs.
//
// Descriptor layout (decided; the docs contradict themselves — this
// is the fork's single layout, matching VULKAN_CODE_SNIPPETS.md
// section 6):
//   Set 0 = material texture (binding 0, combined image sampler)
//   Set 1 = shadow map (binding 0 sampler2DShadow, binding 1 raw depth)
//   Set 2 = LightingUBO (binding 0, DYNAMIC uniform buffer,
//          vertex+fragment; one slot per world draw, see
//          kVulkanUboSlotsPerFrame)
// Push constants: GUI 84 bytes (MVP + color + alpha, vertex+fragment);
// world 128 bytes (MVP + modelView, vertex only, Snippets section 5).
// The render pass is owned by the swapchain (MSAA HDR RGBA16F +
// depth + resolve to the swapchain image); pipelines are created
// against it after swapchain init. World pipelines are created
// lazily per (profile, color format) — the mesh color attribute can
// be float or ubyte, and the vertex input format is baked into the
// pipeline.
#ifndef CAVER_RENDER_VULKANPIPELINES_H
#define CAVER_RENDER_VULKANPIPELINES_H

#ifdef CAVER_VULKAN

#include "VulkanPlatform.h"
#include <vulkan/vulkan.h>
#include <vk_mem_alloc.h>
#include <cstddef>
#include <map>

namespace Caver {

enum VulkanWorldProfile {
    VulkanWorldProfileHigh,
    VulkanWorldProfileVanilla,
    VulkanWorldProfileBalanced,
    VulkanWorldProfilePerformance
};

struct VulkanDevice;

// ---- LightingUBO (C++ mirror of spirv/lighting_ubo.glsl) ----------
// Field order, types and offsets MUST match the GLSL block exactly.
// dirLightDir is vec3 in GLSL (std140 stride 16); the C++ side keeps
// a float[4] per light and leaves .w unused.
struct VulkanLightingUBO {
    float invViewMatrix[16];
    float lightVPMatrix[16];
    float matAmbient[4];
    float matDiffuse[4];
    float matEmission[4];
    float matSpecular[4];
    float globalAmbient[4];
    float flashColor[4];
    float darknessColor[4];
    float shadowParams[4];
    float color[4];
    float windParams[4];
    float surface[4];
    float gltfAlpha[4];
    float gltfBase[4];
    float gltfEmission[4];
    float gltfSpecular[4];
    float gltfMapScaleSpecGain[4];
    float keyLightDir[4];
    float keyLightColor[4];
    float editorObject[4];
    float normalBasis[3][4];
    float dirLightDir[8][4];
    float dirLightDiffuse[8][4];
    float dirLightSpecular[8][4];
    float pointLightPosRadius[16][4];
    float pointLightColor[16][4];
    float shininess;
    float darknessIntensity;
    float alpha;
    float time;
    int dirLightCount;
    int pointLightCount;
    int lightingEnabled;
    int texturingEnabled;
    int useVertexColor;
    int flashActive;
    int shadowEnabled;
    int isShadowPass;
    int rescaleNormal;
    int hasNormal;
    int biomeId;
    int is3DCamera;
    int environment;
    int gltfMapMask;
    int alphaTestEnabled;
    int previewMode;
    int editorUnlit;
    float editorFocusDistance;
    int contactShadowProcedural;
    int glowCount;
    float localProjection[2][16];
    float shadowStyle[4]; // tier, sun strength, first and second light indices
    float glowPosition[4][4];
    float glowColor[4][4];
};

static_assert(sizeof(VulkanLightingUBO) == 1744,
              "VulkanLightingUBO must be 1744 bytes (109 vec4 slots)");
static_assert(offsetof(VulkanLightingUBO, localProjection) == 1472, "local shadow matrices");
static_assert(offsetof(VulkanLightingUBO, shadowStyle) == 1600, "shadow style");
static_assert(offsetof(VulkanLightingUBO, glowCount) == 1468, "effect count");
static_assert(offsetof(VulkanLightingUBO, glowPosition) == 1616, "effect positions");
static_assert(offsetof(VulkanLightingUBO, glowColor) == 1680, "effect colors");
static_assert(offsetof(VulkanLightingUBO, matDiffuse) == 144,
              "matDiffuse offset");
static_assert(offsetof(VulkanLightingUBO, normalBasis) == 432,
              "normalBasis offset");
static_assert(offsetof(VulkanLightingUBO, dirLightDir) == 480,
              "dirLightDir offset");
static_assert(offsetof(VulkanLightingUBO, pointLightColor) == 1120,
              "pointLightColor offset");
static_assert(offsetof(VulkanLightingUBO, shininess) == 1376,
              "shininess offset");
static_assert(offsetof(VulkanLightingUBO, dirLightCount) == 1392,
              "dirLightCount offset");
static_assert(offsetof(VulkanLightingUBO, lightingEnabled) == 1400,
              "lightingEnabled offset");
static_assert(offsetof(VulkanLightingUBO, environment) == 1440,
              "environment offset");
static_assert(offsetof(VulkanLightingUBO, editorUnlit) == 1456,
              "editorUnlit offset");

// LightingUBO storage: the GPU reads submitted uniform buffers later,
// not at vkCmdBindDescriptorSets. Every recorded draw owns its slot until
// that frame slot's fence completes. The historical 4096-slot allocation
// is the first page; overflow uses bounded, immutable descriptor/buffer
// pairs rather than overwriting recorded slots or changing their descriptor.
const int kVulkanUboSlotsPerFrame = 4096;

struct VulkanLightingBinding {
    VkDescriptorSet set = VK_NULL_HANDLE;
    uint32_t dynamicOffset = 0;
};

// World pipeline colour-attribute formats (vertex input location 1).
enum VulkanWorldColorFormat {
    VulkanWorldColorNone = 0,   // no color attribute; dummy white bound
    VulkanWorldColorFloat4 = 1, // vec4 float
    VulkanWorldColorFloat3 = 2, // vec3 float
    VulkanWorldColorUbyte4 = 3, // vec4 ubyte, normalized
    VulkanWorldColorUbyte3 = 4  // vec3 ubyte, normalized
};

struct VulkanPipelines {
    bool initialized;
    VkDescriptorSetLayout setLayoutTexture; // set 0
    VkDescriptorSetLayout setLayoutShadow;  // set 1
    VkDescriptorSetLayout setLayoutUbo;     // set 2
    VkDescriptorSetLayout setLayoutGltf;    // set 3 (4 PBR maps)
    VkPipelineLayout guiLayout;
    VkPipelineLayout worldLayout;
    VkPipelineLayout skyLayout = VK_NULL_HANDLE;
    VkPipeline skyPipelines[4] = {};
    // GUI pipelines: [variant 0/1/2][topology 0 = strip, 1 = list,
    // 2 = line strip]. The variant is fixed at CommitDraw time but
    // the topology only arrives with the DrawArrays/DrawElements
    // mode, so all three are kept (DrawRect outlines use LINE_STRIP).
    VkPipeline guiPipelines[4][3];
    // Phase 7 display variants: the same GUI shaders, created against
    // the post display pass (1x samples, swapchain format) so the GUI
    // can draw after the final post quad. Only created when the post
    // module supplies a display pass; null when post is off.
    VkPipeline guiDisplayPipelines[4][3];
    // Phase 8 thumbnail variants: the same GUI shaders against the
    // offscreen thumbnail pass (1x, R8G8B8A8 + depth). Built lazily by
    // VulkanPipelinesSetThumbnailPass, because the target (and therefore
    // its render pass) only exists once the first preview scope opens.
    VkPipeline guiThumbnailPipelines[4][3];
    // World pipelines are created lazily and cached; the key packs
    // profile, colour format, interleaved stride, cull, depth-write
    // and blend (Vulkan 1.0 bakes all of these into the pipeline;
    // the device has no extended dynamic state). Built by
    // VulkanWorldPipelineKey().
    std::map<int, VkPipeline> worldPipelines;
    // The same cache for pipelines baked against the thumbnail pass.
    std::map<int, VkPipeline> worldThumbnailPipelines;
    VkDescriptorPool descriptorPool;
    VkDescriptorPool materialPool = VK_NULL_HANDLE;
    VkSampler linearSampler;        // textures: repeat, linear
    VkSampler shadowCompareSampler; // set 1 binding 0
    VkSampler shadowRawSampler;     // set 1 binding 1
    // Dummy resources: 1x1 white texture (GUI variants without a
    // texture + unbound world textures) and 1x1 depth 1.0 (shadow set
    // until Phase 5 provides the atlas).
    VkImage whiteImage;
    VmaAllocation whiteAlloc;
    VkImageView whiteView;
    VkDescriptorSet whiteSet;
    VkDescriptorSet dummyGltfSet;
    VkImage dummyDepthImage;
    VmaAllocation dummyDepthAlloc;
    VkImageView dummyDepthView;
    VkDescriptorSet shadowSet;
    // Phase 5 sampling set: the atlas view under the compare + raw
    // samplers. VK_NULL_HANDLE until the shadow atlas is created
    // (VulkanShadowAtlasInit allocates + updates it); the dummy set
    // above stays bound while the atlas is being rendered to.
    VkDescriptorSet atlasShadowSet;
    // Historical first page per frame (layout retained for the SDK).
    // Overflow pages live in the private renderer side table. Slots and
    // descriptors are never recycled until that frame's fence completes.
    // The cursor is reset by VulkanPipelinesBeginFrame.
    VkBuffer uboBuffers[2];
    VmaAllocation uboAllocs[2];
    unsigned char* uboMapped[2];
    VkDescriptorSet uboSets[2];
    VkDeviceSize uboSlotSize;
    int uboSlotCount;
    int uboSlotNext[2];
    // SwiftShader quirk (lane 2, 2026-11-05): on SwiftShader the GPU
    // reads the PREVIOUS draw's UBO slot (one slot behind the bound
    // dynamic offset) once any draw precedes it in the frame; the
    // dynamic-offset pattern itself is spec-correct (a minimal replica
    // with the engine's real shaders reads the right slot), so this
    // compensation is applied only on SwiftShader (set in
    // VulkanPipelinesInit from the device name). Real drivers bind
    // the exact slot. Re-verify on a real Android device (A36/Adreno);
    // if the device renders the sky correctly without the shift, the
    // quirk is SwiftShader-only and this stays scoped; if the device
    // also lags, the root cause is engine-side and this must be
    // replaced by a real fix.
    bool uboDynamicOffsetShiftOneSlot;
    VkRenderPass renderPass; // borrowed from the swapchain
    VkSampleCountFlagBits msaaSamples;
    // Borrowed from the thumbnail target; VK_NULL_HANDLE until the first
    // thumbnail scope builds the thumbnail pipeline sets.
    VkRenderPass thumbnailPass;

    // PRISM opt-in blend pipelines. Fixed pass x blend x shader x
    // topology bounds; created on first use, retained until pass lifetime ends.
    VkPipeline guiMaterialPipelines[3][3][4][3] = {};
    bool guiMaterialPipelineFailed[3][3][4][3] = {};
    VkRenderPass guiMaterialDisplayPass = VK_NULL_HANDLE;
    VulkanPipelines();
};

// Creates the descriptor layouts, samplers, dummy images, UBO
// buffers and the GUI pipelines against `renderPass`. World pipelines
// are created lazily by VulkanPipelinesWorld. When `displayPass` is
// non-null (Phase 7, post on) a second set of GUI pipelines is
// created against it at 1x samples for the post display pass. False
// on any failure (the backend must fall back to ES1 loudly).
bool VulkanPipelinesInit(VulkanPipelines* pipelines,
                         VulkanDevice* device, VkRenderPass renderPass,
                         VkSampleCountFlagBits msaaSamples,
                         VkRenderPass displayPass);
void VulkanPipelinesDestroy(VulkanPipelines* pipelines,
                            VulkanDevice* device);

// GUI pipeline for variant 0/1/2 and topology (0 = TRIANGLE_STRIP,
// 1 = TRIANGLE_LIST, 2 = LINE_STRIP). Null when not initialized.
// Create only the selected atmospheric variant; failures are remembered
// by this compatible pipeline set until it is rebuilt.
VkPipeline VulkanPipelinesAtmosphericSky(VulkanPipelines* pipelines,
                                         VulkanDevice* device, int variant, unsigned& failedVariants);

VkPipeline VulkanPipelinesGui(VulkanPipelines* pipelines, int variant,
                              int topology);

// PRISM uses associated shader output for all explicit material modes.
// Soft shares the standard source-over blend state; only the fragment output differs.
enum class VulkanGuiPass : unsigned { Main, Display, Thumbnail };
enum class VulkanGuiBlend : unsigned { Standard, Additive, Opaque };
VkPipeline VulkanPipelinesGuiMaterial(VulkanPipelines* pipelines,
                                      VulkanDevice* device,
                                      VulkanGuiPass pass, VulkanGuiBlend blend,
                                      int variant, int topology);

// Phase 7: the display-pass twin of VulkanPipelinesGui (same variant
// / topology, 1x samples, swapchain format). Null when post is off.
VkPipeline VulkanPipelinesGuiDisplay(VulkanPipelines* pipelines,
                                     int variant, int topology);

// Phase 8: builds the GUI set against the offscreen thumbnail render
// pass and remembers it, so world thumbnail pipelines can be created
// lazily. Idempotent for an unchanged pass; a new pass drops every
// pipeline baked against the previous one (the target reallocates its
// pass when the requested size changes). False when the set cannot be
// built (the caller then skips the scope).
bool VulkanPipelinesSetThumbnailPass(VulkanPipelines* pipelines,
                                     VulkanDevice* device,
                                     VkRenderPass thumbnailPass);

// Phase 8: the thumbnail-pass twin of VulkanPipelinesGui. Null until
// VulkanPipelinesSetThumbnailPass succeeded.
VkPipeline VulkanPipelinesGuiThumbnail(VulkanPipelines* pipelines,
                                       int variant, int topology);

// World pipeline for `profile` (0 remastered, 1 vanilla), the
// colour-attribute format, the interleaved vertex stride, and the
// cull / depth-write / blend state. Created lazily and cached; null
// on creation failure (the caller must skip the draw). The stride is
// part of the key because Vulkan 1.0 bakes the binding stride into
// the pipeline and the engine's meshes interleave with different
// strides (16/32/48...); the distinct set is tiny.
// `topology` (Phase 6): 0 = TRIANGLE_LIST (every VAO draw), 1 =
// TRIANGLE_STRIP (WeaponTrail ribbons), 2 = LINE_STRIP (ShapeComponent
// outlines), 3 = LINES (SceneGridLayer, SkeletonInstance bone lines).
// `blendMode` (Phase 6): 0 = opaque, 1 = alpha (SRC_ALPHA,
// ONE_MINUS_SRC_ALPHA — the engine's default blend func), 2 =
// additive (SRC_ALPHA, ONE — VFX glow). The blend factors are baked
// into the pipeline, so they are part of the key.
VkPipeline VulkanPipelinesWorld(VulkanPipelines* pipelines,
                                VulkanDevice* device, int profile,
                                int colorFormat, int stride,
                                bool cullEnabled, bool depthWriteEnabled,
                                bool blendEnabled, int topology,
                                int blendMode, bool depthTestEnabled);

// Phase 8: the thumbnail-pass twin of VulkanPipelinesWorld (same key and
// state, VK_SAMPLE_COUNT_1_BIT, thumbnail render pass, separate cache).
// Null until VulkanPipelinesSetThumbnailPass succeeded.
VkPipeline VulkanPipelinesWorldThumbnail(VulkanPipelines* pipelines,
                                         VulkanDevice* device, int profile,
                                         int colorFormat, int stride,
                                         bool cullEnabled,
                                         bool depthWriteEnabled,
                                         bool blendEnabled, int topology,
                                         int blendMode, bool depthTestEnabled);

// Reset this frame slot only after its previous fence has completed and
// its command buffer has been reset (VulkanBackendBeginFrame).
void VulkanPipelinesBeginFrame(VulkanPipelines* pipelines,
                               int frameIndex);

// Copies one immutable draw value into host-coherent frame storage. The
// returned descriptor and already-compensated dynamic offset must be
// bound together. False means no slot was reserved: skip the draw.
bool VulkanPipelinesAllocateLightingUBO(
    VulkanPipelines* pipelines, VulkanDevice* device, int frameIndex,
    const VulkanLightingUBO* ubo, VulkanLightingBinding* binding);

// Historical base-page symbol retained for existing callers which bind
// uboSets[frameIndex] themselves. Returns the original, unshifted base
// offset; VK_WHOLE_SIZE means no capacity. Use the binding API above for
// overflow pages. Never bind the failure sentinel.
VkDeviceSize VulkanPipelinesUpdateLightingUBO(
    VulkanPipelines* pipelines, int frameIndex,
    const VulkanLightingUBO* ubo);

} // namespace Caver

#endif // CAVER_VULKAN

#endif // CAVER_RENDER_VULKANPIPELINES_H
