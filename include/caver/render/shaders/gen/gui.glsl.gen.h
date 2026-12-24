// gui.glsl.gen.h - Generated from gui.glsl by gen_headers.py.
// THIS FILE IS GENERATED. EDITS WILL BE LOST.
#ifndef CAVER_RENDER_SHADER_GEN_GUI_GLSL_H
#define CAVER_RENDER_SHADER_GEN_GUI_GLSL_H

#ifdef CAVER_DESKTOP_EXPERIMENTAL

#include "caver/render/ShaderGL3.h"

namespace Caver {
namespace Render {

class GuiShaderGL3 : public ShaderGL3 {
public:
    enum Uniforms {
        MVPMATRIX,
        U_COLOR,
        U_ALPHA,
        U_PRISM_MATERIAL,
    };

    enum ShaderVariant {
        MODE_DEFAULT
    };

    enum Specializations : uint64_t {
        USE_VARYING_COLOR = (uint64_t(1) << 0),
        USE_TEXTURE = (uint64_t(1) << 1),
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
            "mvpMatrix",
            "u_color",
            "u_alpha",
            "u_prism_material",
        };
        static const char* const _variant_defines[] = {
            "",
        };
        static const TexUnitPair _texunit_pairs[] = {
            { "u_texture", 0 },
        };
        static const Specialization _spec_pairs[] = {
            { "USE_VARYING_COLOR", false },
            { "USE_TEXTURE", false },
        };
        static const char _vertex_code[] =
            "layout(location = 0) in vec3 a_position;\n"
            "layout(location = 1) in vec4 a_color;\n"
            "layout(location = 2) in vec2 a_texcoord;\n"
            "\n"
            "uniform mat4 mvpMatrix;\n"
            "\n"
            "#ifdef USE_VARYING_COLOR\n"
            "out vec4 v_color;\n"
            "#endif\n"
            "#ifdef USE_TEXTURE\n"
            "out vec2 v_texcoord;\n"
            "#endif\n"
            "\n"
            "void main() {\n"
            "    gl_Position = mvpMatrix * vec4(a_position, 1.0);\n"
            "#ifdef USE_VARYING_COLOR\n"
            "    v_color = a_color;\n"
            "#endif\n"
            "#ifdef USE_TEXTURE\n"
            "    v_texcoord = a_texcoord;\n"
            "#endif\n"
            "}\n"
            "\n";

        static const char _fragment_code[] =
            "uniform vec4 u_color;\n"
            "uniform float u_alpha;\n"
            "// 0: legacy. Explicit bits: 1 = material, 2 = straight input,\n"
            "// 4 = soft response, 8 = opaque. Additive compositing uses the\n"
            "// ordinary associated source and a different fixed blend state.\n"
            "uniform int u_prism_material;\n"
            "uniform sampler2D u_texture; // texunit:0\n"
            "\n"
            "#ifdef USE_VARYING_COLOR\n"
            "in vec4 v_color;\n"
            "#endif\n"
            "#ifdef USE_TEXTURE\n"
            "in vec2 v_texcoord;\n"
            "#endif\n"
            "\n"
            "out vec4 fragColor;\n"
            "\n"
            "void main() {\n"
            "    vec4 c = vec4(1.0);\n"
            "#ifdef USE_TEXTURE\n"
            "    c = texture(u_texture, v_texcoord);\n"
            "#endif\n"
            "#ifdef USE_VARYING_COLOR\n"
            "    c *= v_color;\n"
            "#else\n"
            "    c *= u_color;\n"
            "#endif\n"
            "    if (u_prism_material == 0) {\n"
            "        // Legacy GUI retains its established color/opacity convention.\n"
            "        c.rgb *= u_alpha;\n"
            "        c.a *= u_alpha;\n"
            "        fragColor = c;\n"
            "    } else if ((u_prism_material & 8) != 0) {\n"
            "        // Opaque mode is reserved for opaque content, not a fade.\n"
            "        fragColor = vec4(c.rgb, 1.0);\n"
            "    } else {\n"
            "        // Explicit draws output associated RGB exactly once. Soft\n"
            "        // applies a second, deliberately artistic coverage response.\n"
            "        float coverage = c.a * u_alpha;\n"
            "        vec3 p = c.rgb * u_alpha;\n"
            "        if ((u_prism_material & 2) != 0)\n"
            "            p *= c.a;\n"
            "        if ((u_prism_material & 4) != 0)\n"
            "            p *= coverage;\n"
            "        fragColor = vec4(p, coverage);\n"
            "    }\n"
            "}\n";

        _setup(_vertex_code, _fragment_code, "GuiShaderGL3",
               4, _uniform_strings,
               0, nullptr,
               1, _texunit_pairs,
               2, _spec_pairs,
               1, _variant_defines);
    }
};

} // namespace Render
} // namespace Caver

#endif // CAVER_DESKTOP_EXPERIMENTAL

#endif // CAVER_RENDER_SHADER_GEN_GUI_GLSL_H
