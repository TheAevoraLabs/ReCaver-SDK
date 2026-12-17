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
            "// Directional FXAA and bounded sharpening.\n"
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
            "const vec3 Luma = vec3(0.299, 0.587, 0.114);\n"
            "\n"
            "vec3 ReadDisplay(vec2 offset) {\n"
            "    return textureLod(u_ldrTex, v_texcoord + offset * u_texelSize, 0.0).rgb;\n"
            "}\n"
            "\n"
            "void main() {\n"
            "    vec3 center = ReadDisplay(vec2(0));\n"
            "    vec3 nw = ReadDisplay(vec2(-1, -1));\n"
            "    vec3 ne = ReadDisplay(vec2( 1, -1));\n"
            "    vec3 sw = ReadDisplay(vec2(-1,  1));\n"
            "    vec3 se = ReadDisplay(vec2( 1,  1));\n"
            "    vec4 l = vec4(dot(nw, Luma), dot(ne, Luma), dot(sw, Luma), dot(se, Luma));\n"
            "    float middle = dot(center, Luma);\n"
            "    float low = min(middle, min(min(l.x, l.y), min(l.z, l.w)));\n"
            "    float high = max(middle, max(max(l.x, l.y), max(l.z, l.w)));\n"
            "    float range = high - low;\n"
            "    float threshold = max(0.022, 0.09 * high);\n"
            "    // Fade in directional FXAA as a moving edge crosses the threshold.\n"
            "    float blend = smoothstep(threshold, threshold * 2.0, range) * u_fxaa;\n"
            "    vec3 color = center;\n"
            "    if (blend > 0.0) {\n"
            "        vec2 axis = vec2(l.z + l.w - l.x - l.y, l.x + l.z - l.y - l.w);\n"
            "        float reduce = max(dot(l, vec4(0.03125)), 0.0078125);\n"
            "        axis = clamp(axis / (min(abs(axis.x), abs(axis.y)) + reduce), -6.0, 6.0);\n"
            "        vec3 nearPair = 0.5 * (ReadDisplay(axis / 6.0) + ReadDisplay(-axis / 6.0));\n"
            "        vec3 farPair = 0.5 * (ReadDisplay(axis * 0.5) + ReadDisplay(-axis * 0.5));\n"
            "        vec3 wide = 0.5 * (nearPair + farPair);\n"
            "        float y = dot(wide, Luma);\n"
            "        float outside = max(low - y, y - high);\n"
            "        float reject = smoothstep(-0.1 * range, 0.0, outside);\n"
            "        color = mix(center, mix(wide, nearPair, reject), blend);\n"
            "    }\n"
            "#ifdef USE_SHARPEN\n"
            "    // Reuse the footprint. Restore painted detail only away from hard\n"
            "    // silhouettes and bound each channel to the observed neighbourhood.\n"
            "    vec3 lo = min(center, min(min(nw, ne), min(sw, se)));\n"
            "    vec3 hi = max(center, max(max(nw, ne), max(sw, se)));\n"
            "    vec3 detail = center - (nw + ne + sw + se) * 0.25;\n"
            "    color = clamp(color + detail * u_sharpen * (1.0 - blend), lo, hi);\n"
            "#endif\n"
            "    fragColor = vec4(clamp(color, 0.0, 1.0), 1.0);\n"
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
