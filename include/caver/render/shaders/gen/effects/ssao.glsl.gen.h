// ssao.glsl.gen.h - Generated from effects/ssao.glsl by gen_headers.py.
// THIS FILE IS GENERATED. EDITS WILL BE LOST.
#ifndef CAVER_RENDER_SHADER_GEN_EFFECTS_SSAO_GLSL_H
#define CAVER_RENDER_SHADER_GEN_EFFECTS_SSAO_GLSL_H

#ifdef CAVER_DESKTOP_EXPERIMENTAL

#include "caver/render/ShaderGL3.h"

namespace Caver {
namespace Render {

class SsaoShaderGL3 : public ShaderGL3 {
public:
    enum Uniforms {
        U_TEXSIZE,
        U_RADIUS,
        U_INTENSITY,
        U_TIME,
        U_INVPROJ,
        U_POWER,
    };

    enum ShaderVariant {
        MODE_DEFAULT
    };

    enum Specializations : uint64_t {
        USE_AO_GTAO = (uint64_t(1) << 0),
        USE_AO_S4AO_LOW = (uint64_t(1) << 1),
        USE_AO_S4AO_MED = (uint64_t(1) << 2),
        USE_AO_S4AO_MEGA = (uint64_t(1) << 3),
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
            "u_texSize",
            "u_radius",
            "u_intensity",
            "u_time",
            "u_invProj",
            "u_power",
        };
        static const char* const _variant_defines[] = {
            "",
        };
        static const TexUnitPair _texunit_pairs[] = {
            { "u_depthTex", 0 },
        };
        static const Specialization _spec_pairs[] = {
            { "USE_AO_GTAO", true },
            { "USE_AO_S4AO_LOW", false },
            { "USE_AO_S4AO_MED", false },
            { "USE_AO_S4AO_MEGA", false },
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
            "uniform sampler2D u_depthTex; // texunit:0\n"
            "uniform vec2  u_texSize;\n"
            "uniform float u_radius;\n"
            "uniform float u_intensity;\n"
            "uniform float u_time;\n"
            "uniform mat4  u_invProj;\n"
            "uniform float u_power;\n"
            "\n"
            "in vec2 v_texcoord;\n"
            "out vec4 fragColor;\n"
            "\n"
            "#if defined(USE_AO_S4AO_LOW) || defined(USE_AO_S4AO_MED)\n"
            "// s4ao_inc.glsl - Adapted from Godot Engine 4.7.2-stable (drivers/gles3/shaders/s4ao_inc.glsl).\n"
            "// Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md).\n"
            "// Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.\n"
            "// S4AO (Stupid Simple Screen Space Ambient Occlusion) - Jonathan Dummer (O1S)\n"
            "// Licensed under the MIT License.\n"
            "\n"
            "#if defined(USE_AO_S4AO_LOW) || defined(USE_SSAO_LOW)\n"
            "const int s4ao_sample_width = 2;\n"
            "#elif defined(USE_AO_S4AO_HIGH) || defined(USE_SSAO_HIGH)\n"
            "const int s4ao_sample_width = 6;\n"
            "#else\n"
            "const int s4ao_sample_width = 4;\n"
            "#endif\n"
            "const int s4ao_notch_01 = int(s4ao_sample_width > 3);\n"
            "const float s4ao_sample_mid = (float(s4ao_sample_width) - 1.0) * 0.50001;\n"
            "#if defined(USE_AO_S4AO_LOW) || defined(USE_SSAO_LOW)\n"
            "const float s4ao_inv_half_width = 1.0 / s4ao_sample_mid;\n"
            "#else\n"
            "const float s4ao_inv_half_width = 1.7 / s4ao_sample_mid;\n"
            "#endif\n"
            "const float s4ao_average_samples = 1.0 / float(s4ao_sample_width * s4ao_sample_width - 4 * s4ao_notch_01);\n"
            "const float s4ao_falloff_frac = 0.25;\n"
            "\n"
            "float s4ao(sampler2D depth_tex, vec2 UV, float radius_frac, float intensity, vec2 prn_UV) {\n"
            "	float depth = texture(depth_tex, UV).r;\n"
            "	if (depth > 0.999) {\n"
            "		return 1.0;\n"
            "	}\n"
            "	float radius = max(1e-4, depth * radius_frac);\n"
            "	float inv_falloff = 1.0 / max(1e-4, depth * s4ao_falloff_frac);\n"
            "	vec2 rcos = (s4ao_inv_half_width * radius) * vec2(0.5, fract(dot(UV, prn_UV)) - 0.5);\n"
            "	vec2 rsin = rcos.yx * vec2(-1.0, 1.0);\n"
            "	float occlusion = 0.0;\n"
            "	vec2 base_duv = -s4ao_sample_mid * rsin;\n"
            "	for (int j = s4ao_sample_width; --j >= 0;) {\n"
            "#if defined(USE_AO_S4AO_LOW) || defined(USE_SSAO_LOW)\n"
            "		vec2 duv = -s4ao_sample_mid * rcos + base_duv;\n"
            "		for (int i = s4ao_sample_width; --i >= 0;) {\n"
            "#else\n"
            "		int o = int((j <= 0) || (j >= (s4ao_sample_width - 1)));\n"
            "		vec2 duv = (float(o) - s4ao_sample_mid) * rcos + base_duv;\n"
            "		for (int i = s4ao_sample_width - o - o; --i >= 0;) {\n"
            "#endif\n"
            "			float dz = texture(depth_tex, UV + duv).r - depth;\n"
            "			float validity = smoothstep(1.0, 0.0, dz * inv_falloff);\n"
            "			occlusion += normalize(vec3(duv, dz)).z * validity;\n"
            "			duv += rcos;\n"
            "		}\n"
            "		base_duv += rsin;\n"
            "	}\n"
            "	occlusion *= intensity * s4ao_average_samples;\n"
            "	occlusion = clamp(1.0 - occlusion, 0.0, 1.0);\n"
            "	return occlusion * occlusion;\n"
            "}\n"
            "\n"
            "void main() {\n"
            "    vec2 prn_UV = vec2(u_texSize.x * 0.61803399, u_texSize.y * 0.38196601);\n"
            "    float ao = s4ao(u_depthTex, v_texcoord, u_radius, u_intensity, prn_UV);\n"
            "    ao = pow(ao, u_power);\n"
            "    fragColor = vec4(ao, ao, ao, 1.0);\n"
            "}\n"
            "\n"
            "#elif defined(USE_AO_S4AO_MEGA)\n"
            "// s4ao_mega_inc.glsl - Adapted from Godot Engine 4.7.2-stable (drivers/gles3/shaders/s4ao_mega_inc.glsl).\n"
            "// Copyright (c) 2014-present Godot Engine contributors (see AUTHORS.md).\n"
            "// Copyright (c) 2007-2014 Juan Linietsky, Ariel Manzur.\n"
            "// S4AO (Stupid Simple Screen Space Ambient Occlusion) - Jonathan Dummer (O1S)\n"
            "// Licensed under the MIT License.\n"
            "\n"
            "#if defined(USE_AO_S4AO_MEGA) || defined(USE_SSAO_MEGA)\n"
            "const int s4ao_rings = 4;\n"
            "const int s4ao_samps[4] = int[4](24, 18, 12, 6);\n"
            "#else\n"
            "const int s4ao_rings = 3;\n"
            "const int s4ao_samps[4] = int[4](15, 10, 5, 1);\n"
            "#endif\n"
            "const float s4ao_mega_average_samples = 1.0 / float(s4ao_samps[0] + s4ao_samps[1] * int(s4ao_rings > 1) + s4ao_samps[2] * int(s4ao_rings > 2) + s4ao_samps[3] * int(s4ao_rings > 3));\n"
            "const float s4ao_mega_falloff_frac = 0.25;\n"
            "\n"
            "float s4ao_mega(sampler2D depth_tex, vec2 UV, float radius_frac, float intensity, vec2 prn_UV) {\n"
            "	float depth = texture(depth_tex, UV).r;\n"
            "	if (depth > 0.999) {\n"
            "		return 1.0;\n"
            "	}\n"
            "	float inv_falloff = 1.0 / max(1e-4, depth * s4ao_mega_falloff_frac);\n"
            "	float r01 = fract(dot(UV, prn_UV));\n"
            "	vec2 rcos = vec2(r01 - 0.5, 2.0 * (r01 - r01 * r01)) * (2.0 * depth * radius_frac);\n"
            "	vec2 rsin = rcos.yx * vec2(-1.0, 1.0);\n"
            "	float occlusion = 0.0;\n"
            "	float ring_shrink = 0.75;\n"
            "	for (int r = 0; r < s4ao_rings; ++r) {\n"
            "		float dt = 6.283185307 / float(s4ao_samps[r]);\n"
            "		float t = float(r & 1) * 0.5 * dt;\n"
            "		for (int s = 0; s < s4ao_samps[r]; ++s) {\n"
            "			vec2 duv = cos(t) * rcos + sin(t) * rsin;\n"
            "			float dz = texture(depth_tex, UV + duv).r - depth;\n"
            "			occlusion += normalize(vec3(duv, dz)).z * smoothstep(1.0, 0.0, dz * inv_falloff);\n"
            "			t += dt;\n"
            "		}\n"
            "		rcos *= ring_shrink;\n"
            "		rsin *= ring_shrink;\n"
            "	}\n"
            "	occlusion *= intensity * s4ao_mega_average_samples;\n"
            "	occlusion = 1.0 - clamp(occlusion, 0.0, 1.0);\n"
            "	return occlusion * occlusion;\n"
            "}\n"
            "\n"
            "void main() {\n"
            "    vec2 prn_UV = vec2(u_texSize.x * 0.61803399, u_texSize.y * 0.38196601);\n"
            "    float ao = s4ao_mega(u_depthTex, v_texcoord, u_radius, u_intensity, prn_UV);\n"
            "    ao = pow(ao, u_power);\n"
            "    fragColor = vec4(ao, ao, ao, 1.0);\n"
            "}\n"
            "\n"
            "#else // USE_AO_GTAO (Alchemy-style normal-oriented AO)\n"
            "\n"
            "const int   kSamples       = 20;\n"
            "const float kBiasBase      = 0.16;\n"
            "const float kBiasGround    = 0.14;\n"
            "const float kGroundBoost   = 1.45;\n"
            "const float kGroundRadius  = 1.25;\n"
            "const float kSmallRadius   = 0.55;\n"
            "const float kSmallStrength = 0.50;\n"
            "\n"
            "float IGN(vec2 p) { return fract(52.9829189 * fract(dot(p, vec2(0.06711056, 0.00583715)))); }\n"
            "\n"
            "vec3 ViewPos(vec2 uv, float d) {\n"
            "    vec4 p = u_invProj * vec4(uv * 2.0 - 1.0, d * 2.0 - 1.0, 1.0);\n"
            "    return p.xyz / p.w;\n"
            "}\n"
            "vec3 FetchPos(vec2 uv) { return ViewPos(uv, texture(u_depthTex, uv).r); }\n"
            "\n"
            "vec3 ReconstructNormal(vec2 uv, vec3 P, vec2 px) {\n"
            "    vec3 dx1 = dFdx(P);\n"
            "    vec3 dy1 = dFdy(P);\n"
            "    vec3 pl = FetchPos(uv - vec2(px.x, 0.0));\n"
            "    vec3 pr = FetchPos(uv + vec2(px.x, 0.0));\n"
            "    vec3 pd = FetchPos(uv - vec2(0.0, px.y));\n"
            "    vec3 pu = FetchPos(uv + vec2(0.0, px.y));\n"
            "    vec3 dx2 = (abs(pr.z - P.z) < abs(P.z - pl.z)) ? (pr - P) : (P - pl);\n"
            "    vec3 dy2 = (abs(pu.z - P.z) < abs(P.z - pd.z)) ? (pu - P) : (P - pd);\n"
            "    vec3 dx = (abs(dx1.z) < 25.0) ? dx1 : dx2;\n"
            "    vec3 dy = (abs(dy1.z) < 25.0) ? dy1 : dy2;\n"
            "    vec3 n = cross(dx, dy);\n"
            "    float l = length(n);\n"
            "    n = (l > 1e-6) ? n / l : vec3(0.0, 0.0, 1.0);\n"
            "    return (n.z < 0.0) ? -n : n;\n"
            "}\n"
            "\n"
            "void main() {\n"
            "    float depth = texture(u_depthTex, v_texcoord).r;\n"
            "    if (depth > 0.999) { fragColor = vec4(1.0); return; }\n"
            "\n"
            "    vec2 px = 1.0 / u_texSize;\n"
            "    float aspect = u_texSize.y / u_texSize.x;\n"
            "    vec3 P = ViewPos(v_texcoord, depth);\n"
            "    vec3 N = ReconstructNormal(v_texcoord, P, px);\n"
            "\n"
            "    float isGround = smoothstep(0.45, 0.80, N.y);\n"
            "\n"
            "    float worldPerUV = length(ViewPos(v_texcoord + vec2(0.0, 0.01), depth) - P) / 0.01;\n"
            "    float jitter = IGN(gl_FragCoord.xy);\n"
            "\n"
            "    float behind = 0.0;\n"
            "    float R0 = u_radius * worldPerUV;\n"
            "    for (int k = 0; k < 8; ++k) {\n"
            "        float a = (float(k) + jitter) * 0.7853982;\n"
            "        vec2 o = vec2(cos(a), sin(a)) * u_radius * 2.5;\n"
            "        o.x *= aspect;\n"
            "        vec3 S = FetchPos(v_texcoord + o);\n"
            "        behind += step(dot(S - P, N), -1.2 * R0);\n"
            "    }\n"
            "    float smallness = smoothstep(0.30, 0.70, behind / 8.0) * (1.0 - isGround);\n"
            "\n"
            "    float ruv = u_radius * mix(1.0, kGroundRadius, isGround) * mix(1.0, kSmallRadius, smallness);\n"
            "    float Rw  = max(ruv * worldPerUV, 1e-4);\n"
            "    float strength = u_intensity * mix(1.0, kGroundBoost, isGround) * mix(1.0, kSmallStrength, smallness);\n"
            "    float bias = mix(kBiasBase, kBiasGround, isGround);\n"
            "\n"
            "    float occ = 0.0;\n"
            "    for (int i = 0; i < kSamples; ++i) {\n"
            "        float fi = float(i) + 0.5;\n"
            "        float rr = sqrt(fi / float(kSamples));\n"
            "        float th = fi * 2.39996323 + jitter * 6.2831853;\n"
            "        vec2 off = vec2(cos(th), sin(th)) * rr * ruv;\n"
            "        off.x *= aspect;\n"
            "        vec3 v = FetchPos(v_texcoord + off) - P;\n"
            "        float vv = dot(v, v);\n"
            "        float cosA = dot(v, N) * inversesqrt(max(vv, 1e-12));\n"
            "        float fall = 1.0 - clamp(vv / (Rw * Rw), 0.0, 1.0);\n"
            "        occ += max(cosA - bias, 0.0) * fall * fall;\n"
            "    }\n"
            "    occ /= float(kSamples);\n"
            "\n"
            "    float ao = clamp(1.0 - occ * 2.4 * strength, 0.0, 1.0);\n"
            "    ao = pow(ao, u_power);\n"
            "    fragColor = vec4(ao, ao, ao, 1.0);\n"
            "}\n"
            "#endif\n";

        _setup(_vertex_code, _fragment_code, "SsaoShaderGL3",
               6, _uniform_strings,
               0, nullptr,
               1, _texunit_pairs,
               4, _spec_pairs,
               1, _variant_defines);
    }
};

} // namespace Render
} // namespace Caver

#endif // CAVER_DESKTOP_EXPERIMENTAL

#endif // CAVER_RENDER_SHADER_GEN_EFFECTS_SSAO_GLSL_H
