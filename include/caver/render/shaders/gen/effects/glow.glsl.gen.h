// glow.glsl.gen.h - Generated from effects/glow.glsl by gen_headers.py.
// THIS FILE IS GENERATED. EDITS WILL BE LOST.
#ifndef CAVER_RENDER_SHADER_GEN_EFFECTS_GLOW_GLSL_H
#define CAVER_RENDER_SHADER_GEN_EFFECTS_GLOW_GLSL_H

#ifdef CAVER_DESKTOP_EXPERIMENTAL

#include "caver/render/ShaderGL3.h"

namespace Caver {
namespace Render {

class GlowShaderGL3 : public ShaderGL3 {
public:
    enum Uniforms {
        U_TEXELSIZE,
        U_THRESHOLD,
        U_KNEE,
        U_SCATTER,
        U_WORLDSCALE,
    };

    enum ShaderVariant {
        MODE_PREFILTER_KARIS,
        MODE_FILTER_FAST,
        MODE_DOWNSAMPLE,
        MODE_UPSAMPLE
    };

    enum Specializations : uint64_t {
        USE_DUAL_UPSAMPLE = (uint64_t(1) << 0),
    };

    static constexpr uint64_t kDefaultSpecializations = uint64_t(0ULL);

    inline bool Bind(ShaderVariant p_variant = MODE_PREFILTER_KARIS, uint64_t p_specialization = kDefaultSpecializations) {
        return _bind_shader(static_cast<int>(p_variant), p_specialization);
    }

    inline GL3Int GetUniform(Uniforms p_uniform, ShaderVariant p_variant = MODE_PREFILTER_KARIS, uint64_t p_specialization = kDefaultSpecializations) {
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
            "u_threshold",
            "u_knee",
            "u_scatter",
            "u_worldScale",
        };
        static const char* const _variant_defines[] = {
            "#define MODE_PREFILTER_KARIS",
            "#define MODE_FILTER_FAST",
            "#define MODE_DOWNSAMPLE",
            "#define MODE_UPSAMPLE",
        };
        static const TexUnitPair _texunit_pairs[] = {
            { "u_sourceTex", 0 },
            { "u_highTex", 1 },
        };
        static const Specialization _spec_pairs[] = {
            { "USE_DUAL_UPSAMPLE", false },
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
            "// Bloom / Glow pyramid:\n"
            "//   MODE_PREFILTER_KARIS : 13-tap Karis-weighted downsample + soft-knee threshold\n"
            "//   MODE_FILTER_FAST     : 5-tap dual-filter prefilter (Godot-style fast path)\n"
            "//   MODE_DOWNSAMPLE      : 13-tap Call-of-Duty downsample (or 5-tap dual-filter)\n"
            "//   MODE_UPSAMPLE        : 3x3 tent upsample blended with u_highTex (or 8-tap dual-filter upsample)\n"
            "uniform sampler2D u_sourceTex; // texunit:0\n"
            "uniform sampler2D u_highTex;   // texunit:1\n"
            "uniform vec2 u_texelSize;\n"
            "uniform float u_threshold;\n"
            "uniform float u_knee;\n"
            "uniform float u_scatter;\n"
            "\n"
            "in vec2 v_texcoord;\n"
            "out vec4 fragColor;\n"
            "\n"
            "vec3 S(vec2 o) {\n"
            "    vec3 v = texture(u_sourceTex, v_texcoord + o * u_texelSize).rgb;\n"
            "    if (any(isnan(v)) || any(isinf(v)))\n"
            "        return vec3(0.0);\n"
            "    return clamp(v, vec3(0.0), vec3(32.0));\n"
            "}\n"
            "#ifdef USE_WORLD_VIEWPORT\n"
            "uniform float u_worldScale;\n"
            "vec3 SampleBloomSource(vec2 uv, vec2 offset) {\n"
            "    vec2 size = vec2(textureSize(u_sourceTex, 0));\n"
            "    vec2 activeSize = max(floor(size * u_worldScale), vec2(1.0));\n"
            "    return textureLod(u_sourceTex, clamp(uv * activeSize + offset, vec2(0.5),\n"
            "                                         activeSize - 0.5) / size, 0.0).rgb;\n"
            "}\n"
            "#endif\n"
            "\n"
            "float KarisWeight(vec3 c) { return 1.0 / (1.0 + dot(c, vec3(0.2126, 0.7152, 0.0722))); }\n"
            "\n"
            "void main() {\n"
            "#ifdef MODE_PREFILTER_KARIS\n"
            "    vec3 a = S(vec2(-2.0,  2.0)), b = S(vec2(0.0,  2.0)), c = S(vec2(2.0,  2.0));\n"
            "    vec3 d = S(vec2(-2.0,  0.0)), e = S(vec2(0.0,  0.0)), f = S(vec2(2.0,  0.0));\n"
            "    vec3 g = S(vec2(-2.0, -2.0)), h = S(vec2(0.0, -2.0)), i = S(vec2(2.0, -2.0));\n"
            "    vec3 j = S(vec2(-1.0,  1.0)), k = S(vec2(1.0,  1.0));\n"
            "    vec3 l = S(vec2(-1.0, -1.0)), m = S(vec2(1.0, -1.0));\n"
            "\n"
            "    vec3 g0 = (a + b + d + e) * 0.25;\n"
            "    vec3 g1 = (b + c + e + f) * 0.25;\n"
            "    vec3 g2 = (d + e + g + h) * 0.25;\n"
            "    vec3 g3 = (e + f + h + i) * 0.25;\n"
            "    vec3 g4 = (j + k + l + m) * 0.25;\n"
            "    float w0 = 0.125 * KarisWeight(g0);\n"
            "    float w1 = 0.125 * KarisWeight(g1);\n"
            "    float w2 = 0.125 * KarisWeight(g2);\n"
            "    float w3 = 0.125 * KarisWeight(g3);\n"
            "    float w4 = 0.500 * KarisWeight(g4);\n"
            "    vec3 color = (g0 * w0 + g1 * w1 + g2 * w2 + g3 * w3 + g4 * w4) / (w0 + w1 + w2 + w3 + w4);\n"
            "\n"
            "    float peak = max(color.r, max(color.g, color.b));\n"
            "    float knee = max(u_knee, 0.0001);\n"
            "    float soft = clamp(peak - u_threshold + knee, 0.0, 2.0 * knee);\n"
            "    soft = (soft * soft) / (4.0 * knee);\n"
            "    float contribution = max(soft, peak - u_threshold);\n"
            "    fragColor = vec4(color * (contribution / max(peak, 0.0001)), 1.0);\n"
            "#endif\n"
            "\n"
            "#ifdef MODE_FILTER_FAST\n"
            "    // Dual-filtering 5-tap prefilter (adapted from Godot 4.7.2-stable glow.glsl)\n"
            "#ifdef USE_WORLD_VIEWPORT\n"
            "    vec3 color = SampleBloomSource(v_texcoord, vec2(0.0)) * 4.0;\n"
            "    color += SampleBloomSource(v_texcoord, vec2(-0.5, -0.5));\n"
            "    color += SampleBloomSource(v_texcoord, vec2( 0.5,  0.5));\n"
            "    color += SampleBloomSource(v_texcoord, vec2(-0.5,  0.5));\n"
            "    color += SampleBloomSource(v_texcoord, vec2( 0.5, -0.5));\n"
            "#else\n"
            "    vec2 half_pixel = u_texelSize * 0.5;\n"
            "    vec3 color = textureLod(u_sourceTex, v_texcoord, 0.0).rgb * 4.0;\n"
            "    color += textureLod(u_sourceTex, v_texcoord - half_pixel, 0.0).rgb;\n"
            "    color += textureLod(u_sourceTex, v_texcoord + half_pixel, 0.0).rgb;\n"
            "    color += textureLod(u_sourceTex, v_texcoord - vec2(half_pixel.x, -half_pixel.y), 0.0).rgb;\n"
            "    color += textureLod(u_sourceTex, v_texcoord + vec2(half_pixel.x, -half_pixel.y), 0.0).rgb;\n"
            "#endif\n"
            "    color /= 8.0;\n"
            "\n"
            "    float peak = max(color.r, max(color.g, color.b));\n"
            "    float knee = max(u_knee, 0.0001);\n"
            "    float soft = clamp(peak - u_threshold + knee, 0.0, 2.0 * knee);\n"
            "    soft = (soft * soft) / (4.0 * knee);\n"
            "    float contribution = max(soft, peak - u_threshold);\n"
            "    fragColor = vec4(color * (contribution / max(peak, 0.0001)), 1.0);\n"
            "#endif\n"
            "\n"
            "#ifdef MODE_DOWNSAMPLE\n"
            "    vec3 a = S(vec2(-2.0,  2.0)), b = S(vec2(0.0,  2.0)), c = S(vec2(2.0,  2.0));\n"
            "    vec3 d = S(vec2(-2.0,  0.0)), e = S(vec2(0.0,  0.0)), f = S(vec2(2.0,  0.0));\n"
            "    vec3 g = S(vec2(-2.0, -2.0)), h = S(vec2(0.0, -2.0)), i = S(vec2(2.0, -2.0));\n"
            "    vec3 j = S(vec2(-1.0,  1.0)), k = S(vec2(1.0,  1.0));\n"
            "    vec3 l = S(vec2(-1.0, -1.0)), m = S(vec2(1.0, -1.0));\n"
            "    vec3 r = e * 0.125;\n"
            "    r += (a + c + g + i) * 0.03125;\n"
            "    r += (b + d + f + h) * 0.0625;\n"
            "    r += (j + k + l + m) * 0.125;\n"
            "    fragColor = vec4(r, 1.0);\n"
            "#endif\n"
            "\n"
            "#ifdef MODE_UPSAMPLE\n"
            "#ifdef USE_DUAL_UPSAMPLE\n"
            "    vec2 half_pixel = u_texelSize * 0.5;\n"
            "    vec3 color = textureLod(u_sourceTex, v_texcoord + vec2(-half_pixel.x * 2.0, 0.0), 0.0).rgb;\n"
            "    color += textureLod(u_sourceTex, v_texcoord + vec2(-half_pixel.x, half_pixel.y), 0.0).rgb * 2.0;\n"
            "    color += textureLod(u_sourceTex, v_texcoord + vec2(0.0, half_pixel.y * 2.0), 0.0).rgb;\n"
            "    color += textureLod(u_sourceTex, v_texcoord + vec2(half_pixel.x, half_pixel.y), 0.0).rgb * 2.0;\n"
            "    color += textureLod(u_sourceTex, v_texcoord + vec2(half_pixel.x * 2.0, 0.0), 0.0).rgb;\n"
            "    color += textureLod(u_sourceTex, v_texcoord + vec2(half_pixel.x, -half_pixel.y), 0.0).rgb * 2.0;\n"
            "    color += textureLod(u_sourceTex, v_texcoord + vec2(0.0, -half_pixel.y * 2.0), 0.0).rgb;\n"
            "    color += textureLod(u_sourceTex, v_texcoord + vec2(-half_pixel.x, -half_pixel.y), 0.0).rgb * 2.0;\n"
            "    fragColor = vec4(color / 12.0, 1.0);\n"
            "#else\n"
            "    vec2 t = u_texelSize;\n"
            "    vec3 a = texture(u_sourceTex, v_texcoord + vec2(-t.x,  t.y)).rgb;\n"
            "    vec3 b = texture(u_sourceTex, v_texcoord + vec2( 0.0,  t.y)).rgb;\n"
            "    vec3 c = texture(u_sourceTex, v_texcoord + vec2( t.x,  t.y)).rgb;\n"
            "    vec3 d = texture(u_sourceTex, v_texcoord + vec2(-t.x,  0.0)).rgb;\n"
            "    vec3 e = texture(u_sourceTex, v_texcoord).rgb;\n"
            "    vec3 f = texture(u_sourceTex, v_texcoord + vec2( t.x,  0.0)).rgb;\n"
            "    vec3 g = texture(u_sourceTex, v_texcoord + vec2(-t.x, -t.y)).rgb;\n"
            "    vec3 h = texture(u_sourceTex, v_texcoord + vec2( 0.0, -t.y)).rgb;\n"
            "    vec3 i = texture(u_sourceTex, v_texcoord + vec2( t.x, -t.y)).rgb;\n"
            "    vec3 up = (e * 4.0 + (b + d + f + h) * 2.0 + (a + c + g + i)) * (1.0 / 16.0);\n"
            "    vec3 high = texture(u_highTex, v_texcoord).rgb;\n"
            "    fragColor = vec4(mix(high, up, u_scatter), 1.0);\n"
            "#endif\n"
            "#endif\n"
            "}\n";

        _setup(_vertex_code, _fragment_code, "GlowShaderGL3",
               5, _uniform_strings,
               0, nullptr,
               2, _texunit_pairs,
               1, _spec_pairs,
               4, _variant_defines);
    }
};

} // namespace Render
} // namespace Caver

#endif // CAVER_DESKTOP_EXPERIMENTAL

#endif // CAVER_RENDER_SHADER_GEN_EFFECTS_GLOW_GLSL_H
