// ao_blur.glsl.gen.h - Generated from effects/ao_blur.glsl by gen_headers.py.
// THIS FILE IS GENERATED. EDITS WILL BE LOST.
#ifndef CAVER_RENDER_SHADER_GEN_EFFECTS_AO_BLUR_GLSL_H
#define CAVER_RENDER_SHADER_GEN_EFFECTS_AO_BLUR_GLSL_H

#ifdef CAVER_DESKTOP_EXPERIMENTAL

#include "caver/render/ShaderGL3.h"

namespace Caver {
namespace Render {

class AoBlurShaderGL3 : public ShaderGL3 {
public:
    enum Uniforms {
        U_INVPROJ,
        U_DIRECTION,
    };

    enum ShaderVariant {
        MODE_DEFAULT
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
            "u_direction",
        };
        static const char* const _variant_defines[] = {
            "",
        };
        static const TexUnitPair _texunit_pairs[] = {
            { "u_aoTex", 0 },
            { "u_depthTex", 1 },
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
            "// Depth-aware (bilateral) 9-tap blur: smooths SSAO jitter without bleeding across silhouettes.\n"
            "uniform sampler2D u_aoTex;     // texunit:0\n"
            "uniform sampler2D u_depthTex;  // texunit:1\n"
            "uniform mat4 u_invProj;\n"
            "uniform vec2 u_direction;      // (1/w, 0) or (0, 1/h)\n"
            "\n"
            "in vec2 v_texcoord;\n"
            "out vec4 fragColor;\n"
            "\n"
            "float LinZ(vec2 uv) {\n"
            "    vec4 p = u_invProj * vec4(0.0, 0.0, texture(u_depthTex, uv).r * 2.0 - 1.0, 1.0);\n"
            "    return abs(p.z / p.w);\n"
            "}\n"
            "\n"
            "void main() {\n"
            "    const float w[5] = float[5](0.2270, 0.1945, 0.1216, 0.0540, 0.0162);\n"
            "    float zc = LinZ(v_texcoord);\n"
            "    float tol = 0.040 * zc + 1.2;\n"
            "    float sum = texture(u_aoTex, v_texcoord).r * w[0];\n"
            "    float wsum = w[0];\n"
            "    for (int i = 1; i < 5; ++i) {\n"
            "        for (int s = -1; s <= 1; s += 2) {\n"
            "            vec2 uv = v_texcoord + u_direction * float(i * s) * 1.35;\n"
            "            float wi = w[i] * exp(-abs(LinZ(uv) - zc) / tol);\n"
            "            sum += texture(u_aoTex, uv).r * wi;\n"
            "            wsum += wi;\n"
            "        }\n"
            "    }\n"
            "    float a = sum / wsum;\n"
            "    fragColor = vec4(a, a, a, 1.0);\n"
            "}\n";

        _setup(_vertex_code, _fragment_code, "AoBlurShaderGL3",
               2, _uniform_strings,
               0, nullptr,
               2, _texunit_pairs,
               0, nullptr,
               1, _variant_defines);
    }
};

} // namespace Render
} // namespace Caver

#endif // CAVER_DESKTOP_EXPERIMENTAL

#endif // CAVER_RENDER_SHADER_GEN_EFFECTS_AO_BLUR_GLSL_H
