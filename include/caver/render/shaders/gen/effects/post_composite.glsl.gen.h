// post_composite.glsl.gen.h - Generated from effects/post_composite.glsl by gen_headers.py.
// THIS FILE IS GENERATED. EDITS WILL BE LOST.
#ifndef CAVER_RENDER_SHADER_GEN_EFFECTS_POST_COMPOSITE_GLSL_H
#define CAVER_RENDER_SHADER_GEN_EFFECTS_POST_COMPOSITE_GLSL_H

#ifdef CAVER_DESKTOP_EXPERIMENTAL

#include "caver/render/ShaderGL3.h"

namespace Caver {
namespace Render {

class PostCompositeShaderGL3 : public ShaderGL3 {
public:
    enum Uniforms {
        U_INVPROJ,
        U_AOTEXELSIZE,
        U_AOENABLED,
        U_BLOOMINTENSITY,
        U_EXPOSURE,
        U_VIBRANCE,
        U_SATURATION,
        U_CONTRAST,
        U_CHROMA,
        U_VIGNETTE,
        U_CONTACTLIGHT,
        U_DEBUGVIEW,
        U_BIOMEID,
        U_SCENELUMINANCE,
        U_WORLDSCALE,
    };

    enum ShaderVariant {
        MODE_DEFAULT
    };

    enum Specializations : uint64_t {
        USE_TONEMAP_FILMIC = (uint64_t(1) << 0),
        USE_TONEMAP_ACES = (uint64_t(1) << 1),
        USE_TONEMAP_AGX = (uint64_t(1) << 2),
        USE_FAST_LUMINANCE = (uint64_t(1) << 3),
        USE_CONTACT_SHADOWS = (uint64_t(1) << 4),
    };

    static constexpr uint64_t kDefaultSpecializations = uint64_t(0ULL);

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
            "u_invProj",
            "u_aoTexelSize",
            "u_aoEnabled",
            "u_bloomIntensity",
            "u_exposure",
            "u_vibrance",
            "u_saturation",
            "u_contrast",
            "u_chroma",
            "u_vignette",
            "u_contactLight",
            "u_debugView",
            "u_biomeId",
            "u_sceneLuminance",
            "u_worldScale",
        };
        static const char* const _variant_defines[] = {
            "",
        };
        static const TexUnitPair _texunit_pairs[] = {
            { "u_sceneTex", 0 },
            { "u_bloomTex", 1 },
            { "u_aoTex", 2 },
            { "u_depthTex", 3 },
        };
        static const Specialization _spec_pairs[] = {
            { "USE_TONEMAP_FILMIC", false },
            { "USE_TONEMAP_ACES", false },
            { "USE_TONEMAP_AGX", false },
            { "USE_FAST_LUMINANCE", false },
            { "USE_CONTACT_SHADOWS", false },
        };
        static const char _vertex_code[] =
            "layout(location = 0) in vec2 a_position;\n"
            "layout(location = 1) in vec2 a_texcoord;\n"
            "out vec2 v_texcoord;\n"
            "void main() {\n"
            "    v_texcoord = a_texcoord;\n"
            "    gl_Position = vec4(a_position, 0.0, 1.0);\n"
            "}\n"
            "\n";

        static const char _fragment_code[] =
            "// HDR resolve: AO (multi-bounce, bilateral upsample) + bloom + lens CA -> tonemap -> colour grade.\n"
            "// tonemap_inc.glsl - Adapted from Godot Engine 4.7.2-stable (drivers/gles3/shaders/tonemap_inc.glsl).\n"
            "// Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md).\n"
            "// Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.\n"
            "// ACES curve adapted from https://github.com/TheRealMJP/BakingLab/blob/master/BakingLab/ACES.hlsl (MIT License).\n"
            "// AgX approximation based on EaryChow's AgX_LUT_Gen and allenwp's tonemapping curve.\n"
            "// Licensed under the MIT License.\n"
            "\n"
            "vec3 linear_to_srgb(vec3 color) {\n"
            "	return max(vec3(1.055) * pow(max(color, vec3(0.0)), vec3(0.416666667)) - vec3(0.055), vec3(0.0));\n"
            "}\n"
            "\n"
            "vec3 srgb_to_linear(vec3 color) {\n"
            "	return color * (color * (color * 0.305306011 + 0.682171111) + 0.012522878);\n"
            "}\n"
            "\n"
            "vec3 tonemap_reinhard(vec3 color, float white_squared) {\n"
            "	vec3 white_squared_color = white_squared * color;\n"
            "	return (white_squared_color + color * color) / (white_squared_color + white_squared);\n"
            "}\n"
            "\n"
            "vec3 tonemap_filmic_raw(vec3 color) {\n"
            "	const float exposure_bias = 2.0;\n"
            "	const float A = 0.22 * exposure_bias * exposure_bias;\n"
            "	const float B = 0.30 * exposure_bias;\n"
            "	const float C = 0.10;\n"
            "	const float D = 0.20;\n"
            "	const float E = 0.01;\n"
            "	const float F = 0.30;\n"
            "	return ((color * (A * color + C * B) + D * E) / (color * (A * color + B) + D * F)) - E / F;\n"
            "}\n"
            "\n"
            "vec3 tonemap_filmic(vec3 color, float white_point) {\n"
            "	vec3 lin = srgb_to_linear(max(color, vec3(0.0)));\n"
            "	vec3 curr = tonemap_filmic_raw(lin);\n"
            "	vec3 white_scale = tonemap_filmic_raw(vec3(max(white_point, 1.0)));\n"
            "	return linear_to_srgb(clamp(curr / white_scale, 0.0, 1.0));\n"
            "}\n"
            "\n"
            "vec3 tonemap_filmic(vec3 color) {\n"
            "	return tonemap_filmic(color, 1.0);\n"
            "}\n"
            "\n"
            "vec3 tonemap_aces_raw(vec3 color) {\n"
            "	const float exposure_bias = 1.8;\n"
            "	const float A = 0.0245786;\n"
            "	const float B = 0.000090537;\n"
            "	const float C = 0.983729;\n"
            "	const float D = 0.432951;\n"
            "	const float E = 0.238081;\n"
            "\n"
            "	const mat3 rgb_to_rrt = mat3(\n"
            "			vec3(0.59719 * exposure_bias, 0.35458 * exposure_bias, 0.04823 * exposure_bias),\n"
            "			vec3(0.07600 * exposure_bias, 0.90834 * exposure_bias, 0.01566 * exposure_bias),\n"
            "			vec3(0.02840 * exposure_bias, 0.13383 * exposure_bias, 0.83777 * exposure_bias));\n"
            "\n"
            "	const mat3 odt_to_rgb = mat3(\n"
            "			vec3(1.60475, -0.53108, -0.07367),\n"
            "			vec3(-0.10208, 1.10813, -0.00605),\n"
            "			vec3(-0.00327, -0.07276, 1.07602));\n"
            "\n"
            "	color *= rgb_to_rrt;\n"
            "	vec3 color_tonemapped = (color * (color + A) - B) / (color * (C * color + D) + E);\n"
            "	color_tonemapped *= odt_to_rgb;\n"
            "	return color_tonemapped;\n"
            "}\n"
            "\n"
            "vec3 tonemap_aces(vec3 color, float white_point) {\n"
            "	vec3 lin = srgb_to_linear(max(color, vec3(0.0)));\n"
            "	vec3 curr = tonemap_aces_raw(lin);\n"
            "	vec3 white_scale = tonemap_aces_raw(vec3(max(white_point, 1.0)));\n"
            "	return linear_to_srgb(clamp(curr / white_scale, 0.0, 1.0));\n"
            "}\n"
            "\n"
            "vec3 tonemap_aces(vec3 color) {\n"
            "	return tonemap_aces(color, 1.0);\n"
            "}\n"
            "\n"
            "vec3 allenwp_curve(vec3 x, vec4 tonemapper_params) {\n"
            "	const float output_max_value = 1.0;\n"
            "	const float awp_crossover_point = 0.18;\n"
            "	const float awp_shoulder_max = output_max_value - awp_crossover_point;\n"
            "\n"
            "	float awp_contrast = tonemapper_params.x;\n"
            "	float awp_toe_a = tonemapper_params.y;\n"
            "	float awp_slope = tonemapper_params.z;\n"
            "	float awp_w = tonemapper_params.w;\n"
            "\n"
            "	vec3 s = x - awp_crossover_point;\n"
            "	vec3 slope_s = awp_slope * s;\n"
            "	s = slope_s * (1.0 + s / awp_w) / (1.0 + (slope_s / awp_shoulder_max));\n"
            "	s += awp_crossover_point;\n"
            "\n"
            "	vec3 t = pow(max(x, vec3(0.0)), vec3(awp_contrast));\n"
            "	t = t / (t + awp_toe_a);\n"
            "\n"
            "	return mix(s, t, lessThan(x, vec3(awp_crossover_point)));\n"
            "}\n"
            "\n"
            "vec3 tonemap_agx(vec3 color, vec4 tonemapper_params) {\n"
            "	const mat3 rec709_to_rec2020_agx_inset_matrix = mat3(\n"
            "			0.544814746488245, 0.140416948464053, 0.0888104196149096,\n"
            "			0.373787398372697, 0.754137554567394, 0.178871756420858,\n"
            "			0.0813978551390581, 0.105445496968552, 0.732317823964232);\n"
            "\n"
            "	const mat3 agx_outset_rec2020_to_rec709_matrix = mat3(\n"
            "			1.96488741169489, -0.299313364904742, -0.164352742528393,\n"
            "			-0.855988495690215, 1.32639796461980, -0.238183969428088,\n"
            "			-0.108898916004672, -0.0270845997150571, 1.40253671195648);\n"
            "\n"
            "	const float output_max_value = 1.0;\n"
            "\n"
            "	color = srgb_to_linear(max(vec3(0.0), color));\n"
            "	color = rec709_to_rec2020_agx_inset_matrix * color;\n"
            "	color = allenwp_curve(color, tonemapper_params);\n"
            "	color = min(vec3(output_max_value), color);\n"
            "	color = agx_outset_rec2020_to_rec709_matrix * color;\n"
            "	return linear_to_srgb(clamp(color, 0.0, 1.0));\n"
            "}\n"
            "\n"
            "vec3 tonemap_agx(vec3 color) {\n"
            "	// Default SDR AgX curve parameters (contrast=1.25, toe_a=0.5339, slope=1.025, w=10.0)\n"
            "	return tonemap_agx(color, vec4(1.25, 0.5339, 1.025, 10.0));\n"
            "}\n"
            "\n"
            "uniform sampler2D u_sceneTex; // texunit:0\n"
            "uniform sampler2D u_bloomTex; // texunit:1\n"
            "uniform sampler2D u_aoTex;    // texunit:2\n"
            "uniform sampler2D u_depthTex; // texunit:3\n"
            "uniform mat4 u_invProj;\n"
            "uniform vec2 u_aoTexelSize;\n"
            "uniform float u_aoEnabled;\n"
            "uniform float u_bloomIntensity;\n"
            "uniform float u_exposure;\n"
            "uniform float u_vibrance;\n"
            "uniform float u_saturation;\n"
            "uniform float u_contrast;\n"
            "uniform float u_chroma;\n"
            "#ifdef USE_DIRECT_DISPLAY\n"
            "uniform float u_vignette;\n"
            "#endif\n"
            "uniform vec3 u_contactLight;\n"
            "uniform int u_debugView;\n"
            "uniform int u_biomeId;\n"
            "uniform float u_sceneLuminance;\n"
            "\n"
            "in vec2 v_texcoord;\n"
            "out vec4 fragColor;\n"
            "\n"
            "#ifdef USE_WORLD_VIEWPORT\n"
            "uniform float u_worldScale;\n"
            "vec4 SampleWorld(sampler2D sceneTex, vec2 uv) {\n"
            "    vec2 size = vec2(textureSize(sceneTex, 0));\n"
            "    vec2 activeSize = max(floor(size * u_worldScale), vec2(1.0));\n"
            "    return texture(sceneTex, clamp(uv * activeSize, vec2(0.5), activeSize - 0.5) / size);\n"
            "}\n"
            "#else\n"
            "#define SampleWorld texture\n"
            "#endif\n"
            "\n"
            "const vec3 kLuma = vec3(0.2126, 0.7152, 0.0722);\n"
            "\n"
            "float LinDepth(float d) {\n"
            "    vec4 p = u_invProj * vec4(0.0, 0.0, d * 2.0 - 1.0, 1.0);\n"
            "    return abs(p.z / p.w);\n"
            "}\n"
            "\n"
            "// 2x2 bilateral upsample of the (half-res) AO buffer against full-res depth.\n"
            "float UpsampleAO(vec2 uv) {\n"
            "    vec2 base = uv / u_aoTexelSize - 0.5;\n"
            "    vec2 f = fract(base);\n"
            "    vec2 p0 = (floor(base) + 0.5) * u_aoTexelSize;\n"
            "    float zc = LinDepth(texture(u_depthTex, uv).r);\n"
            "    float tol = 0.040 * zc + 1.2;\n"
            "    float sum = 0.0;\n"
            "    float wsum = 0.0;\n"
            "    for (int y = 0; y < 2; ++y) {\n"
            "        for (int x = 0; x < 2; ++x) {\n"
            "            vec2 suv = p0 + vec2(float(x), float(y)) * u_aoTexelSize;\n"
            "            float wb = (x == 0 ? 1.0 - f.x : f.x) * (y == 0 ? 1.0 - f.y : f.y);\n"
            "            float zs = LinDepth(texture(u_depthTex, suv).r);\n"
            "            float w = wb * exp(-abs(zs - zc) / tol) + 1e-5;\n"
            "            sum += texture(u_aoTex, suv).r * w;\n"
            "            wsum += w;\n"
            "        }\n"
            "    }\n"
            "    return sum / wsum;\n"
            "}\n"
            "\n"
            "// Jimenez et al. multi-bounce approximation: AO keeps the surface hue instead of going grey.\n"
            "vec3 MultiBounceAO(float ao, vec3 albedo) {\n"
            "    vec3 a = 2.0404 * albedo - 0.3324;\n"
            "    vec3 b = -4.7951 * albedo + 0.6417;\n"
            "    vec3 c = 2.7552 * albedo + 0.6903;\n"
            "    return max(vec3(ao), ((ao * a + b) * ao + c) * ao);\n"
            "}\n"
            "\n"
            "#ifdef USE_CONTACT_SHADOWS\n"
            "float InterleavedGradientNoiseCS(vec2 p) {\n"
            "    vec3 magic = vec3(0.06711056, 0.00583715, 52.9829189);\n"
            "    return fract(magic.z * fract(dot(p, magic.xy)));\n"
            "}\n"
            "\n"
            "// Short screen-space depth ray toward the active key light on High/Ultra.\n"
            "float SampleContactShadow(vec2 uv) {\n"
            "    float d0 = texture(u_depthTex, uv).r;\n"
            "    if (d0 > 0.9985) return 1.0;\n"
            "\n"
            "    float z0 = LinDepth(d0);\n"
            "    vec2 rayDir = u_contactLight.xy;\n"
            "    float rayLenUV = 0.022;\n"
            "    float stepUV = rayLenUV / 8.0;\n"
            "    float stepDepthZ = max(z0 * 0.012, 1.5);\n"
            "    float bias = max(z0 * 0.004, 0.8);\n"
            "    float maxThickness = max(z0 * 0.065, 18.0);\n"
            "    float jitter = InterleavedGradientNoiseCS(gl_FragCoord.xy);\n"
            "\n"
            "    float occ = 0.0;\n"
            "    for (int i = 1; i <= 8; ++i) {\n"
            "        float fi = float(i) - 0.5 + jitter * 0.5;\n"
            "        vec2 suv = uv + rayDir * (fi * stepUV);\n"
            "        if (suv.x < 0.001 || suv.x > 0.999 || suv.y < 0.001 || suv.y > 0.999) break;\n"
            "        float zs = LinDepth(texture(u_depthTex, suv).r);\n"
            "        float zRay = z0 - fi * stepDepthZ;\n"
            "        float delta = zRay - zs;\n"
            "        if (delta > bias && delta < maxThickness) {\n"
            "            float distFade = 1.0 - (float(i) / 8.0);\n"
            "            float thickFade = smoothstep(maxThickness, bias, delta);\n"
            "            occ = max(occ, distFade * thickFade);\n"
            "        }\n"
            "    }\n"
            "    return 1.0 - occ * 0.48 * u_contactLight.z;\n"
            "}\n"
            "#endif\n"
            "\n"
            "// Hue-preserving shoulder (keeps brown rock brown) + highlight desaturation so\n"
            "// HDR flames and sparks roll off to a white-hot core instead of clipping orange.\n"
            "vec3 TonemapShoulder(vec3 c) {\n"
            "    c = max(c, vec3(0.0));\n"
            "    const float start = 0.78;\n"
            "    const float desat = 0.38;\n"
            "    float peak = max(c.r, max(c.g, c.b));\n"
            "    if (peak > start) {\n"
            "        float d = 1.0 - start;\n"
            "        float newPeak = 1.0 - (d * d) / (peak + d - start);\n"
            "        c *= newPeak / peak;\n"
            "        float g = 1.0 - 1.0 / (desat * (peak - newPeak) + 1.0);\n"
            "        c = mix(c, vec3(newPeak), g);\n"
            "    }\n"
            "    return clamp(c, 0.0, 1.0);\n"
            "}\n"
            "\n"
            "vec3 Tonemap(vec3 c) {\n"
            "#if defined(USE_TONEMAP_AGX)\n"
            "    return tonemap_agx(c);\n"
            "#elif defined(USE_TONEMAP_ACES)\n"
            "    return tonemap_aces(c);\n"
            "#elif defined(USE_TONEMAP_FILMIC)\n"
            "    return tonemap_filmic(c);\n"
            "#else\n"
            "    return TonemapShoulder(c);\n"
            "#endif\n"
            "}\n"
            "\n"
            "vec3 Grade(vec3 c, int biomeId) {\n"
            "    // Smooth contrast around midtone pivot (0.18) - never crushes low-end shadows\n"
            "    float contrastVal = (biomeId == 6) ? (u_contrast * 1.10) : u_contrast;\n"
            "    // 0.10 is neutral; the shipped 0.14 gives about 1.06, a real but gentle\n"
            "    // contrast. The old mapping reached only 0.968 and lifted midtones.\n"
            "    float contrastExp = clamp(1.0 + (contrastVal - 0.10) * 1.4, 0.90, 1.35);\n"
            "    c = pow(max(c, vec3(0.0)) / 0.18, vec3(contrastExp)) * 0.18;\n"
            "    // split-tone: cool shadows, warm highlights\n"
            "    float l = dot(c, kLuma);\n"
            "    vec3 shadowTint = (biomeId == 6) ? vec3(1.04, 0.95, 0.90) :\n"
            "                      (biomeId == 4) ? vec3(0.92, 0.97, 1.08) : vec3(0.95, 0.985, 1.05);\n"
            "    vec3 highlightTint = (biomeId == 4) ? vec3(0.98, 1.01, 1.04) : vec3(1.035, 1.01, 0.955);\n"
            "    vec3 tint = mix(shadowTint, highlightTint, smoothstep(0.12, 0.85, l));\n"
            "    c *= tint;\n"
            "    // vibrance (boost muted colours more than vivid ones) + global saturation\n"
            "    l = dot(c, kLuma);\n"
            "    float maxC = max(c.r, max(c.g, c.b));\n"
            "    float minC = min(c.r, min(c.g, c.b));\n"
            "    float sat = (maxC > 0.001) ? ((maxC - minC) / maxC) : 0.0;\n"
            "    float boost = (1.0 - sat * 0.80) * (u_vibrance - 1.0);\n"
            "    float satMult = (biomeId == 0 || biomeId == 1 || biomeId == 2) ? 1.06 : 1.0;\n"
            "    c = mix(vec3(l), c, (1.0 + boost) * u_saturation * satMult);\n"
            "    // Neon-green tamer: saturated green-dominant colours slide toward natural olive.\n"
            "    float gExcess = c.g - max(c.r, c.b);\n"
            "    float neon = smoothstep(0.05, 0.35, gExcess) * smoothstep(0.30, 0.85, sat);\n"
            "    c = mix(c, vec3(c.r * 1.10, c.g * 0.80, c.b * 0.88), 0.55 * neon);\n"
            "    // Chroma limiter: lava / fire biomes push one channel to the rail and go flat red-pink.\n"
            "    // Pull only the over-saturated, bright pixels back toward their luma, keep the hue.\n"
            "    l = dot(c, kLuma);\n"
            "    maxC = max(c.r, max(c.g, c.b));\n"
            "    minC = min(c.r, min(c.g, c.b));\n"
            "    sat = (maxC > 0.001) ? ((maxC - minC) / maxC) : 0.0;\n"
            "    c = mix(c, vec3(l), 0.32 * smoothstep(0.55, 0.95, sat) * smoothstep(0.30, 0.75, maxC));\n"
            "    // Bright pastel surfaces (ice, snow): restore form with a little mid-tone contrast.\n"
            "    c = mix(c, c * c * (3.0 - 2.0 * c), 0.10 * smoothstep(0.55, 0.9, l));\n"
            "    // Gentle floor lift in the shadows so dark biomes (night forest, caves) keep readable colour.\n"
            "    c += vec3(0.020, 0.024, 0.035) * (1.0 - smoothstep(0.0, 0.35, l));\n"
            "    return clamp(c, 0.0, 1.0);\n"
            "}\n"
            "\n"
            "#ifdef USE_FAST_LUMINANCE\n"
            "float DetectSceneLuminance(sampler2D sceneTex) {\n"
            "    if (u_sceneLuminance > 0.0) {\n"
            "        return u_sceneLuminance;\n"
            "    }\n"
            "    return dot(textureLod(sceneTex, vec2(0.50, 0.50), 8.0).rgb, kLuma);\n"
            "}\n"
            "#else\n"
            "float DetectSceneLuminance(sampler2D sceneTex) {\n"
            "#ifdef USE_WORLD_VIEWPORT\n"
            "    return dot(SampleWorld(sceneTex, vec2(0.50)).rgb, kLuma) * 0.5\n"
            "         + dot(SampleWorld(sceneTex, vec2(0.25, 0.35)).rgb, kLuma) * 0.25\n"
            "         + dot(SampleWorld(sceneTex, vec2(0.75, 0.65)).rgb, kLuma) * 0.25;\n"
            "#else\n"
            "    float lum = 0.0;\n"
            "    lum += dot(SampleWorld(sceneTex, vec2(0.50, 0.50)).rgb, kLuma) * 0.28;\n"
            "    lum += dot(SampleWorld(sceneTex, vec2(0.35, 0.50)).rgb, kLuma) * 0.12;\n"
            "    lum += dot(SampleWorld(sceneTex, vec2(0.65, 0.50)).rgb, kLuma) * 0.12;\n"
            "    lum += dot(SampleWorld(sceneTex, vec2(0.50, 0.35)).rgb, kLuma) * 0.12;\n"
            "    lum += dot(SampleWorld(sceneTex, vec2(0.50, 0.65)).rgb, kLuma) * 0.12;\n"
            "    lum += dot(SampleWorld(sceneTex, vec2(0.25, 0.25)).rgb, kLuma) * 0.06;\n"
            "    lum += dot(SampleWorld(sceneTex, vec2(0.75, 0.25)).rgb, kLuma) * 0.06;\n"
            "    lum += dot(SampleWorld(sceneTex, vec2(0.25, 0.75)).rgb, kLuma) * 0.06;\n"
            "    lum += dot(SampleWorld(sceneTex, vec2(0.75, 0.75)).rgb, kLuma) * 0.06;\n"
            "    return lum;\n"
            "#endif\n"
            "}\n"
            "#endif\n"
            "\n"
            "void main() {\n"
            "    vec2 uv = v_texcoord;\n"
            "\n"
            "    vec3 scene = SampleWorld(u_sceneTex, uv).rgb;\n"
            "    if (u_chroma > 0.0) {\n"
            "        vec2 cdir = uv - 0.5;\n"
            "        vec2 coff = cdir * dot(cdir, cdir) * u_chroma;\n"
            "        scene.r = SampleWorld(u_sceneTex, uv - coff).r;\n"
            "        scene.b = SampleWorld(u_sceneTex, uv + coff).b;\n"
            "    }\n"
            "    float lum = dot(scene, kLuma);\n"
            "\n"
            "    vec3 bloom = texture(u_bloomTex, uv).rgb;\n"
            "#ifdef USE_WORLD_VIEWPORT\n"
            "    float ao = 1.0;\n"
            "#else\n"
            "    float ao = (u_aoEnabled > 0.5) ? UpsampleAO(uv) : 1.0;\n"
            "#endif\n"
            "#ifdef USE_CONTACT_SHADOWS\n"
            "    float contactShadow = SampleContactShadow(uv);\n"
            "    ao = min(ao, contactShadow);\n"
            "#endif\n"
            "\n"
            "    if (u_debugView == 1) { fragColor = vec4(vec3(ao), 1.0); return; }\n"
            "    if (u_debugView == 2) { fragColor = vec4(min(bloom * u_bloomIntensity * 4.0, vec3(1.0)), 1.0); return; }\n"
            "\n"
            "    ao = mix(ao, 1.0, mix(0.02, 0.08, smoothstep(0.10, 0.80, lum)));\n"
            "    vec3 aoCol = MultiBounceAO(ao, clamp(scene, 0.0, 1.0));\n"
            "    aoCol = mix(aoCol, vec3(1.0), smoothstep(0.95, 1.6, lum));\n"
            "    // Cool sky bounce in occluded pockets (V1), only ever darkens.\n"
            "    aoCol *= mix(vec3(0.84, 0.92, 1.00), vec3(1.0), ao);\n"
            "\n"
            "    float avgSceneLum = DetectSceneLuminance(u_sceneTex);\n"
            "    float localLum = dot(scene, kLuma);\n"
            "    float sceneExcess = clamp((avgSceneLum - 0.44) * 1.5, 0.0, 1.0);\n"
            "    float spotExcess  = clamp((localLum - 0.72) * 1.2, 0.0, 1.0);\n"
            "    float eyeExcess   = clamp(sceneExcess * 0.70 + spotExcess * 0.30, 0.0, 1.0);\n"
            "    float eyeDim      = 1.0 / (1.0 + eyeExcess * 0.20);\n"
            "\n"
            "    float dark = (1.0 - smoothstep(0.02, 0.30, lum)) * step(0.0001, lum);\n"
            "    scene += vec3(0.020, 0.028, 0.045) * dark;\n"
            "\n"
            "    vec3 hdr = scene * aoCol + bloom * u_bloomIntensity;\n"
            "    hdr *= u_exposure * eyeDim;\n"
            "    vec3 ldr = Grade(Tonemap(hdr), u_biomeId);\n"
            "#ifdef USE_DIRECT_DISPLAY\n"
            "    float vignette = smoothstep(0.30, 0.80, length((uv - 0.5) * vec2(1.15, 1.0)));\n"
            "    ldr *= 1.0 - u_vignette * vignette * vignette;\n"
            "    float dither = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));\n"
            "    ldr += (dither - 0.5) / 255.0;\n"
            "#endif\n"
            "    fragColor = vec4(ldr, 1.0);\n"
            "}\n";

        _setup(_vertex_code, _fragment_code, "PostCompositeShaderGL3",
               15, _uniform_strings,
               0, nullptr,
               4, _texunit_pairs,
               5, _spec_pairs,
               1, _variant_defines);
    }
};

} // namespace Render
} // namespace Caver

#endif // CAVER_DESKTOP_EXPERIMENTAL

#endif // CAVER_RENDER_SHADER_GEN_EFFECTS_POST_COMPOSITE_GLSL_H
