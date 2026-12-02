// sky3d.glsl.gen.h - Generated from sky3d.glsl by gen_headers.py.
// THIS FILE IS GENERATED. EDITS WILL BE LOST.
#ifndef CAVER_RENDER_SHADER_GEN_SKY3D_GLSL_H
#define CAVER_RENDER_SHADER_GEN_SKY3D_GLSL_H

#ifdef CAVER_DESKTOP_EXPERIMENTAL

#include "caver/render/ShaderGL3.h"

namespace Caver {
namespace Render {

class Sky3dShaderGL3 : public ShaderGL3 {
public:
    enum Uniforms {
        U_INVVIEWPROJ,
        U_SUNDIR,
        U_TIME,
        U_SUNINTENSITY,
        U_SUNDISCSCALE,
        U_AIRDENSITY,
        U_HAZEDENSITY,
        U_HAZEGLOW,
        U_OZONEDENSITY,
        U_CLOUDCOVERAGE,
        U_CLOUDDENSITY,
        U_CLOUDSPEED,
        U_CLOUDSHAPE,
        U_EXPOSURE,
        U_SATURATION,
        U_GAMMA,
        U_AIRCOLOR,
        U_GROUNDCOLOR,
        U_CLOUDTINT,
    };

    enum ShaderVariant {
        MODE_DEFAULT,
        MODE_STUDIO
    };

    enum Specializations : uint64_t {
        USE_CLOUDS = (uint64_t(1) << 0),
    };

    static constexpr uint64_t kDefaultSpecializations = uint64_t(1ULL);

    inline bool Bind(ShaderVariant p_variant = MODE_DEFAULT, uint64_t p_specialization = kDefaultSpecializations) {
        return _bind_shader(static_cast<int>(p_variant), p_specialization);
    }

    inline GL3Int GetUniform(Uniforms p_uniform, ShaderVariant p_variant = MODE_DEFAULT, uint64_t p_specialization = kDefaultSpecializations) {
        return _get_uniform(static_cast<int>(p_uniform), static_cast<int>(p_variant), p_specialization);
    }

    inline GL3Int GetCurrentUniform(Uniforms p_uniform) const {
        return _get_current_uniform(static_cast<int>(p_uniform));
    }

    inline void SetUniform(Uniforms p_uniform, float p_value) const {
        GL3Int loc = GetCurrentUniform(p_uniform);
        if (loc >= 0) g_gl3.Uniform1f(loc, p_value);
    }

    inline void SetUniform(Uniforms p_uniform, int p_value) const {
        GL3Int loc = GetCurrentUniform(p_uniform);
        if (loc >= 0) g_gl3.Uniform1i(loc, p_value);
    }

    inline void SetUniform(Uniforms p_uniform, bool p_value) const {
        GL3Int loc = GetCurrentUniform(p_uniform);
        if (loc >= 0) g_gl3.Uniform1i(loc, p_value ? 1 : 0);
    }

    inline void SetUniform(Uniforms p_uniform, float p_x, float p_y) const {
        GL3Int loc = GetCurrentUniform(p_uniform);
        if (loc >= 0) g_gl3.Uniform2f(loc, p_x, p_y);
    }

    inline void SetUniform(Uniforms p_uniform, float p_x, float p_y, float p_z) const {
        GL3Int loc = GetCurrentUniform(p_uniform);
        if (loc >= 0) {
            const float v[3] = { p_x, p_y, p_z };
            g_gl3.Uniform3fv(loc, 1, v);
        }
    }

    inline void SetUniform(Uniforms p_uniform, float p_x, float p_y, float p_z, float p_w) const {
        GL3Int loc = GetCurrentUniform(p_uniform);
        if (loc >= 0) g_gl3.Uniform4f(loc, p_x, p_y, p_z, p_w);
    }

    inline void SetUniformVec3(Uniforms p_uniform, const float* p_data, int p_count = 1) const {
        GL3Int loc = GetCurrentUniform(p_uniform);
        if (loc >= 0) g_gl3.Uniform3fv(loc, p_count, p_data);
    }

    inline void SetUniformVec4(Uniforms p_uniform, const float* p_data, int p_count = 1) const {
        GL3Int loc = GetCurrentUniform(p_uniform);
        if (loc >= 0) g_gl3.Uniform4fv(loc, p_count, p_data);
    }

    inline void SetUniformMat4(Uniforms p_uniform, const float* p_matrix, int p_count = 1, bool p_transpose = false) const {
        GL3Int loc = GetCurrentUniform(p_uniform);
        if (loc >= 0) g_gl3.UniformMatrix4fv(loc, p_count, p_transpose ? 1 : 0, p_matrix);
    }

protected:
    void _Init() override {
        static const char* const _uniform_strings[] = {
            "u_invViewProj",
            "u_sunDir",
            "u_time",
            "u_sunIntensity",
            "u_sunDiscScale",
            "u_airDensity",
            "u_hazeDensity",
            "u_hazeGlow",
            "u_ozoneDensity",
            "u_cloudCoverage",
            "u_cloudDensity",
            "u_cloudSpeed",
            "u_cloudShape",
            "u_exposure",
            "u_saturation",
            "u_gamma",
            "u_airColor",
            "u_groundColor",
            "u_cloudTint",
        };
        static const char* const _variant_defines[] = {
            "",
            "#define STUDIO_SKY",
        };
        static const Specialization _spec_pairs[] = {
            { "USE_CLOUDS", true },
        };
        static const char _vertex_code[] =
            "out vec2 v_ndc;\n"
            "\n"
            "void main() {\n"
            "    vec2 pos = vec2(\n"
            "        (gl_VertexID == 1) ? 3.0 : -1.0,\n"
            "        (gl_VertexID == 2) ? 3.0 : -1.0\n"
            "    );\n"
            "    v_ndc = pos;\n"
            "    gl_Position = vec4(pos, 0.9999, 1.0);\n"
            "}\n"
            "\n";

        static const char _fragment_code[] =
            "uniform mat4 u_invViewProj;\n"
            "uniform vec3 u_sunDir;\n"
            "uniform float u_time;\n"
            "uniform float u_sunIntensity;\n"
            "uniform float u_sunDiscScale;\n"
            "uniform float u_airDensity;\n"
            "uniform float u_hazeDensity;\n"
            "uniform float u_hazeGlow;\n"
            "uniform float u_ozoneDensity;\n"
            "uniform float u_cloudCoverage;\n"
            "uniform float u_cloudDensity;\n"
            "uniform float u_cloudSpeed;\n"
            "uniform vec2 u_cloudShape; // Layer altitude multiplier, enhanced sky\n"
            "uniform float u_exposure;\n"
            "uniform float u_saturation;\n"
            "uniform float u_gamma;\n"
            "uniform vec3 u_airColor;\n"
            "uniform vec3 u_groundColor;\n"
            "uniform vec3 u_cloudTint;\n"
            "\n"
            "in vec2 v_ndc;\n"
            "out vec4 fragColor;\n"
            "\n"
            "// Physical atmosphere adapted from Doriax Engine (Hillaire closed-form transmittance model).\n"
            "const float ATMOSPHERE_GROUND = 6360.0;\n"
            "const float ATMOSPHERE_TOP = 6460.0;\n"
            "const float ATMOSPHERE_RAYLEIGH_HEIGHT = 8.0;\n"
            "const float ATMOSPHERE_MIE_HEIGHT = 1.2;\n"
            "const float ATMOSPHERE_OZONE_HEIGHT = 25.0;\n"
            "const float ATMOSPHERE_OZONE_WIDTH = 15.0;\n"
            "const float ATMOSPHERE_SUN_RADIUS = 0.0047;\n"
            "\n"
            "struct Atmosphere {\n"
            "    vec3 rayleigh;\n"
            "    float mie;\n"
            "    float mieExtinction;\n"
            "    float mieGlow;\n"
            "    vec3 ozone;\n"
            "    vec3 ground;\n"
            "};\n"
            "\n"
            "Atmosphere buildAtmosphere() {\n"
            "    Atmosphere air;\n"
            "    air.rayleigh = 33.1e-3 * u_airColor * u_airDensity;\n"
            "    air.mie = 3.996e-3 * u_hazeDensity;\n"
            "    air.mieExtinction = 8.396e-3 * u_hazeDensity;\n"
            "    air.mieGlow = clamp(u_hazeGlow, 0.05, 0.96);\n"
            "    air.ozone = vec3(0.65e-3, 1.881e-3, 0.085e-3) * u_ozoneDensity;\n"
            "    air.ground = u_groundColor;\n"
            "    return air;\n"
            "}\n"
            "\n"
            "float atmosphereChapman(float x, float mu) {\n"
            "    float c = sqrt(1.5707963 * x);\n"
            "    return c / ((c - 1.0) * mu + 1.0);\n"
            "}\n"
            "\n"
            "float atmosphereDepth(float r, float mu, float h) {\n"
            "    float upward = h * atmosphereChapman(r / h, abs(mu)) * exp((ATMOSPHERE_GROUND - r) / h);\n"
            "    if (mu >= 0.0)\n"
            "        return upward;\n"
            "    float lowest = r * sqrt(max(1.0 - mu * mu, 0.0));\n"
            "    return 2.0 * h * atmosphereChapman(lowest / h, 0.0) * exp((ATMOSPHERE_GROUND - lowest) / h) - upward;\n"
            "}\n"
            "\n"
            "float atmosphereOzoneDepth(float r, float mu) {\n"
            "    float s = r * sqrt(max(1.0 - mu * mu, 0.0)) / (ATMOSPHERE_GROUND + ATMOSPHERE_OZONE_HEIGHT);\n"
            "    return ATMOSPHERE_OZONE_WIDTH / sqrt(max(1.0 - s * s, 0.01));\n"
            "}\n"
            "\n"
            "vec3 atmosphereTransmittance(Atmosphere air, float r, float mu) {\n"
            "    float shadow = 1.0;\n"
            "    if (mu < 0.0) {\n"
            "        float edge = max(-r * mu * ATMOSPHERE_SUN_RADIUS, 0.001);\n"
            "        shadow = smoothstep(-edge, edge, r * sqrt(max(1.0 - mu * mu, 0.0)) - ATMOSPHERE_GROUND);\n"
            "        if (shadow <= 0.0)\n"
            "            return vec3(0.0);\n"
            "    }\n"
            "    vec3 depth = air.rayleigh * atmosphereDepth(r, mu, ATMOSPHERE_RAYLEIGH_HEIGHT) +\n"
            "                 air.mieExtinction * atmosphereDepth(r, mu, ATMOSPHERE_MIE_HEIGHT) +\n"
            "                 air.ozone * atmosphereOzoneDepth(r, mu);\n"
            "    return exp(-depth) * shadow;\n"
            "}\n"
            "\n"
            "float atmosphereMiePhase(float nu, float g) {\n"
            "    float g2 = g * g;\n"
            "    return 0.1193662 * (1.0 - g2) * (1.0 + nu * nu) /\n"
            "           ((2.0 + g2) * pow(max(1.0 + g2 - 2.0 * g * nu, 0.0001), 1.5));\n"
            "}\n"
            "\n"
            "vec3 evalPhysicalSky(Atmosphere air, vec3 d, vec3 sunDir) {\n"
            "    float r = ATMOSPHERE_GROUND + 0.08;\n"
            "    float mu = d.y;\n"
            "    float muSun = sunDir.y;\n"
            "    float nu = dot(d, sunDir);\n"
            "\n"
            "    float groundHit = r * r * (mu * mu - 1.0) + ATMOSPHERE_GROUND * ATMOSPHERE_GROUND;\n"
            "    bool ground = mu < 0.0 && groundHit >= 0.0;\n"
            "    float farDist = ground\n"
            "        ? (-r * mu - sqrt(groundHit))\n"
            "        : (-r * mu + sqrt(max(r * r * (mu * mu - 1.0) + ATMOSPHERE_TOP * ATMOSPHERE_TOP, 0.0)));\n"
            "\n"
            "    float rayleighPhase = 0.0596831 * (1.0 + nu * nu);\n"
            "    float miePhase = atmosphereMiePhase(nu, air.mieGlow);\n"
            "    vec3 column = 1.0 - exp(-(air.rayleigh * ATMOSPHERE_RAYLEIGH_HEIGHT + air.mie * ATMOSPHERE_MIE_HEIGHT));\n"
            "    vec3 isotropic = 0.0795775 * (column + 2.0 * air.ground * max(muSun, 0.0));\n"
            "\n"
            "    vec3 light = vec3(0.0);\n"
            "    vec3 trans = vec3(1.0);\n"
            "#ifdef USE_FAST_ATMOSPHERE\n"
            "    const int kSamples = 6;\n"
            "#else\n"
            "    const int kSamples = 12;\n"
            "    float stepDist = farDist / float(kSamples);\n"
            "#endif\n"
            "\n"
            "    for (int i = 0; i < kSamples; ++i) {\n"
            "#ifdef USE_FAST_ATMOSPHERE\n"
            "        // Concentrate the smaller sample budget where air density varies fastest.\n"
            "        float a = float(i) / float(kSamples);\n"
            "        float b = float(i + 1) / float(kSamples);\n"
            "        float dist = 0.5 * (a * a + b * b) * farDist;\n"
            "        float stepDist = (b * b - a * a) * farDist;\n"
            "#else\n"
            "        float dist = (float(i) + 0.5) * stepDist;\n"
            "#endif\n"
            "        float height = sqrt(r * r + dist * dist + 2.0 * r * dist * mu);\n"
            "        float alt = height - ATMOSPHERE_GROUND;\n"
            "        float upMu = (r * mu + dist) / height;\n"
            "        float sunMu = (r * muSun + dist * nu) / height;\n"
            "\n"
            "        vec3 rayleighScatter = air.rayleigh * exp(-alt / ATMOSPHERE_RAYLEIGH_HEIGHT);\n"
            "        float mieScatter = air.mie * exp(-alt / ATMOSPHERE_MIE_HEIGHT);\n"
            "        vec3 ext = rayleighScatter + air.mieExtinction * exp(-alt / ATMOSPHERE_MIE_HEIGHT) +\n"
            "                   air.ozone * max(1.0 - abs(alt - ATMOSPHERE_OZONE_HEIGHT) / ATMOSPHERE_OZONE_WIDTH, 0.0);\n"
            "        vec3 stepTrans = exp(-ext * stepDist);\n"
            "\n"
            "        vec3 inScatter = atmosphereTransmittance(air, height, sunMu) *\n"
            "                         (rayleighScatter * rayleighPhase + mieScatter * miePhase) +\n"
            "                         isotropic * (rayleighScatter + mieScatter);\n"
            "        light += trans * (inScatter - inScatter * stepTrans) / max(ext, vec3(1e-6));\n"
            "        trans *= stepTrans;\n"
            "    }\n"
            "\n"
            "    if (ground) {\n"
            "        vec3 hitTrans = atmosphereTransmittance(air, ATMOSPHERE_GROUND, (r * muSun + farDist * nu) / ATMOSPHERE_GROUND);\n"
            "        light += trans * air.ground * max((r * muSun + farDist * nu) / ATMOSPHERE_GROUND, 0.0) * 0.3183099 * hitTrans;\n"
            "    }\n"
            "\n"
            "    // Sun disc + corona\n"
            "    float sunAng = ATMOSPHERE_SUN_RADIUS * max(u_sunDiscScale, 0.2);\n"
            "    float cosSun = cos(sunAng);\n"
            "    float sunDisc = smoothstep(cosSun - 0.00015, cosSun + 0.00005, nu);\n"
            "    vec3 sunTrans = atmosphereTransmittance(air, r, muSun);\n"
            "    light += trans * sunTrans * sunDisc * 14.0;\n"
            "    light += sunTrans * pow(max(nu, 1e-4), 48.0) * 0.45;\n"
            "\n"
            "    return light * max(u_sunIntensity, 0.0);\n"
            "}\n"
            "\n"
            "// Godot-inspired layered procedural FBM clouds.\n"
            "float hash21(vec2 p) {\n"
            "    p = fract(p * vec2(123.34, 456.21));\n"
            "    p += dot(p, p + 45.32);\n"
            "    return fract(p.x * p.y);\n"
            "}\n"
            "\n"
            "float noise2D(vec2 p) {\n"
            "    vec2 i = floor(p);\n"
            "    vec2 f = fract(p);\n"
            "    vec2 u = f * f * (3.0 - 2.0 * f);\n"
            "    float a = hash21(i);\n"
            "    float b = hash21(i + vec2(1.0, 0.0));\n"
            "    float c = hash21(i + vec2(0.0, 1.0));\n"
            "    float d = hash21(i + vec2(1.0, 1.0));\n"
            "    return mix(mix(a, b, u.x), mix(c, d, u.x), u.y);\n"
            "}\n"
            "\n"
            "float fbmClouds(vec2 p) {\n"
            "    float v = 0.0;\n"
            "    float amp = 0.5;\n"
            "    mat2 rot = mat2(0.80, -0.60, 0.60, 0.80);\n"
            "#ifdef USE_FAST_ATMOSPHERE\n"
            "    const int octaves = 3;\n"
            "#else\n"
            "    const int octaves = 4;\n"
            "#endif\n"
            "    for (int i = 0; i < octaves; ++i) {\n"
            "        v += amp * noise2D(p);\n"
            "        p = rot * p * 2.04;\n"
            "        amp *= 0.5;\n"
            "    }\n"
            "    return v;\n"
            "}\n"
            "\n"
            "#ifdef USE_CLOUDS\n"
            "vec3 drawLegacyClouds(vec3 sky, vec3 dir, vec3 sunDir) {\n"
            "    if (dir.y <= 0.015 || u_cloudCoverage <= 0.01)\n"
            "        return sky;\n"
            "    vec2 uv = dir.xz / (dir.y + 0.14);\n"
            "    vec2 drift = vec2(u_time * u_cloudSpeed, u_time * u_cloudSpeed * 0.37);\n"
            "    float n1 = fbmClouds(uv * 0.75 + drift);\n"
            "    float n2 = fbmClouds(uv * 1.65 - drift * 0.6 + vec2(3.1, 7.4));\n"
            "    float shape = n1 * 0.68 + n2 * 0.32;\n"
            "    float thresh = 1.0 - clamp(u_cloudCoverage, 0.0, 0.95);\n"
            "    float alpha = smoothstep(thresh, thresh + 0.24, shape) * clamp(u_cloudDensity, 0.0, 1.0);\n"
            "    alpha *= smoothstep(0.015, 0.22, dir.y);\n"
            "\n"
            "    float sunLit = 0.55 + 0.45 * max(dot(dir, sunDir), 0.0);\n"
            "    vec3 cloudLit = u_cloudTint * (0.65 + 0.55 * sunLit) * max(0.25, sunDir.y + 0.35);\n"
            "    vec3 cloudShade = mix(vec3(0.32, 0.38, 0.48), cloudLit, smoothstep(0.0, 0.5, n1));\n"
            "    return mix(sky, cloudShade, alpha * 0.88);\n"
            "}\n"
            "\n"
            "vec2 cloudLayerUV(vec3 observer, vec3 ray, float altitude) {\n"
            "    // A curved layer keeps the projection finite on grazing rays. Work in\n"
            "    // cloud units so the pattern moves slowly as the scene camera translates.\n"
            "    const float curvatureRadius = 72.0;\n"
            "    float height = max(altitude - observer.y, 0.001);\n"
            "    float elevation = max(ray.y, 0.0);\n"
            "    float distanceToLayer = 2.0 * height /\n"
            "        (sqrt(elevation * elevation + 2.0 * height / curvatureRadius) + elevation);\n"
            "    return observer.xz + ray.xz * distanceToLayer;\n"
            "}\n"
            "\n"
            "vec3 drawLayeredClouds(vec3 sky, vec3 dir, vec3 sunDir, vec3 worldNear) {\n"
            "    float coverage = clamp(u_cloudCoverage, 0.0, 0.95);\n"
            "    if (dir.y <= 0.035 || coverage <= 0.01)\n"
            "        return sky;\n"
            "\n"
            "    vec3 observer = worldNear * 0.000055;\n"
            "    float base = 1.65 * clamp(u_cloudShape.x, 0.2, 4.0);\n"
            "    float upper = base + 1.9;\n"
            "    vec2 wind = vec2(1.0, 0.37) * u_time * u_cloudSpeed;\n"
            "    float density = clamp(u_cloudDensity, 0.0, 1.0);\n"
            "    float horizonFade = smoothstep(0.035, 0.19, dir.y);\n"
            "    float daylight = smoothstep(-0.10, 0.30, sunDir.y);\n"
            "    float sunFacing = max(dot(dir, sunDir), 0.0);\n"
            "\n"
            "    // Cirrus first. Its narrower silhouettes cross the lower deck at\n"
            "    // a different speed and retain less contrast through distant haze.\n"
            "    vec2 highUV = cloudLayerUV(observer, dir, upper);\n"
            "    highUV = mat2(0.88, -0.48, 0.48, 0.88) * highUV;\n"
            "    highUV = highUV * vec2(0.31, 1.58) + wind * 0.55 + vec2(13.2, 8.1);\n"
            "    float highShape = 0.7 * noise2D(highUV) + 0.3 * noise2D(highUV * 2.12);\n"
            "    float highThreshold = mix(0.83, 0.44, coverage);\n"
            "    float highAlpha = smoothstep(highThreshold, highThreshold + 0.25, highShape);\n"
            "    highAlpha *= 0.42 * density * horizonFade * smoothstep(0.0, 0.35, upper - observer.y);\n"
            "    vec3 highColor = u_cloudTint * mix(vec3(0.075, 0.11, 0.20), vec3(0.52, 0.66, 0.91), daylight);\n"
            "    sky = mix(sky, highColor, highAlpha);\n"
            "\n"
            "    // Lower cumulus uses broad rounded silhouettes and a shaded underside.\n"
            "    vec2 lowUV = cloudLayerUV(observer, dir, base);\n"
            "    lowUV = lowUV * 0.76 + wind + vec2(1.7, 4.3);\n"
            "    float broad = noise2D(lowUV * 0.53);\n"
            "    float shape = mix(broad, fbmClouds(lowUV), 0.42);\n"
            "    float threshold = mix(0.72, 0.25, coverage);\n"
            "    float feather = mix(0.06, 0.025, horizonFade);\n"
            "    float lowAlpha = smoothstep(threshold - feather, threshold + 2.0 * feather, shape);\n"
            "    lowAlpha *= density * horizonFade * smoothstep(0.0, 0.30, base - observer.y);\n"
            "\n"
            "    vec2 lightShift = sunDir.xz * 0.24;\n"
            "    float litEdge = clamp(0.5 + 1.8 * (broad - noise2D(lowUV * 0.53 + lightShift)), 0.0, 1.0);\n"
            "    float core = smoothstep(threshold, threshold + 0.24, shape);\n"
            "    vec3 shade = u_cloudTint * mix(vec3(0.045, 0.062, 0.11), vec3(0.24, 0.34, 0.52), daylight);\n"
            "    vec3 sunlight = u_cloudTint *\n"
            "        mix(vec3(0.12, 0.15, 0.25), vec3(1.10, 1.03, 0.94), daylight) *\n"
            "        (0.80 + 0.22 * sunFacing);\n"
            "    vec3 cloudColor = mix(shade, sunlight, clamp(0.20 + litEdge - core * 0.36, 0.0, 1.0));\n"
            "    cloudColor = mix(sky, cloudColor, mix(0.47, 1.0, horizonFade));\n"
            "    return mix(sky, cloudColor, lowAlpha);\n"
            "}\n"
            "#endif\n"
            "\n"
            "vec3 gradeLayeredAtmosphere(vec3 physicalSky, vec3 dir, vec3 sunDir) {\n"
            "    // Keep the physical sun and scattering. Lift the empty sky around\n"
            "    // them with a broad horizon band and a saturated, cooler zenith.\n"
            "    float daylight = smoothstep(-0.055, 0.33, sunDir.y);\n"
            "    float horizon = 1.0 - smoothstep(0.035, 0.66, dir.y);\n"
            "    float skyAboveGround = smoothstep(-0.20, 0.055, dir.y);\n"
            "    float sunFacing = pow(max(dot(dir, sunDir), 0.0), 3.0);\n"
            "    float twilight = smoothstep(-0.17, 0.02, sunDir.y) *\n"
            "        (1.0 - smoothstep(0.02, 0.30, sunDir.y));\n"
            "\n"
            "    vec3 zenith = mix(vec3(0.012, 0.025, 0.061), vec3(0.04, 0.18, 0.43), daylight);\n"
            "    vec3 horizonColor = mix(vec3(0.041, 0.059, 0.101), vec3(0.24, 0.51, 0.75), daylight);\n"
            "    horizonColor += vec3(0.49, 0.19, 0.065) * twilight * (0.28 + 0.72 * sunFacing);\n"
            "    vec3 color = mix(zenith, horizonColor, horizon) * u_airColor;\n"
            "    color *= skyAboveGround * min(max(u_airDensity, 0.0), 1.3);\n"
            "    float horizonBlend = smoothstep(0.006, 0.09, abs(dir.y + 0.005));\n"
            "    return physicalSky * mix(0.16, 1.0, horizonBlend) + color;\n"
            "}\n"
            "\n"
            "vec3 toneMapSky(vec3 color) {\n"
            "    color *= max(u_exposure, 0.05);\n"
            "    // ACES filmic approximation\n"
            "    vec3 a = color * (2.51 * color + 0.03);\n"
            "    vec3 b = color * (2.43 * color + 0.59) + 0.14;\n"
            "    color = clamp(a / b, 0.0, 1.0);\n"
            "    float luma = dot(color, vec3(0.2126, 0.7152, 0.0722));\n"
            "    color = clamp(mix(vec3(luma), color, u_saturation), 0.0, 1.0);\n"
            "    if (abs(u_gamma - 1.0) > 0.001)\n"
            "        color = pow(color, vec3(1.0 / max(u_gamma, 0.1)));\n"
            "    return color;\n"
            "}\n"
            "\n"
            "void main() {\n"
            "    vec4 worldNear = u_invViewProj * vec4(v_ndc, -1.0, 1.0);\n"
            "    vec4 worldFar  = u_invViewProj * vec4(v_ndc,  1.0, 1.0);\n"
            "    vec3 dir = normalize(worldFar.xyz / worldFar.w - worldNear.xyz / worldNear.w);\n"
            "#ifdef STUDIO_SKY\n"
            "    {\n"
            "        vec3 weights = abs(dir);\n"
            "        weights = weights * weights;\n"
            "        vec3 p = dir * 4.0 + vec3(2.7, 1.3, 4.1);\n"
            "        float shape = dot(weights, vec3(noise2D(p.yz), noise2D(p.xz), noise2D(p.xy)));\n"
            "        float cloud = smoothstep(0.42, 0.77, shape);\n"
            "        vec3 gradient = mix(vec3(0.22, 0.29, 0.37), vec3(0.39, 0.49, 0.59),\n"
            "                            0.5 + 0.5 * dir.y);\n"
            "        fragColor = vec4(mix(gradient, vec3(0.67, 0.73, 0.78), cloud * 0.64), 1.0);\n"
            "    }\n"
            "#else\n"
            "    vec3 sunDir = normalize(u_sunDir);\n"
            "\n"
            "    Atmosphere air = buildAtmosphere();\n"
            "    vec3 sky = evalPhysicalSky(air, dir, sunDir);\n"
            "    if (u_cloudShape.y > 0.5)\n"
            "        sky = gradeLayeredAtmosphere(sky, dir, sunDir);\n"
            "\n"
            "#ifdef USE_CLOUDS\n"
            "    if (u_cloudShape.y > 0.5)\n"
            "        sky = drawLayeredClouds(sky, dir, sunDir, worldNear.xyz / worldNear.w);\n"
            "    else\n"
            "        sky = drawLegacyClouds(sky, dir, sunDir);\n"
            "#endif\n"
            "\n"
            "    // Subtle twilight/night ambient floor so night skies remain rich rather than crushed black\n"
            "    sky += vec3(0.015, 0.022, 0.040) * (1.0 - smoothstep(-0.1, 0.25, sunDir.y));\n"
            "\n"
            "    fragColor = vec4(toneMapSky(sky), 1.0);\n"
            "#endif\n"
            "}\n";

        _setup(_vertex_code, _fragment_code, "Sky3dShaderGL3",
               19, _uniform_strings,
               0, nullptr,
               0, nullptr,
               1, _spec_pairs,
               2, _variant_defines);
    }
};

} // namespace Render
} // namespace Caver

#endif // CAVER_DESKTOP_EXPERIMENTAL

#endif // CAVER_RENDER_SHADER_GEN_SKY3D_GLSL_H
