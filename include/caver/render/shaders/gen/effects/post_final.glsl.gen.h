// post_final.glsl.gen.h - Generated from effects/post_final.glsl by gen_headers.py.
// THIS FILE IS GENERATED. EDITS WILL BE LOST.
#ifndef CAVER_RENDER_SHADER_GEN_EFFECTS_POST_FINAL_GLSL_H
#define CAVER_RENDER_SHADER_GEN_EFFECTS_POST_FINAL_GLSL_H

#ifdef CAVER_DESKTOP_EXPERIMENTAL

#include "caver/render/ShaderGL3.h"

namespace Caver {
namespace Render {

class PostFinalShaderGL3 : public ShaderGL3 {
public:
    enum Uniforms {
        U_TEXELSIZE,
        U_FXAA,
        U_SHARPEN,
        U_VIGNETTE,
        U_GRAIN,
        U_TIME,
    };

    enum ShaderVariant {
        MODE_DEFAULT
    };

    enum Specializations : uint64_t {
        USE_FXAA = (uint64_t(1) << 0),
        USE_SHARPEN = (uint64_t(1) << 1),
        USE_VIGNETTE = (uint64_t(1) << 2),
        USE_GRAIN = (uint64_t(1) << 3),
        USE_DITHER = (uint64_t(1) << 4),
    };

    static constexpr uint64_t kDefaultSpecializations = uint64_t(31ULL);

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
            "u_texelSize",
            "u_fxaa",
            "u_sharpen",
            "u_vignette",
            "u_grain",
            "u_time",
        };
        static const char* const _variant_defines[] = {
            "",
        };
        static const TexUnitPair _texunit_pairs[] = {
            { "u_ldrTex", 0 },
        };
        static const Specialization _spec_pairs[] = {
            { "USE_FXAA", true },
            { "USE_SHARPEN", true },
            { "USE_VIGNETTE", true },
            { "USE_GRAIN", true },
            { "USE_DITHER", true },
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
            "// Display pass: FXAA 3.x (edge-gated) -> contrast-adaptive sharpen -> vignette -> film grain + triangular IGN dither.\n"
            "uniform sampler2D u_ldrTex; // texunit:0\n"
            "uniform vec2 u_texelSize;\n"
            "uniform float u_fxaa;\n"
            "uniform float u_sharpen;\n"
            "uniform float u_vignette;\n"
            "uniform float u_grain;\n"
            "uniform float u_time;\n"
            "\n"
            "in vec2 v_texcoord;\n"
            "out vec4 fragColor;\n"
            "\n"
            "const vec3 kLuma = vec3(0.299, 0.587, 0.114);\n"
            "\n"
            "float InterleavedGradientNoise(vec2 p) {\n"
            "    vec3 magic = vec3(0.06711056, 0.00583715, 52.9829189);\n"
            "    return fract(magic.z * fract(dot(p, magic.xy)));\n"
            "}\n"
            "\n"
            "#ifdef USE_FXAA\n"
            "vec3 FXAA(vec2 uv) {\n"
            "    vec3 rgbM  = texture(u_ldrTex, uv).rgb;\n"
            "    vec3 rgbNW = texture(u_ldrTex, uv + vec2(-1.0, -1.0) * u_texelSize).rgb;\n"
            "    vec3 rgbNE = texture(u_ldrTex, uv + vec2( 1.0, -1.0) * u_texelSize).rgb;\n"
            "    vec3 rgbSW = texture(u_ldrTex, uv + vec2(-1.0,  1.0) * u_texelSize).rgb;\n"
            "    vec3 rgbSE = texture(u_ldrTex, uv + vec2( 1.0,  1.0) * u_texelSize).rgb;\n"
            "    float lumaM  = dot(rgbM,  kLuma);\n"
            "    float lumaNW = dot(rgbNW, kLuma);\n"
            "    float lumaNE = dot(rgbNE, kLuma);\n"
            "    float lumaSW = dot(rgbSW, kLuma);\n"
            "    float lumaSE = dot(rgbSE, kLuma);\n"
            "    float lumaMin = min(lumaM, min(min(lumaNW, lumaNE), min(lumaSW, lumaSE)));\n"
            "    float lumaMax = max(lumaM, max(max(lumaNW, lumaNE), max(lumaSW, lumaSE)));\n"
            "\n"
            "    if (lumaMax - lumaMin < max(0.0312, lumaMax * 0.125)) return rgbM;\n"
            "\n"
            "    vec2 dir;\n"
            "    dir.x = -((lumaNW + lumaNE) - (lumaSW + lumaSE));\n"
            "    dir.y =  ((lumaNW + lumaSW) - (lumaNE + lumaSE));\n"
            "    float dirReduce = max((lumaNW + lumaNE + lumaSW + lumaSE) * (0.25 * (1.0 / 8.0)), 1.0 / 128.0);\n"
            "    float rcpDirMin = 1.0 / (min(abs(dir.x), abs(dir.y)) + dirReduce);\n"
            "    dir = clamp(dir * rcpDirMin, vec2(-8.0), vec2(8.0)) * u_texelSize;\n"
            "\n"
            "    vec3 rgbA = 0.5 * (texture(u_ldrTex, uv + dir * (1.0 / 3.0 - 0.5)).rgb +\n"
            "                       texture(u_ldrTex, uv + dir * (2.0 / 3.0 - 0.5)).rgb);\n"
            "    vec3 rgbB = rgbA * 0.5 + 0.25 * (texture(u_ldrTex, uv + dir * -0.5).rgb +\n"
            "                                     texture(u_ldrTex, uv + dir *  0.5).rgb);\n"
            "    float lumaB = dot(rgbB, kLuma);\n"
            "    return (lumaB < lumaMin || lumaB > lumaMax) ? rgbA : rgbB;\n"
            "}\n"
            "#endif\n"
            "\n"
            "void main() {\n"
            "    vec2 uv = v_texcoord;\n"
            "#ifdef USE_FXAA\n"
            "    vec3 c = (u_fxaa > 0.5) ? FXAA(uv) : texture(u_ldrTex, uv).rgb;\n"
            "#else\n"
            "    vec3 c = texture(u_ldrTex, uv).rgb;\n"
            "#endif\n"
            "\n"
            "#ifdef USE_SHARPEN\n"
            "    if (u_sharpen > 0.0) {\n"
            "        vec3 n = texture(u_ldrTex, uv + vec2( u_texelSize.x, 0.0)).rgb\n"
            "               + texture(u_ldrTex, uv + vec2(-u_texelSize.x, 0.0)).rgb\n"
            "               + texture(u_ldrTex, uv + vec2(0.0,  u_texelSize.y)).rgb\n"
            "               + texture(u_ldrTex, uv + vec2(0.0, -u_texelSize.y)).rgb;\n"
            "        c += clamp(c - n * 0.25, vec3(-0.07), vec3(0.07)) * u_sharpen;\n"
            "    }\n"
            "#endif\n"
            "\n"
            "#ifdef USE_VIGNETTE\n"
            "    vec2 q = (uv - 0.5) * vec2(1.15, 1.0);\n"
            "    float vig = smoothstep(0.30, 0.80, length(q));\n"
            "    c *= 1.0 - u_vignette * vig * vig;\n"
            "#endif\n"
            "\n"
            "#if defined(USE_GRAIN) || defined(USE_DITHER)\n"
            "    vec2 p = gl_FragCoord.xy + fract(u_time) * vec2(113.0, 71.0);\n"
            "    float n1 = InterleavedGradientNoise(p);\n"
            "#ifdef USE_GRAIN\n"
            "    float l = dot(c, kLuma);\n"
            "    float grain = (n1 - 0.5) * u_grain * (1.0 - 0.6 * abs(l * 2.0 - 1.0));\n"
            "    c += grain;\n"
            "#endif\n"
            "#ifdef USE_DITHER\n"
            "    float n2 = InterleavedGradientNoise(p + vec2(19.19, 7.77));\n"
            "    float dither = (n1 + n2 - 1.0) * (1.0 / 255.0);\n"
            "    c += dither;\n"
            "#endif\n"
            "#endif\n"
            "\n"
            "    fragColor = vec4(clamp(c, 0.0, 1.0), 1.0);\n"
            "}\n";

        _setup(_vertex_code, _fragment_code, "PostFinalShaderGL3",
               6, _uniform_strings,
               0, nullptr,
               1, _texunit_pairs,
               5, _spec_pairs,
               1, _variant_defines);
    }
};

} // namespace Render
} // namespace Caver

#endif // CAVER_DESKTOP_EXPERIMENTAL

#endif // CAVER_RENDER_SHADER_GEN_EFFECTS_POST_FINAL_GLSL_H
