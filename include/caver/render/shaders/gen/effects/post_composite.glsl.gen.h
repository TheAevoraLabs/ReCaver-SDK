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
            "// Depth-aware AO and hue-preserving HDR resolve.\n"
            "\n"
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
            "#define USE_OCCLUSION\n"
            "#define main ResolveScene\n"
            "in vec2 v_texcoord;\n"
            "out vec4 fragColor;\n"
            "\n"
            "#ifdef USE_OCCLUSION\n"
            "// Half-resolution visibility is only valid on the same depth layer.\n"
            "// Fall back to full visibility at disocclusions and thin silhouettes.\n"
            "float EyeDepth(vec2 uv) {\n"
            "    float z = textureLod(u_depthTex, uv, 0.0).r * 2.0 - 1.0;\n"
            "    vec4 p = u_invProj * vec4(0.0, 0.0, z, 1.0);\n"
            "    return abs(p.z) / max(abs(p.w), 1e-6);\n"
            "}\n"
            "\n"
            "float Visibility(vec2 uv) {\n"
            "    vec2 cell = uv / u_aoTexelSize - 0.5;\n"
            "    vec2 f = fract(cell);\n"
            "    float center = EyeDepth(uv);\n"
            "    float tolerance = max(0.024 * center, 0.5);\n"
            "    float weight = 0.0;\n"
            "    float occlusion = 0.0;\n"
            "    for (int y = 0; y < 2; ++y)\n"
            "        for (int x = 0; x < 2; ++x) {\n"
            "            vec2 sampleUV = (floor(cell) + vec2(x,y) + 0.5) * u_aoTexelSize;\n"
            "            vec2 w = mix(1.0 - f, f, vec2(x,y));\n"
            "            float match = 1.0 - smoothstep(0.0, tolerance, abs(EyeDepth(sampleUV) - center));\n"
            "            float k = w.x * w.y * match;\n"
            "            weight += k;\n"
            "            occlusion += k * (1.0 - texture(u_aoTex, sampleUV).r);\n"
            "        }\n"
            "    return 1.0 - 0.65 * occlusion / max(weight, 0.25);\n"
            "}\n"
            "#endif\n"
            "\n"
            "vec3 SceneColor(vec2 uv) {\n"
            "#if defined(USE_WORLD_VIEWPORT) || defined(SCALED_SOURCE)\n"
            "#ifdef SCALED_SOURCE\n"
            "    if (u_worldScale == 1.0) return max(textureLod(u_sceneTex, uv, 0.0).rgb, vec3(0.0));\n"
            "#endif\n"
            "    // Match C++ integer extent, including odd screen sizes. A gentle cubic\n"
            "    // phase adjustment tightens bilinear reconstruction without negative lobes.\n"
            "    vec2 size = vec2(textureSize(u_sceneTex, 0));\n"
            "    vec2 activeSize = max(floor(size * u_worldScale), vec2(1.0));\n"
            "    vec2 p = uv * activeSize - 0.5;\n"
            "    vec2 f = fract(p);\n"
            "    p += 0.24 * (smoothstep(vec2(0.0), vec2(1.0), f) - f);\n"
            "    uv = (clamp(p, vec2(0.0), activeSize - 1.0) + 0.5) / size;\n"
            "#endif\n"
            "    return max(textureLod(u_sceneTex, uv, 0.0).rgb, vec3(0.0));\n"
            "}\n"
            "\n"
            "void main() {\n"
            "    vec2 uv = v_texcoord;\n"
            "    vec3 scene = SceneColor(uv);\n"
            "#ifdef USE_WORLD_VIEWPORT\n"
            "    // A narrow two-tap reconstruction only at high contrast. Stay in\n"
            "    // the viewport and avoid a separate display pass on Performance.\n"
            "    float luma = dot(scene, vec3(0.299, 0.587, 0.114));\n"
            "    vec2 gradient = vec2(dFdx(luma), dFdy(luma));\n"
            "    float contrast = max(abs(gradient.x), abs(gradient.y));\n"
            "    float edge = smoothstep(0.075, 0.26, contrast);\n"
            "    if (edge > 0.0) {\n"
            "        vec2 stepUV = 0.55 * gradient / (contrast * vec2(textureSize(u_sceneTex, 0)));\n"
            "        vec3 pair = SceneColor(uv + stepUV) + SceneColor(uv - stepUV);\n"
            "        scene = mix(scene, pair * 0.5, edge * 0.48);\n"
            "    }\n"
            "#endif\n"
            "    float peak = max(scene.r, max(scene.g, scene.b));\n"
            "#ifdef USE_OCCLUSION\n"
            "    if (u_aoEnabled > 0.5)\n"
            "        scene *= mix(Visibility(uv), 1.0, smoothstep(0.55, 1.0, peak));\n"
            "#endif\n"
            "    vec3 glow = texture(u_bloomTex, uv).rgb;\n"
            "    vec3 color = scene + glow * u_bloomIntensity;\n"
            "    // Independent shoulders keep ordinary coloured spill from scaling\n"
            "    // the other channels down. Restore colour ratios only in HDR cores,\n"
            "    // where stacked ribbons and particles would otherwise blow out white.\n"
            "    vec3 over = max(color - 0.78, vec3(0.0));\n"
            "    vec3 mapped = min(color, vec3(0.78)) + 0.22 * over / (0.22 + over);\n"
            "    float hottest = max(color.r, max(color.g, color.b));\n"
            "    float core = smoothstep(1.30, 2.2, hottest);\n"
            "    float ceiling = max(mapped.r, max(mapped.g, mapped.b));\n"
            "    vec3 hue = color * (ceiling / max(1.0, hottest));\n"
            "    color = mix(mapped, hue, 0.87 * core);\n"
            "    fragColor = vec4(color, 1.0);\n"
            "}\n"
            "#undef main\n"
            "\n"
            "void main() {\n"
            "    if (u_debugView == 1) {\n"
            "        float ao = u_aoEnabled > 0.5 ? Visibility(v_texcoord) : 1.0;\n"
            "        fragColor = vec4(vec3(ao), 1.0);\n"
            "    } else if (u_debugView == 2) {\n"
            "        vec3 bloom = texture(u_bloomTex, v_texcoord).rgb;\n"
            "        fragColor = vec4(min(bloom * u_bloomIntensity * 4.0, vec3(1.0)), 1.0);\n"
            "    } else {\n"
            "        ResolveScene();\n"
            "    }\n"
            "}\n";

        _setup(_vertex_code, _fragment_code, "PostCompositeShaderGL3",
               14, _uniform_strings,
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
