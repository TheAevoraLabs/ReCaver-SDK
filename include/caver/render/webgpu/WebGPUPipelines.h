// WebGPU pipelines, bind group layouts, dynamic push-UBO, and LightingUBO.
// Credit: Quantum Creeper / Aevora Labs.
//
// Replaces VulkanPipelines.h/.cpp (~1,597 LOC).
// BindGroup layout (matches Vulkan's Set 0/1/2 plus Set 3 for push UBO):
//   Group 0: Material texture (binding 0 texture_2d<f32>, binding 1 sampler)
//   Group 1: Shadow atlas     (binding 0 texture_depth_2d, binding 1 comparison sampler)
//   Group 2: LightingUBO      (binding 0 dynamic uniform buffer, 1536-byte aligned)
//   Group 3: DrawPushUBO      (binding 0 dynamic uniform buffer, 256-byte aligned;
//                              replaces Vulkan's 128-byte vertex push constants)
#ifndef CAVER_RENDER_WEBGPUPIPELINES_H
#define CAVER_RENDER_WEBGPUPIPELINES_H

#ifdef CAVER_WEBGPU

#include <webgpu/webgpu.h>
#include <cstddef>
#include <cstdint>
#include <map>

namespace Caver {

enum WebGPUWorldProfile {
    WebGPUWorldProfileHigh = 0,
    WebGPUWorldProfileVanilla = 1,
    WebGPUWorldProfileBalanced = 2,
    WebGPUWorldProfilePerformance = 3
};

enum WebGPUShaderKind {
    WebGPUShaderGUI = 0,
    WebGPUShaderWorldVanilla = 1,
    WebGPUShaderWorldRemastered = 2,
    WebGPUShaderShadow = 3,
    WebGPUShaderSky3D = 4
};

// Exact 1472-byte mirror of VulkanLightingUBO / spirv/lighting_ubo.glsl.
struct WebGPULightingUBO {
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
    int pad0;
    int pad1;
    int pad2;
};

static_assert(sizeof(WebGPULightingUBO) == 1472,
              "WebGPULightingUBO must match VulkanLightingUBO (1472 bytes)");

// Dynamic-offset uniform block replacing Vulkan's push_constant block.
// World draws use mvp + modelView (128 bytes); GUI draws use mvp + color + alpha.
struct WebGPUDrawPushUBO {
    float mvp[16];
    float modelView[16];
    float guiColor[4];
    float guiAlpha;
    float pad[3];
};

static_assert(sizeof(WebGPUDrawPushUBO) <= 256,
              "WebGPUDrawPushUBO must fit in one 256-byte dynamic UBO slot");

struct WebGPUPipelineKey {
    WebGPUShaderKind shader;
    WebGPUWorldProfile profile;
    WGPUTextureFormat colorFormat;
    WGPUTextureFormat depthFormat;
    WGPUPrimitiveTopology topology;
    WGPUCullMode cullMode;
    uint32_t sampleCount;
    bool blendEnabled;
    uint32_t blendSrc;
    uint32_t blendDst;
    bool depthTest;
    bool depthWrite;
    bool ubyteColorAttrib;

    bool operator<(const WebGPUPipelineKey& o) const;
};

struct WebGPUPipelines {
    WGPUDevice device;
    WGPUBindGroupLayout materialLayout; // Group 0
    WGPUBindGroupLayout shadowLayout;   // Group 1
    WGPUBindGroupLayout lightingLayout; // Group 2
    WGPUBindGroupLayout pushLayout;     // Group 3
    WGPUPipelineLayout worldLayout;

    // Embedded WGSL shader modules (Phase 2+: populated from WebGPUWgsl.h).
    WGPUShaderModule guiModule;
    WGPUShaderModule worldVanillaModule;
    WGPUShaderModule worldRemasteredModule;
    WGPUShaderModule shadowModule;

    std::map<WebGPUPipelineKey, WGPURenderPipeline> cache;
    bool initialized;
};

bool WebGPUPipelinesInit(WebGPUPipelines* state, WGPUDevice device);
void WebGPUPipelinesDestroy(WebGPUPipelines* state);

WGPURenderPipeline WebGPUPipelinesGetOrCreate(WebGPUPipelines* state,
                                              const WebGPUPipelineKey& key);

} // namespace Caver

#endif // CAVER_WEBGPU
#endif // CAVER_RENDER_WEBGPUPIPELINES_H
