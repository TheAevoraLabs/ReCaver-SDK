#ifndef CAVER_RENDER_GL3SURFACEMATERIAL_H
#define CAVER_RENDER_GL3SURFACEMATERIAL_H

#if defined(CAVER_DESKTOP_EXPERIMENTAL) || defined(CAVER_VULKAN)

#include <string>

namespace Caver {

class RenderingContext;
class Texture;

namespace Render {

struct SurfaceMaterial {
    float roughness;
    float reflectance;
    float metallic;
    float transmission;
    float relief;
    // Authored specular response, 0..1. Replaces the binary matte test that
    // removed highlights from stone, wood, cloth, foliage, snow and unknown
    // assets; painted backdrops stay at 0.
    float specularGain;
};

SurfaceMaterial GL3SurfaceForAsset(const std::string& name);

enum class LightingEnvironment {
    Exterior,
    Interior,
    Cavern,
    Menu
};

LightingEnvironment GL3EnvironmentForScene(const std::string& sceneName, int biome);

struct KeyLight {
    float direction[3] = {-0.22f, 0.82f, 0.53f};
    float color[3] = {};
};

KeyLight ResolveKeyLight(LightingEnvironment environment, unsigned lightMask,
                         const float (*directions)[3], const float (*diffuse)[4]);

enum class EmitterLight { None, Warm, Cool };
EmitterLight GL3LightForEmitter(const std::string& assetName);

} // namespace Render

void GL3BackendSetSurfaceTexture(RenderingContext* context, const Texture* texture);
void GL3BackendSetSurfaceRoughness(RenderingContext* context, float roughness);
void GL3BackendSetLightingEnvironment(RenderingContext* context, Render::LightingEnvironment environment);
bool GL3BackendShadowPassActive(RenderingContext* context);
bool GL3BackendGetContactLight(RenderingContext* context, float* directionAndStrength);

} // namespace Caver

#endif
#endif
