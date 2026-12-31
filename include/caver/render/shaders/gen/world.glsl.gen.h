// world.glsl.gen.h - Generated from world.glsl by gen_headers.py.
// THIS FILE IS GENERATED. EDITS WILL BE LOST.
#ifndef CAVER_RENDER_SHADER_GEN_WORLD_GLSL_H
#define CAVER_RENDER_SHADER_GEN_WORLD_GLSL_H

#ifdef CAVER_DESKTOP_EXPERIMENTAL

#include "caver/render/ShaderGL3.h"

namespace Caver {
namespace Render {

class WorldShaderGL3 : public ShaderGL3 {
public:
    enum Uniforms {
        MVPMATRIX,
        MODELVIEWMATRIX,
        U_NORMALBASIS,
        U_LIGHTINGENABLED,
        U_INVVIEWMATRIX,
        U_LIGHTVPMATRIX,
        U_RESCALENORMAL,
        U_HASNORMAL,
        U_SHADOWPARAMS,
        U_WINDPARAMS,
        U_ALPHATESTENABLED,
        U_COLOR,
        U_ALPHA,
        U_TEXTURINGENABLED,
        U_USEVERTEXCOLOR,
        U_FLASHCOLOR,
        U_FLASHACTIVE,
        U_MATAMBIENT,
        U_MATDIFFUSE,
        U_MATEMISSION,
        U_MATSPECULAR,
        U_SHININESS,
        U_GLOBALAMBIENT,
        U_DIRLIGHTCOUNT,
        U_DIRLIGHTDIR,
        U_DIRLIGHTDIFFUSE,
        U_DIRLIGHTSPECULAR,
        U_POINTLIGHTCOUNT,
        U_POINTLIGHTPOSRADIUS,
        U_POINTLIGHTCOLOR,
        U_SHADOWENABLED,
        U_BIOMEID,
        U_ENVIRONMENT,
        U_KEYLIGHTDIR,
        U_KEYLIGHTCOLOR,
        U_SURFACE,
        U_GLTFALPHA,
        U_GLTFBASE,
        U_GLTFEMISSION,
        U_GLTFSPECULAR,
        U_GLTFMAPMASK,
        U_GLTFMAPSCALE,
        U_SURFACERELIEF,
        U_IS3DCAMERA,
        U_PREVIEWMODE,
        U_DARKNESSINTENSITY,
        U_DARKNESSCOLOR,
        U_EDITORUNLIT,
        U_EDITOROBJECT,
        U_EDITORFOCUSDISTANCE,
        U_SPECGAIN,
        U_SHADOWSTYLE,
        U_LOCALPROJECTION,
        U_GLOWCOUNT,
        U_GLOWPOSITION,
        U_GLOWCOLOR,
    };

    enum ShaderVariant {
        MODE_DEFAULT
    };

    enum Specializations : uint64_t {
        USE_VANILLA = (uint64_t(1) << 0),
        USE_PCSS = (uint64_t(1) << 1),
        USE_SHADOW_PCF13 = (uint64_t(1) << 2),
        USE_SHADOW_PCF5 = (uint64_t(1) << 3),
        USE_CATMULL_ROM = (uint64_t(1) << 4),
        USE_LIGHTING = (uint64_t(1) << 5),
        USE_POINT_LIGHTS = (uint64_t(1) << 6),
        USE_THIN_TRANSMISSION = (uint64_t(1) << 7),
        USE_SURFACE_RELIEF = (uint64_t(1) << 8),
        USE_SWORDIGO_GRADE = (uint64_t(1) << 9),
        USE_DEPTH_ONLY = (uint64_t(1) << 10),
        USE_CONTACT_SHADOW = (uint64_t(1) << 11),
        CAVER_EDITOR_PROFILE = (uint64_t(1) << 12),
    };

    static constexpr uint64_t kDefaultSpecializations = uint64_t(242ULL);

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
            "modelViewMatrix",
            "u_normalBasis",
            "u_lightingEnabled",
            "u_invViewMatrix",
            "u_lightVPMatrix",
            "u_rescaleNormal",
            "u_hasNormal",
            "u_shadowParams",
            "u_windParams",
            "u_alphaTestEnabled",
            "u_color",
            "u_alpha",
            "u_texturingEnabled",
            "u_useVertexColor",
            "u_flashColor",
            "u_flashActive",
            "u_matAmbient",
            "u_matDiffuse",
            "u_matEmission",
            "u_matSpecular",
            "u_shininess",
            "u_globalAmbient",
            "u_dirLightCount",
            "u_dirLightDir",
            "u_dirLightDiffuse",
            "u_dirLightSpecular",
            "u_pointLightCount",
            "u_pointLightPosRadius",
            "u_pointLightColor",
            "u_shadowEnabled",
            "u_biomeId",
            "u_environment",
            "u_keyLightDir",
            "u_keyLightColor",
            "u_surface",
            "u_gltfAlpha",
            "u_gltfBase",
            "u_gltfEmission",
            "u_gltfSpecular",
            "u_gltfMapMask",
            "u_gltfMapScale",
            "u_surfaceRelief",
            "u_is3DCamera",
            "u_previewMode",
            "u_darknessIntensity",
            "u_darknessColor",
            "u_editorUnlit",
            "u_editorObject",
            "u_editorFocusDistance",
            "u_specGain",
            "u_shadowStyle",
            "u_localProjection",
            "u_glowCount",
            "u_glowPosition",
            "u_glowColor",
        };
        static const char* const _variant_defines[] = {
            "",
        };
        static const TexUnitPair _texunit_pairs[] = {
            { "u_texture", 0 },
            { "u_shadowMap", 2 },
            { "u_shadowDepth", 3 },
            { "u_gltfSurfaceMap", 4 },
            { "u_gltfNormalMap", 5 },
            { "u_gltfOcclusionMap", 6 },
            { "u_gltfEmissionMap", 7 },
        };
        static const Specialization _spec_pairs[] = {
            { "USE_VANILLA", false },
            { "USE_PCSS", true },
            { "USE_SHADOW_PCF13", false },
            { "USE_SHADOW_PCF5", false },
            { "USE_CATMULL_ROM", true },
            { "USE_LIGHTING", true },
            { "USE_POINT_LIGHTS", true },
            { "USE_THIN_TRANSMISSION", true },
            { "USE_SURFACE_RELIEF", false },
            { "USE_SWORDIGO_GRADE", false },
            { "USE_DEPTH_ONLY", false },
            { "USE_CONTACT_SHADOW", false },
            { "CAVER_EDITOR_PROFILE", false },
        };
        static const char _vertex_code[] =
            "layout(location = 0) in vec3 a_position;\n"
            "layout(location = 1) in vec4 a_color;\n"
            "layout(location = 2) in vec2 a_texcoord;\n"
            "layout(location = 3) in vec3 a_normal;\n"
            "layout(location = 4) in vec2 a_surfaceUV;\n"
            "layout(location = 5) in vec2 a_normalUV;\n"
            "layout(location = 6) in vec2 a_occlusionUV;\n"
            "layout(location = 7) in vec2 a_emissionUV;\n"
            "\n"
            "uniform mat4 mvpMatrix;\n"
            "uniform mat4 modelViewMatrix;\n"
            "uniform vec3 u_normalBasis[3];\n"
            "uniform int u_lightingEnabled;\n"
            "uniform mat4 u_invViewMatrix;\n"
            "uniform mat4 u_lightVPMatrix;\n"
            "uniform int u_rescaleNormal;\n"
            "uniform int u_hasNormal;\n"
            "// x = world units per shadow-map texel (used for normal-offset bias)\n"
            "uniform vec4 u_shadowParams;\n"
            "// x = windX, y = windZ, z = travel, w = swayStrength * gustStrength (0 when inactive)\n"
            "uniform vec4 u_windParams;\n"
            "uniform int u_alphaTestEnabled;\n"
            "\n"
            "out vec4 v_color;\n"
            "out vec2 v_texcoord;\n"
            "out vec3 v_normal;\n"
            "out vec3 v_worldNormal;\n"
            "out vec3 v_eyePos;\n"
            "out vec4 v_shadowCoord;\n"
            "out vec2 v_surfaceUV;\n"
            "out vec2 v_normalUV;\n"
            "out vec2 v_occlusionUV;\n"
            "out vec2 v_emissionUV;\n"
            "\n"
            "void main() {\n"
            "    vec3 pos = a_position;\n"
            "#if !defined(USE_VANILLA) && !defined(USE_DEPTH_ONLY)\n"
            "    if (u_windParams.w > 0.001 && u_alphaTestEnabled != 0) {\n"
            "        vec2 air = u_windParams.xy;\n"
            "        float speed = length(air);\n"
            "        if (speed > 0.001) {\n"
            "            vec2 level = air / speed;\n"
            "            vec2 crosswind = vec2(-level.y, level.x);\n"
            "            float travel = u_windParams.z;\n"
            "            vec3 wp = (u_invViewMatrix * (modelViewMatrix * vec4(pos, 1.0))).xyz;\n"
            "            float along = dot(wp.xz, level) * 0.06 - travel;\n"
            "            float across = dot(wp.xz, crosswind) * 0.06;\n"
            "            float gust = 0.5 + 0.28 * sin(along + 1.3 * sin(across * 0.7)) +\n"
            "                         0.22 * sin(along * 2.1 + across * 1.4 + 2.0);\n"
            "            float spring = sin(travel * 1.3 + dot(wp.xz, vec2(0.11, 0.07)));\n"
            "            float shiver = sin(travel * 5.2 + dot(wp, vec3(0.41, 0.33, 0.57)));\n"
            "            float lean = min(speed * 0.22, 2.2) * (0.35 + 0.65 * gust) * u_windParams.w;\n"
            "            pos.xz += level * (lean * (1.0 + 0.25 * spring)) +\n"
            "                      crosswind * (lean * 0.25 * shiver);\n"
            "        }\n"
            "    }\n"
            "#endif\n"
            "    gl_Position = mvpMatrix * vec4(pos, 1.0);\n"
            "    v_texcoord = a_texcoord;\n"
            "    v_color = a_color;\n"
            "#ifndef USE_DEPTH_ONLY\n"
            "    v_surfaceUV = a_surfaceUV;\n"
            "    v_normalUV = a_normalUV;\n"
            "    v_occlusionUV = a_occlusionUV;\n"
            "    v_emissionUV = a_emissionUV;\n"
            "    vec4 eyePos = modelViewMatrix * vec4(pos, 1.0);\n"
            "    v_eyePos = eyePos.xyz;\n"
            "    vec3 nRaw = (u_hasNormal != 0) ? a_normal : vec3(0.0, 0.0, 1.0);\n"
            "#ifdef USE_VANILLA\n"
            "    vec3 nEye = mat3(u_normalBasis[0], u_normalBasis[1], u_normalBasis[2]) * nRaw;\n"
            "    vec3 N = (u_rescaleNormal != 0)\n"
            "        ? nEye * length(mat3(modelViewMatrix)[0])\n"
            "        : nEye;\n"
            "    float nLength = length(N);\n"
            "    v_normal = (nLength > 0.001 && !isinf(nLength)) ? normalize(N) : vec3(0.0, 0.0, 1.0);\n"
            "#else\n"
            "    if (u_lightingEnabled != 0) {\n"
            "        vec3 nEye = mat3(u_normalBasis[0], u_normalBasis[1], u_normalBasis[2]) * nRaw;\n"
            "        float nLength2 = dot(nEye, nEye);\n"
            "        v_normal = nLength2 > 1e-22 ? nEye * inversesqrt(nLength2) : vec3(0.0, 0.0, 1.0);\n"
            "        v_worldNormal = normalize(mat3(u_invViewMatrix) * v_normal);\n"
            "\n"
            "        vec4 worldPos = u_invViewMatrix * eyePos;\n"
            "        float texelWorld = (u_shadowParams.x > 0.0) ? u_shadowParams.x : 0.5;\n"
            "        v_shadowCoord = u_lightVPMatrix * vec4(worldPos.xyz + v_worldNormal * texelWorld, 1.0);\n"
            "    }\n"
            "#endif\n"
            "#endif\n"
            "}\n"
            "\n";

        static const char _fragment_code[] =
            "uniform sampler2D u_texture;       // texunit:0\n"
            "uniform sampler2DShadow u_shadowMap;   // texunit:2\n"
            "uniform sampler2D u_shadowDepth;       // texunit:3\n"
            "uniform sampler2D u_gltfSurfaceMap;    // texunit:4\n"
            "uniform sampler2D u_gltfNormalMap;     // texunit:5\n"
            "uniform sampler2D u_gltfOcclusionMap;  // texunit:6\n"
            "uniform sampler2D u_gltfEmissionMap;   // texunit:7\n"
            "uniform vec4 u_color;\n"
            "uniform float u_alpha;\n"
            "uniform int u_lightingEnabled;\n"
            "uniform int u_texturingEnabled;\n"
            "uniform int u_useVertexColor;\n"
            "uniform vec4 u_flashColor;\n"
            "uniform int u_flashActive;\n"
            "uniform vec4 u_matAmbient;\n"
            "uniform vec4 u_matDiffuse;\n"
            "uniform vec4 u_matEmission;\n"
            "uniform vec4 u_matSpecular;\n"
            "uniform float u_shininess;\n"
            "uniform vec4 u_globalAmbient;\n"
            "uniform int u_dirLightCount;\n"
            "uniform vec3 u_dirLightDir[8];\n"
            "uniform vec4 u_dirLightDiffuse[8];\n"
            "uniform vec4 u_dirLightSpecular[8];\n"
            "uniform int u_pointLightCount;\n"
            "uniform vec4 u_pointLightPosRadius[16];\n"
            "uniform vec4 u_pointLightColor[16];\n"
            "uniform int u_shadowEnabled;\n"
            "uniform vec4 u_shadowParams;\n"
            "uniform int u_biomeId;\n"
            "uniform int u_environment;\n"
            "uniform vec3 u_keyLightDir;\n"
            "uniform vec3 u_keyLightColor;\n"
            "uniform vec4 u_surface;\n"
            "uniform vec4 u_gltfAlpha;    // mode, base factor, mask cutoff, double-sided\n"
            "uniform vec4 u_gltfBase;     // base color factor times tint, tint alpha\n"
            "uniform vec4 u_gltfEmission; // emissive factor, unlit flag\n"
            "uniform vec4 u_gltfSpecular; // dielectric reflectance, specular-glossiness flag\n"
            "uniform int u_gltfMapMask;\n"
            "uniform vec2 u_gltfMapScale; // normal, occlusion\n"
            "uniform float u_surfaceRelief;\n"
            "uniform int u_is3DCamera;\n"
            "uniform int u_previewMode;\n"
            "uniform float u_darknessIntensity;\n"
            "uniform vec4 u_darknessColor;\n"
            "#ifdef CAVER_EDITOR_PROFILE\n"
            "uniform int u_editorUnlit; // 0: Vanilla, 1: Full Bright, 2: Studio\n"
            "uniform vec4 u_editorObject;\n"
            "uniform float u_editorFocusDistance;\n"
            "uniform int u_hasNormal;\n"
            "#endif\n"
            "\n"
            "in vec4 v_color;\n"
            "in vec2 v_texcoord;\n"
            "in vec3 v_normal;\n"
            "in vec3 v_worldNormal;\n"
            "in vec3 v_eyePos;\n"
            "in vec4 v_shadowCoord;\n"
            "in vec2 v_surfaceUV;\n"
            "in vec2 v_normalUV;\n"
            "in vec2 v_occlusionUV;\n"
            "in vec2 v_emissionUV;\n"
            "out vec4 fragColor;\n"
            "// Shared by GL3/WebGL2 and Vulkan. Perturb only the soft outer falloff;\n"
            "// receiver coordinates anchor the soft edge so it cannot shimmer over time.\n"
            "float ContactShadowCoverage(vec2 uv) {\n"
            "    vec2 p = uv * 2.0 - 1.0;\n"
            "    float r2 = dot(p, p);\n"
            "    float grain = sin(dot(p, vec2(33.0, 21.0))) *\n"
            "                  sin(dot(p, vec2(-19.0, 29.0)));\n"
            "    r2 += grain * 0.022 * smoothstep(0.32, 0.88, r2);\n"
            "    return max(0.0, 1.0 - r2 * (0.504871 + r2 * (0.748956 - 0.253827 * r2)))\n"
            "           * (1.0 - smoothstep(0.96, 1.0, r2));\n"
            "}\n"
            "\n"
            "bool IsGltf() {\n"
            "    return u_gltfAlpha.x > 0.0;\n"
            "}\n"
            "\n"
            "float GltfCoverage(float textureAlpha) {\n"
            "    if (u_gltfAlpha.x == 1.0)\n"
            "        return 1.0;\n"
            "    return clamp(textureAlpha * u_gltfAlpha.y *\n"
            "                 ((u_useVertexColor != 0) ? v_color.a : 1.0), 0.0, 1.0);\n"
            "}\n"
            "\n"
            "void ApplyGltfAlphaTest(float coverage) {\n"
            "    if (u_gltfAlpha.x == 2.0 && coverage < u_gltfAlpha.z)\n"
            "        discard;\n"
            "    if (u_gltfAlpha.x == 3.0 && coverage <= 0.0)\n"
            "        discard;\n"
            "}\n"
            "\n"
            "vec3 GltfToLinear(vec3 color) {\n"
            "    return mix(color / 12.92, pow((color + 0.055) / 1.055, vec3(2.4)),\n"
            "               greaterThan(color, vec3(0.04045)));\n"
            "}\n"
            "\n"
            "vec3 GltfToDisplay(vec3 color) {\n"
            "    color = max(color, vec3(0.0));\n"
            "    return mix(color * 12.92, 1.055 * pow(color, vec3(1.0 / 2.4)) - 0.055,\n"
            "               greaterThan(color, vec3(0.0031308)));\n"
            "}\n"
            "\n"
            "vec3 GltfAlbedo(vec3 textureColor) {\n"
            "    return GltfToLinear(textureColor) * u_gltfBase.rgb *\n"
            "           ((u_useVertexColor != 0) ? v_color.rgb : vec3(1.0));\n"
            "}\n"
            "\n"
            "vec3 GltfEmission() {\n"
            "    return u_gltfEmission.rgb * (((u_gltfMapMask & 8) != 0)\n"
            "        ? GltfToLinear(texture(u_gltfEmissionMap, v_emissionUV).rgb) : vec3(1.0));\n"
            "}\n"
            "\n"
            "float GltfOcclusion() {\n"
            "    return ((u_gltfMapMask & 4) != 0)\n"
            "        ? mix(1.0, texture(u_gltfOcclusionMap, v_occlusionUV).r, u_gltfMapScale.y) : 1.0;\n"
            "}\n"
            "\n"
            "vec3 ApplyGltfNormal(vec3 N) {\n"
            "    if ((u_gltfMapMask & 2) == 0)\n"
            "        return N;\n"
            "    vec3 px = dFdx(v_eyePos);\n"
            "    vec3 py = dFdy(v_eyePos);\n"
            "    vec2 ux = dFdx(v_normalUV);\n"
            "    vec2 uy = dFdy(v_normalUV);\n"
            "    float handedness = sign(ux.x * uy.y - ux.y * uy.x);\n"
            "    vec3 T = (px * uy.y - py * ux.y) * handedness;\n"
            "    T -= N * dot(N, T);\n"
            "    float magnitude = dot(T, T);\n"
            "    if (magnitude <= 1e-18)\n"
            "        return N;\n"
            "    T *= inversesqrt(magnitude);\n"
            "    vec3 bitangent = (py * ux.x - px * uy.x) * handedness;\n"
            "    vec3 B = cross(N, T);\n"
            "    B *= dot(B, bitangent) < 0.0 ? -1.0 : 1.0;\n"
            "    vec3 normal = texture(u_gltfNormalMap, v_normalUV).xyz * 2.0 - 1.0;\n"
            "    normal.xy *= u_gltfMapScale.x;\n"
            "    return normalize(mat3(T, B, N) * normal);\n"
            "}\n"
            "\n"
            "vec4 GltfOutput(vec3 color, float coverage) {\n"
            "    // Coverage already contains texture, material and vertex alpha.\n"
            "    float alpha = u_alpha * ((u_gltfAlpha.x == 3.0) ? coverage : 1.0);\n"
            "    return vec4(GltfToDisplay(color) * alpha, alpha);\n"
            "}\n"
            "\n"
            "#ifdef USE_DEPTH_ONLY\n"
            "\n"
            "void main() {\n"
            "    if (IsGltf()) {\n"
            "        if (u_gltfAlpha.x == 3.0)\n"
            "            discard;\n"
            "        if (u_gltfAlpha.x == 2.0) {\n"
            "            float textureAlpha = (u_texturingEnabled != 0) ? texture(u_texture, v_texcoord).a : 1.0;\n"
            "            ApplyGltfAlphaTest(GltfCoverage(textureAlpha));\n"
            "        }\n"
            "    } else if (u_texturingEnabled != 0 && texture(u_texture, v_texcoord).a < 0.5) {\n"
            "        discard;\n"
            "    }\n"
            "}\n"
            "\n"
            "#elif defined(USE_VANILLA)\n"
            "\n"
            "#ifdef USE_VANILLA\n"
            "// Pro Vanilla only: the remastered material surface slot is idle here.\n"
            "// .w is a scoped flag set only by native 2.5D GroundMesh surface draws.\n"
            "uniform mat4 u_invViewMatrix;\n"
            "float ShadeGroundSurface(inout vec3 normal) {\n"
            "    // Authored round-hat lip triangles on the X plane can contain opposing\n"
            "    // Y and Z vertex normals. Their fragment interpolation is not a face\n"
            "    // orientation. Reconstruct the face from actual projected geometry.\n"
            "    vec3 raw = cross(dFdx(v_eyePos), dFdy(v_eyePos));\n"
            "    float len2 = dot(raw, raw);\n"
            "    if (len2 <= 1e-16) return 1.0;\n"
            "    vec3 face = raw * inversesqrt(len2);\n"
            "    if (dot(face, -v_eyePos) < 0.0) face = -face;\n"
            "    vec3 faceWorld = normalize(mat3(u_invViewMatrix) * face);\n"
            "    float cap = smoothstep(0.88, 0.98, abs(faceWorld.x)) *\n"
            "                (1.0 - smoothstep(0.12, 0.35, abs(faceWorld.y))) *\n"
            "                (1.0 - smoothstep(0.12, 0.35, abs(faceWorld.z)));\n"
            "    vec3 authoredWorld = normalize(mat3(u_invViewMatrix) * normal);\n"
            "    if (cap > 0.999) {\n"
            "        normal = face; // planar end caps: normal lighting, no lip gradient\n"
            "    } else if (cap > 0.0) {\n"
            "        vec3 mixed = mix(normal, face, cap);\n"
            "        float mixedLen2 = dot(mixed, mixed);\n"
            "        normal = mixedLen2 > 1e-10 ? mixed * inversesqrt(mixedLen2) : face;\n"
            "    }\n"
            "    // Preserve top and cap shading. Shape only the front/back lip's\n"
            "    // existing authored curvature, not the rock mesh or artificial shadows.\n"
            "    float front = smoothstep(0.45, 0.90, abs(faceWorld.z)) *\n"
            "                  (1.0 - smoothstep(0.25, 0.65, abs(faceWorld.y))) * (1.0 - cap);\n"
            "    float curve = smoothstep(-0.80, 0.65, authoredWorld.y);\n"
            "    return mix(1.0, mix(0.86, 1.025, curve), front);\n"
            "}\n"
            "#endif\n"
            "\n"
            "#ifdef CAVER_EDITOR_PROFILE\n"
            "vec3 EditorStudioColor(vec3 albedo, vec3 normal) {\n"
            "    // Camera-space key preserves form while orbiting. Missing normals use an\n"
            "    // even fill, so billboard and incomplete mesh data do not invent a slope.\n"
            "    const vec3 key = vec3(-0.384, 0.704, 0.597);\n"
            "    float shape = u_hasNormal != 0 ? 0.5 + 0.5 * dot(normal, key) : 0.7;\n"
            "    vec3 color = mix(albedo, sqrt(albedo), 0.24) * mix(0.60, 0.98, shape);\n"
            "    float depth = max(-v_eyePos.z, 0.0) / max(u_editorFocusDistance, 1.0);\n"
            "    color *= 1.0 - 0.10 * smoothstep(1.15, 2.6, depth);\n"
            "\n"
            "    vec3 accents = vec3(0.0);\n"
            "    for (int i = 0; i < u_pointLightCount; ++i) {\n"
            "        vec3 offset = u_pointLightPosRadius[i].xyz - v_eyePos;\n"
            "        float radius = max(u_pointLightPosRadius[i].w, 1.0);\n"
            "        float distanceSq = dot(offset, offset);\n"
            "        if (distanceSq >= radius * radius)\n"
            "            continue;\n"
            "        float invDistance = inversesqrt(max(distanceSq, 1e-6));\n"
            "        float facing = u_hasNormal != 0 ? max(dot(normal, offset * invDistance), 0.0) : 1.0;\n"
            "        float edge = 1.0 - sqrt(distanceSq) / radius;\n"
            "        accents += max(u_pointLightColor[i].rgb, vec3(0.0)) *\n"
            "                   (edge * edge * (3.0 - 2.0 * edge)) * mix(0.32, 1.0, facing);\n"
            "    }\n"
            "    // Spend only the remaining highlight headroom; overlapping lights do\n"
            "    // not bleach the material or change exposure elsewhere in the view.\n"
            "    vec3 gain = accents / (vec3(1.0) + accents);\n"
            "    return color + color * (1.0 - color) * gain * 1.15;\n"
            "}\n"
            "#endif\n"
            "\n"
            "void main() {\n"
            "    // glEnable(GL_TEXTURE_2D) + GL_MODULATE: one bilinear tap.\n"
            "    vec4 tex = vec4(1.0);\n"
            "#ifdef USE_CONTACT_SHADOW\n"
            "    float contactCoverage = ContactShadowCoverage(v_texcoord);\n"
            "    if (contactCoverage <= 0.002) discard;\n"
            "    fragColor = vec4(0.0, 0.0, 0.0, v_color.a * contactCoverage);\n"
            "    return;\n"
            "#endif\n"
            "    if (u_texturingEnabled != 0) {\n"
            "        tex = texture(u_texture, v_texcoord);\n"
            "        // glAlphaFunc(GL_GREATER, 0.05)\n"
            "        if (!IsGltf() && tex.a < 0.05) discard;\n"
            "    }\n"
            "    float coverage = GltfCoverage(tex.a);\n"
            "    if (IsGltf())\n"
            "        ApplyGltfAlphaTest(coverage);\n"
            "    vec4 primary = (u_useVertexColor != 0) ? v_color : u_color;\n"
            "#ifdef CAVER_EDITOR_PROFILE\n"
            "    if (u_editorObject.a != 0.0) {\n"
            "        fragColor = u_editorObject;\n"
            "        return;\n"
            "    }\n"
            "    if (u_editorUnlit == 2 && u_lightingEnabled != 0 && (!IsGltf() || u_gltfEmission.a == 0.0)) {\n"
            "        vec3 N = normalize(v_normal);\n"
            "        if (IsGltf()) {\n"
            "            if (u_gltfAlpha.w != 0.0 && !gl_FrontFacing) N = -N;\n"
            "            vec3 color = EditorStudioColor(clamp(GltfAlbedo(tex.rgb), 0.0, 1.0), N);\n"
            "            fragColor = GltfOutput(color + GltfEmission(), coverage);\n"
            "        } else {\n"
            "            vec4 tint = (u_useVertexColor != 0) ? v_color : vec4(1.0);\n"
            "            vec3 albedo = tex.rgb * clamp(u_matDiffuse.rgb * tint.rgb, 0.0, 1.0);\n"
            "            fragColor = vec4(EditorStudioColor(albedo, N), tex.a * u_matDiffuse.a * tint.a) * u_alpha;\n"
            "        }\n"
            "        return;\n"
            "    }\n"
            "    if (IsGltf() && u_editorUnlit == 1) {\n"
            "        fragColor = GltfOutput(GltfAlbedo(tex.rgb), coverage);\n"
            "        return;\n"
            "    }\n"
            "    if (u_editorUnlit == 1 && u_lightingEnabled != 0) {\n"
            "        vec3 vertexTint = (u_useVertexColor != 0) ? v_color.rgb : vec3(1.0);\n"
            "        vec3 albedo = tex.rgb * clamp(u_matDiffuse.rgb, 0.0, 1.0) * vertexTint;\n"
            "        float alpha = tex.a * u_matDiffuse.a * ((u_useVertexColor != 0) ? v_color.a : 1.0);\n"
            "        fragColor = vec4(mix(albedo, sqrt(albedo), 0.22), alpha) * u_alpha;\n"
            "        return;\n"
            "    }\n"
            "#endif\n"
            "\n"
            "    if (IsGltf() && (u_lightingEnabled == 0 || u_gltfEmission.a != 0.0)) {\n"
            "        vec3 color = GltfAlbedo(tex.rgb);\n"
            "        if (u_flashActive != 0) color += u_flashColor.rgb;\n"
            "        fragColor = GltfOutput(color, coverage);\n"
            "        return;\n"
            "    }\n"
            "\n"
            "    // glEnable(GL_LIGHTING)\n"
            "#ifdef USE_LIGHTING\n"
            "    if (u_lightingEnabled != 0) {\n"
            "        vec3 N = (length(v_normal) > 0.001) ? normalize(v_normal) : vec3(0.0, 0.0, 1.0);\n"
            "#ifdef USE_VANILLA\n"
            "        float groundShade = 1.0;\n"
            "        if (u_surface.w > 0.5 && !IsGltf() && u_previewMode == 0)\n"
            "            groundShade = ShadeGroundSurface(N);\n"
            "#endif\n"
            "        if (IsGltf()) {\n"
            "            if (u_gltfAlpha.w != 0.0 && !gl_FrontFacing) N = -N;\n"
            "            N = ApplyGltfNormal(N);\n"
            "        }\n"
            "        vec3 V = (length(v_eyePos) > 0.001) ? normalize(-v_eyePos) : vec3(0.0, 0.0, 1.0);\n"
            "\n"
            "        vec3 vertCol = (u_useVertexColor != 0) ? v_color.rgb : vec3(1.0);\n"
            "        float vertAlpha = (u_useVertexColor != 0) ? v_color.a : 1.0;\n"
            "        vec3 matAmb = clamp(u_matAmbient.rgb, 0.0, 1.0) * vertCol;\n"
            "        vec3 matDiff = clamp(u_matDiffuse.rgb, 0.0, 1.0) * vertCol;\n"
            "        if (IsGltf()) {\n"
            "            matDiff = GltfAlbedo(vec3(1.0));\n"
            "            matAmb = matDiff;\n"
            "        }\n"
            "        float matAlpha = clamp(u_matDiffuse.a, 0.0, 1.0) * vertAlpha;\n"
            "        // Pro Vanilla is a lightly enhanced native look, not a forced grey\n"
            "        // minimum. Keep authored RGB ratios and exact black; a small scalar\n"
            "        // fill gives dim surfaces readability without changing their hue.\n"
            "        // Previews and glTF retain their existing material/lighting contract.\n"
            "        bool nativeWorld = u_previewMode == 0 && !IsGltf();\n"
            "        vec3 ambient = clamp(u_globalAmbient.rgb, 0.0, 1.0);\n"
            "        float ambientPeak = max(ambient.r, max(ambient.g, ambient.b));\n"
            "        vec3 globalAmb;\n"
            "        if (nativeWorld) {\n"
            "            globalAmb = ambient * (1.0 + 0.50 * max(0.0, 1.0 - 2.0 * ambientPeak));\n"
            "        } else {\n"
            "#ifdef CAVER_EDITOR_PROFILE\n"
            "            globalAmb = max(ambient, vec3(0.35));\n"
            "#else\n"
            "            globalAmb = max(ambient, vec3(0.20));\n"
            "#endif\n"
            "        }\n"
            "        vec3 litSum = globalAmb * matAmb;\n"
            "        if (IsGltf())\n"
            "            litSum *= GltfOcclusion();\n"
            "\n"
            "        if (u_dirLightCount > 0) {\n"
            "            for (int i = 0; i < 8; ++i) {\n"
            "                if (i >= u_dirLightCount) break;\n"
            "                vec3 L = normalize(u_dirLightDir[i]);\n"
            "                float nDotL = max(dot(N, L), 0.0);\n"
            "                vec3 lightDiff = clamp(u_dirLightDiffuse[i].rgb, 0.0, 1.0);\n"
            "                litSum += matDiff * lightDiff * nDotL;\n"
            "\n"
            "                if (u_shininess > 1.0 && nDotL > 0.0) {\n"
            "                    vec3 H = normalize(L + V);\n"
            "                    float spec = pow(max(dot(N, H), 0.0), u_shininess);\n"
            "                    litSum += clamp(u_matSpecular.rgb, 0.0, 1.0) *\n"
            "                              clamp(u_dirLightSpecular[i].rgb, 0.0, 1.0) * spec;\n"
            "                }\n"
            "            }\n"
            "        } else {\n"
            "            vec3 L = normalize(vec3(0.2, 0.8, 0.5));\n"
            "            float nDotL = max(dot(N, L), 0.0);\n"
            "            // If there is no authored key, retain gentle shaping rather than\n"
            "            // inventing white daylight in a dark/coloured scene. Bright ambient\n"
            "            // keeps the old 0.70 peak key; dim light scales down continuously.\n"
            "            vec3 fallback = vec3(0.70);\n"
            "            if (nativeWorld) {\n"
            "                float peak = max(globalAmb.r, max(globalAmb.g, globalAmb.b));\n"
            "                fallback = globalAmb * (0.70 / max(0.35, peak));\n"
            "            }\n"
            "            litSum += matDiff * fallback * nDotL;\n"
            "        }\n"
            "\n"
            "#ifdef USE_POINT_LIGHTS\n"
            "        for (int i = 0; i < 16; ++i) {\n"
            "            if (i >= u_pointLightCount) break;\n"
            "            float intensity = u_pointLightColor[i].a;\n"
            "            if (intensity < 0.005) continue;\n"
            "            vec3 lVec = u_pointLightPosRadius[i].xyz - v_eyePos;\n"
            "            float radius = max(u_pointLightPosRadius[i].w, 1.0);\n"
            "            float dist = length(lVec);\n"
            "            if (dist < radius) {\n"
            "                vec3 Lp = (dist > 0.001) ? (lVec / dist) : vec3(0.0, 1.0, 0.0);\n"
            "                float atten = clamp(1.0 - (dist / radius), 0.0, 1.0);\n"
            "                atten = atten * atten * (3.0 - 2.0 * atten);\n"
            "                float pDiff = max(dot(N, Lp), 0.0);\n"
            "                vec3 lightCol = clamp(u_pointLightColor[i].rgb, 0.0, 1.0) * intensity;\n"
            "                litSum += matDiff * lightCol * (pDiff * atten);\n"
            "            }\n"
            "        }\n"
            "#endif\n"
            "\n"
            "        if (u_matEmission.a <= 1.05)\n"
            "            litSum += clamp(u_matEmission.rgb, 0.0, 1.0);\n"
            "\n"
            "        if (IsGltf()) {\n"
            "            vec3 color = GltfToLinear(tex.rgb) * clamp(litSum, 0.0, 1.0) + GltfEmission();\n"
            "            if (u_flashActive != 0) color += u_flashColor.rgb;\n"
            "            fragColor = GltfOutput(color, coverage);\n"
            "            return;\n"
            "        }\n"
            "        vec3 finalRgb = tex.rgb * clamp(litSum * groundShade, 0.0, 1.0) * u_alpha;\n"
            "        float finalAlpha = (u_previewMode != 0) ? 1.0 : (tex.a * matAlpha * u_alpha);\n"
            "\n"
            "#ifdef CAVER_EDITOR_PROFILE\n"
            "        if (u_darknessIntensity > 0.0) {\n"
            "            float darkFactor = clamp(u_darknessIntensity, 0.0, 0.60);\n"
            "            finalRgb = mix(finalRgb, max(finalRgb * 0.45, vec3(0.12)), darkFactor);\n"
            "        }\n"
            "#else\n"
            "        if (u_darknessIntensity > 0.0) {\n"
            "            float darkFactor = clamp(u_darknessIntensity, 0.0, 1.0);\n"
            "            vec3 darkTint = max(u_darknessColor.rgb, vec3(0.12)) * 0.35;\n"
            "            finalRgb = mix(finalRgb, finalRgb * darkTint, darkFactor);\n"
            "        }\n"
            "#endif\n"
            "\n"
            "        if (u_flashActive != 0) {\n"
            "            finalRgb += u_flashColor.rgb * finalAlpha;\n"
            "        }\n"
            "\n"
            "        fragColor = vec4(finalRgb, finalAlpha);\n"
            "        return;\n"
            "    }\n"
            "#endif\n"
            "    {\n"
            "        vec4 c = primary * tex;\n"
            "        if (u_flashActive != 0) {\n"
            "            c.rgb += u_flashColor.rgb;\n"
            "        }\n"
            "        c.rgb *= u_alpha;\n"
            "        c.a *= u_alpha;\n"
            "        fragColor = c;\n"
            "    }\n"
            "}\n"
            "\n"
            "#else // !USE_VANILLA (Remastered HDR)\n"
            "// The GL3 header generator flattens Vulkan lighting block fields into\n"
            "// these ordinary uniforms. Both backends use the same atlas coordinates.\n"
            "uniform float u_specGain;\n"
            "uniform mat4 u_invViewMatrix;\n"
            "uniform vec4 u_shadowStyle;\n"
            "uniform mat4 u_localProjection[2];\n"
            "uniform int u_glowCount;\n"
            "uniform vec4 u_glowPosition[4];\n"
            "uniform vec4 u_glowColor[4];\n"
            "#if !defined(USE_SHADOW_PCF5)\n"
            "#define MATERIAL_LIGHT\n"
            "#endif\n"
            "#ifdef USE_PCSS\n"
            "#define LOCAL_REFLECTION\n"
            "#endif\n"
            "// One atlas. The sun occupies 1, 2 or 3 quarter widths. Point lights\n"
            "// stack in the adjacent column. All coordinates here are tile-local until\n"
            "// the last transform, including the edge fade and slope-dependent bias.\n"
            "float TileOcclusion(vec4 projected, int tile, float bias) {\n"
            "    if (projected.w < 0.001) return 0.0;\n"
            "    vec3 p = projected.xyz / projected.w * 0.5 + 0.5;\n"
            "    vec3 edge = min(p, 1.0 - p);\n"
            "    if (min(min(edge.x, edge.y), edge.z) <= 0.0) return 0.0;\n"
            "    float tier = u_shadowStyle.x;\n"
            "    float sunSize = tier * 0.25;\n"
            "    float extent = tile == 0 ? sunSize : 0.25;\n"
            "    vec2 origin = tile == 0 ? vec2(0.0) : vec2(sunSize, float(tile - 1) * 0.25);\n"
            "    float texel = 1.0 / float(textureSize(u_shadowMap, 0).x);\n"
            "    vec2 uv = origin + clamp(p.xy * extent, vec2(2.0 * texel), vec2(extent - 2.0 * texel));\n"
            "    vec3 ref = vec3(uv, p.z - bias);\n"
            "    float lit = textureLod(u_shadowMap, ref, 0.0);\n"
            "    if (tier >= 2.0 && (tile == 0 || tier >= 3.0)) {\n"
            "        vec3 x = vec3(texel, 0.0, 0.0);\n"
            "        vec3 y = vec3(0.0, texel, 0.0);\n"
            "        float crossTaps = textureLod(u_shadowMap, ref + x, 0.0) +\n"
            "                          textureLod(u_shadowMap, ref - x, 0.0) +\n"
            "                          textureLod(u_shadowMap, ref + y, 0.0) +\n"
            "                          textureLod(u_shadowMap, ref - y, 0.0);\n"
            "        lit = (lit * 4.0 + crossTaps) * 0.125;\n"
            "        if (tier >= 3.0 && tile == 0) {\n"
            "            float corners = textureLod(u_shadowMap, ref + x + y, 0.0) +\n"
            "                            textureLod(u_shadowMap, ref + x - y, 0.0) +\n"
            "                            textureLod(u_shadowMap, ref - x + y, 0.0) +\n"
            "                            textureLod(u_shadowMap, ref - x - y, 0.0);\n"
            "            lit = 0.75 * lit + corners * 0.0625;\n"
            "        }\n"
            "    }\n"
            "    float fade = smoothstep(0.004, 0.055, min(edge.x, edge.y));\n"
            "    if (tile != 0) fade *= smoothstep(0.0, 0.12, edge.z);\n"
            "    if (tile == 0 && tier > 1.0) {\n"
            "        // Detached background layers should not inherit a dark silhouette.\n"
            "        float blocker = textureLod(u_shadowDepth, uv, 0.0).r;\n"
            "        float gap = max(0.0, p.z - blocker) * u_shadowParams.y;\n"
            "        fade *= 1.0 - smoothstep(64.0, 175.0, gap);\n"
            "    }\n"
            "    // Two broad tones with a soft boundary, stable in light space.\n"
            "    float shade = 1.0 - lit;\n"
            "    return fade * (0.46 * shade + 0.54 * smoothstep(0.20, 0.78, shade));\n"
            "}\n"
            "\n"
            "vec3 SunVisibility(float facing) {\n"
            "    if (u_shadowEnabled == 0 || u_shadowStyle.y <= 0.0) return vec3(1.0);\n"
            "    float bias = (0.65 + 0.85 * (1.0 - clamp(facing, 0.0, 1.0))) *\n"
            "                 u_shadowParams.x / max(u_shadowParams.y, 1.0);\n"
            "    float shade = TileOcclusion(v_shadowCoord, 0, bias) * u_shadowStyle.y;\n"
            "    // Keep a hint of skylight in shadow, without tinting ambient or emission.\n"
            "    return vec3(1.0) - shade * vec3(0.57, 0.51, 0.40);\n"
            "}\n"
            "\n"
            "float LocalVisibility(int index) {\n"
            "    if (u_shadowEnabled == 0) return 1.0;\n"
            "    int slot = index == int(u_shadowStyle.z) ? 0 :\n"
            "               index == int(u_shadowStyle.w) ? 1 : -1;\n"
            "    if (slot < 0) return 1.0;\n"
            "    vec4 world = u_invViewMatrix * vec4(v_eyePos, 1.0);\n"
            "    vec4 projected = u_localProjection[slot] * world;\n"
            "    return 1.0 - 0.68 * TileOcclusion(projected, slot + 1, 0.0035);\n"
            "}\n"
            "\n"
            "// Both UV axes belong to the terrain projection. Deflect the outer shape\n"
            "// away from nearby sources without sliding the core off a step or ledge.\n"
            "vec4 PaintedContact(vec2 uv, float alpha) {\n"
            "    vec2 p = 2.0 * uv - 1.0;\n"
            "    float pull = 0.0;\n"
            "    float energy = 0.0;\n"
            "    vec3 bounce = vec3(0.0);\n"
            "    for (int i = 0; i < min(u_pointLightCount, 4); ++i) {\n"
            "        vec3 d = u_pointLightPosRadius[i].xyz - v_eyePos;\n"
            "        float radius = max(1.0, u_pointLightPosRadius[i].w);\n"
            "        float weight = max(0.0, 1.0 - dot(d,d) / (radius*radius));\n"
            "        weight *= weight * u_pointLightColor[i].a;\n"
            "        pull += weight * d.x / radius;\n"
            "        bounce += weight * u_pointLightColor[i].rgb;\n"
            "        energy += weight;\n"
            "    }\n"
            "    float r2 = dot(p,p);\n"
            "    p.x += clamp(0.55 * pull / (1.0 + energy), -0.15, 0.15) * smoothstep(0.0, 0.6, r2);\n"
            "    float outer = 1.0 - smoothstep(0.48, 0.96, dot(p,p));\n"
            "    float core = 1.0 - smoothstep(0.06, 0.45, r2);\n"
            "    // Keep the foot anchor. Local fill softens only the outer penumbra.\n"
            "    float opacity = (0.39 * outer / (1.0 + 0.32 * energy) + 0.43 * core) * alpha;\n"
            "    vec3 ink = vec3(0.045, 0.036, 0.09) + 0.08 * bounce / (1.0 + energy);\n"
            "    return vec4(ink * opacity, opacity);\n"
            "}\n"
            "// Enhanced surface shading. Preserve the legacy display-space blend boundary.\n"
            "vec3 SafeDirection(vec3 v) {\n"
            "    return v * inversesqrt(max(dot(v, v), 1e-8));\n"
            "}\n"
            "\n"
            "// Imported assets carry their own reflectance. Decode both glTF surface\n"
            "// conventions in linear space, including specular-glossiness textures.\n"
            "vec3 ImportedReflectance(vec3 albedo, inout float roughness, inout float metal) {\n"
            "    vec3 specular = u_gltfSpecular.rgb;\n"
            "    if ((u_gltfMapMask & 1) != 0) {\n"
            "        vec4 surface = texture(u_gltfSurfaceMap, v_surfaceUV);\n"
            "        if (u_gltfSpecular.a != 0.0) {\n"
            "            roughness = 1.0 - (1.0 - roughness) * surface.a;\n"
            "            specular *= GltfToLinear(surface.rgb);\n"
            "        } else {\n"
            "            roughness *= surface.g;\n"
            "            metal *= surface.b;\n"
            "        }\n"
            "    }\n"
            "    return clamp(mix(specular, albedo, metal), 0.0, 1.0);\n"
            "}\n"
            "\n"
            "// Linear irradiance. A diffuse neutral component preserves painted colours,\n"
            "// while broad reflection carries the lamp hue across complementary pigments.\n"
            "const float LightColorInfluence = 0.72;\n"
            "\n"
            "vec3 PointLighting(vec3 pigment, vec3 N, vec3 V, float edge, vec3 reflectance,\n"
            "                   float roughness, float foliage, bool painted) {\n"
            "    vec3 sum = vec3(0.0);\n"
            "    float value = max(pigment.r, max(pigment.g, pigment.b));\n"
            "    bool sideView = painted && u_is3DCamera == 0;\n"
            "    vec2 ray = v_eyePos.xy / max(1.0, -v_eyePos.z);\n"
            "    for (int i = 0; i < 16; ++i) {\n"
            "        if (i >= u_pointLightCount) break;\n"
            "        vec4 light = u_pointLightColor[i];\n"
            "        vec3 delta = u_pointLightPosRadius[i].xyz - v_eyePos;\n"
            "        float radius = max(u_pointLightPosRadius[i].w, 1.0);\n"
            "        // Intersect the eye ray with the lamp plane. Adjacent pieces of\n"
            "        // painted scenery share a pool even across a small depth step.\n"
            "        vec3 offset = delta;\n"
            "        if (sideView) {\n"
            "            offset.xy += ray * delta.z;\n"
            "            offset.z = max(abs(delta.z) - 0.34 * radius, 0.0) * 0.62;\n"
            "        }\n"
            "        float t = dot(offset, offset) / (radius * radius);\n"
            "        if (light.a <= 0.0 || t >= 1.0) continue;\n"
            "        float falloff = (1.0 - t) * (1.0 - t) / (1.0 + 4.0 * t);\n"
            "        float visible = LocalVisibility(i);\n"
            "        float energy = light.a * falloff;\n"
            "        vec3 source = light.rgb;\n"
            "        vec3 local = SafeDirection(delta);\n"
            "        float nl = dot(N, local);\n"
            "        float facing = clamp(0.40 + 0.60 * nl, 0.0, 1.0);\n"
            "        // Wrap across top/side joins without rounding the geometry.\n"
            "        facing = mix(facing, 0.65, 0.22 * foliage);\n"
            "        facing += foliage * max(-nl, 0.0) * 0.35;\n"
            "        vec3 response = pigment * mix(vec3(1.0), source, LightColorInfluence);\n"
            "        response *= visible * facing;\n"
            "        if (painted) {\n"
            "            float chroma = 1.0 - min(source.r, min(source.g, source.b));\n"
            "            // A soft sheen retains detail in ink lines and avoids a flat\n"
            "            // additive disc. Vegetation carries more light through its edges.\n"
            "            vec3 sheen = source * source * mix(vec3(1.0), source, 0.55);\n"
            "            sheen.g = mix(sheen.g, source.g, 0.46 * smoothstep(0.0, 0.5, source.r - source.b));\n"
            "            float cool = smoothstep(0.08, 0.39, source.b - source.r);\n"
            "            sheen *= mix(vec3(1.0), vec3(0.13, 0.61, 0.17), cool * foliage);\n"
            "            float matte = smoothstep(0.65, 0.95, roughness);\n"
            "            sheen *= 1.0 - matte * (0.18 + 0.12 * cool);\n"
            "            float scatter = mix(0.54, 0.72, cool) + 0.16 * edge * edge;\n"
            "            // The strongest tint stays near the flame. Keep gold stone and\n"
            "            // green grass visible in the penumbra of overlapping lamps.\n"
            "            scatter *= 0.41 + 1.51 * falloff;\n"
            "            float wrap = mix(0.64, 1.0, facing) * mix(0.52, 1.0, visible);\n"
            "            response = (0.28 + 0.08 * foliage) * response + value * sheen * chroma * scatter * wrap;\n"
            "        }\n"
            "        sum += response * energy;\n"
            "#ifdef LOCAL_REFLECTION\n"
            "        float h = max(dot(N, SafeDirection(local + V)), 0.0);\n"
            "        float glint = pow(h, 24.0) * (1.0 - smoothstep(0.36, 0.82, roughness));\n"
            "        sum += reflectance * source * (energy * visible * facing * glint);\n"
            "#endif\n"
            "    }\n"
            "    // Small, unshadowed effects have their own budget. Keep this term\n"
            "    // additive, including on pigments with little of the source channel.\n"
            "    for (int i = 0; i < u_glowCount; ++i) {\n"
            "        vec4 position = u_glowPosition[i];\n"
            "        vec3 d = position.xyz - v_eyePos;\n"
            "        vec3 offset = d;\n"
            "        if (sideView) {\n"
            "            offset.xy += ray * d.z;\n"
            "            offset.z *= 0.58;\n"
            "        }\n"
            "        float t = dot(offset, offset) / (position.w * position.w);\n"
            "        if (t >= 1.0) continue;\n"
            "        vec4 lamp = u_glowColor[i];\n"
            "        float fade = (1.0 - t) * (1.0 - t) / (1.0 + 2.0 * t);\n"
            "        vec3 L = SafeDirection(d);\n"
            "        float facing = 0.53 + 0.47 * max(dot(N, L), 0.0);\n"
            "        vec3 scatter = vec3(0.145 + value * (0.30 - 0.16 * foliage));\n"
            "        vec3 reflection = reflectance * pow(max(dot(N, SafeDirection(L + V)), 0.0), 12.0);\n"
            "        sum += lamp.rgb * (lamp.a * fade * facing) * (0.34 * pigment + scatter + reflection);\n"
            "    }\n"
            "    return sum;\n"
            "}\n"
            "\n"
            "vec3 LightResponse(vec3 light);\n"
            "\n"
            "vec3 Illuminate(vec3 ambient, vec3 diffuse, vec3 N, vec3 V, vec3 texel) {\n"
            "    // Soft skylight on upward planes, reflected warmth on undersides.\n"
            "    // Modulate existing pigment so black outlines and unlit layers stay intact.\n"
            "    float up = clamp(v_worldNormal.y, -1.0, 1.0);\n"
            "    vec3 sky = u_biomeId == 4 ? vec3(0.89, 1.02, 1.17) : vec3(0.96, 1.02, 1.10);\n"
            "    if (u_biomeId == 5) sky = vec3(1.0);\n"
            "    if (u_biomeId == 6) sky = vec3(1.06, 0.98, 0.93);\n"
            "    vec3 bounce = u_biomeId == 6 ? vec3(1.28, 0.82, 0.65) : vec3(1.06, 0.94, 0.85);\n"
            "    vec3 sum = ambient * mix(vec3(1.0), up > 0.0 ? sky : bounce, abs(up));\n"
            "    float roughness = u_surface.x;\n"
            "    float metal = u_surface.z;\n"
            "    vec3 reflectance = vec3(0.0);\n"
            "    if (IsGltf()) {\n"
            "        reflectance = ImportedReflectance(GltfAlbedo(texel), roughness, metal);\n"
            "        diffuse *= 1.0 - metal * 0.65;\n"
            "        sum *= 1.0 - metal * 0.80;\n"
            "    }\n"
            "#ifdef MATERIAL_LIGHT\n"
            "    else {\n"
            "        reflectance = u_specGain * mix(vec3(u_surface.y), diffuse, metal * 0.26);\n"
            "    }\n"
            "#endif\n"
            "    vec3 specularLight = vec3(0.0);\n"
            "    float foliage = smoothstep(0.10, 0.27, u_surface.w);\n"
            "    vec3 key = SafeDirection(u_keyLightDir);\n"
            "    vec3 visibility = SunVisibility(dot(N, key));\n"
            "    float edge = 1.0 - clamp(dot(N, V), 0.0, 1.0);\n"
            "    float skyFacing = 0.0;\n"
            "    for (int i = 0; i < 8; ++i) {\n"
            "        if (i > 0 && i >= u_dirLightCount) break;\n"
            "        vec3 L = u_dirLightCount > 0 ? SafeDirection(u_dirLightDir[i]) : normalize(vec3(0.2,0.8,0.5));\n"
            "        vec3 light = u_dirLightCount > 0 ? clamp(u_dirLightDiffuse[i].rgb, 0.0, 1.0) : vec3(0.70);\n"
            "        float nl = dot(N, L);\n"
            "        float wrap = clamp((nl + 0.14) / 1.14, 0.0, 1.0);\n"
            "        vec3 sun = (u_dirLightCount == 0 || dot(L, key) > 0.9999) ? visibility : vec3(1.0);\n"
            "        wrap += foliage * max(-nl, 0.0) * 0.18;\n"
            "        skyFacing = max(skyFacing, wrap * sun.b * max(light.r, max(light.g, light.b)));\n"
            "        if (nl > 0.0 && any(greaterThan(reflectance, vec3(0.001)))) {\n"
            "            float gloss = 1.0 - clamp(roughness, 0.045, 1.0);\n"
            "            float h = max(dot(N, SafeDirection(L + V)), 0.0);\n"
            "            specularLight += reflectance * light * sun * nl * pow(h, 6.0 + 90.0 * gloss * gloss);\n"
            "        }\n"
            "        sum += diffuse * light * sun * (wrap + 0.24 * edge * edge * wrap);\n"
            "        if (u_dirLightCount > 0 && u_shininess > 1.0 && nl > 0.0) {\n"
            "            float spec = pow(max(dot(N, SafeDirection(L + V)), 0.0), u_shininess);\n"
            "            specularLight += clamp(u_matSpecular.rgb, 0.0, 1.0) * clamp(u_dirLightSpecular[i].rgb, 0.0, 1.0)\n"
            "                 * spec * sun * smoothstep(0.0, 0.12, nl);\n"
            "        }\n"
            "    }\n"
            "    if (IsGltf()) {\n"
            "        return GltfToLinear(texel) * sum + specularLight\n"
            "             + PointLighting(GltfToLinear(texel) * diffuse, N, V, edge, reflectance,\n"
            "                             roughness, 0.0, false);\n"
            "    }\n"
            "\n"
            "    // Vanilla ambient and diffuse gains include vertex tint, scene overlay\n"
            "    // and authored exposure. Decode their textured result once, before\n"
            "    // combining independent light sources. Emission bypasses shading.\n"
            "    vec3 pigment = GltfToLinear(texel);\n"
            "    vec3 base = GltfToLinear(texel * LightResponse(sum));\n"
            "    float value = max(pigment.r, max(pigment.g, pigment.b));\n"
            "    float relief = clamp(u_surfaceRelief * 10.0, 0.0, 1.0);\n"
            "    float rim = edge * edge * skyFacing;\n"
            "    float upward = smoothstep(-0.16, 0.85, up);\n"
            "    float moon = (u_biomeId == 2 && u_is3DCamera == 0) ? 1.0 : 0.0;\n"
            "    // Moonlight only reaches painted receivers facing the open sky.\n"
            "    // Leave unlit backgrounds, particles and the authored sky untouched.\n"
            "    base *= 1.0 - (0.065 + 0.26 * moon) * max(foliage, relief);\n"
            "    // Soft skylight fills the unlit side of rough, painted surfaces\n"
            "    // without lifting black ink or introducing a full-screen grade.\n"
            "    base += diffuse * value * relief * (0.009 + moon * 0.012) * (1.0 - skyFacing);\n"
            "    vec3 skyTint = mix(vec3(0.70, 0.86, 1.0), vec3(0.24, 0.52, 1.0), moon);\n"
            "    float skyLight = (0.018 + 0.125 * moon) *\n"
            "                     (rim + upward * skyFacing * (0.16 + 0.12 * foliage));\n"
            "    // Broad grazing light on relief and leaves. The lateral term keeps a\n"
            "    // vertical trunk readable even when its normal barely faces upwards.\n"
            "    float lateral = smoothstep(0.18, 0.94, v_worldNormal.x + 0.48 * up);\n"
            "    skyLight += moon * lateral * (0.10 + 0.30 * edge) *\n"
            "                max(relief, foliage) * visibility.b;\n"
            "    // Thin leaves transmit a green rim. Rough ground stays diffuse even\n"
            "    // under a cool key, while bark picks up grazing skylight.\n"
            "    vec3 transmitted = vec3(0.12, 0.74, 0.38) * (0.025 + 0.052 * moon);\n"
            "    base += transmitted * foliage * value * diffuse * (0.35 + edge + 0.5 * max(-up, 0.0));\n"
            "    skyTint *= mix(vec3(1.0), vec3(0.38, 0.88, 0.24), foliage);\n"
            "    base += skyTint * value * diffuse * skyLight * (1.0 + 0.32 * relief);\n"
            "    specularLight *= 1.0 - 0.92 * foliage;\n"
            "    vec3 local = PointLighting(pigment * diffuse, N, V, edge, reflectance,\n"
            "                               roughness, foliage, true);\n"
            "    vec3 emission = u_matEmission.a <= 1.05 ? GltfToLinear(texel * clamp(u_matEmission.rgb, 0.0, 1.0))\n"
            "                                           : vec3(0.0);\n"
            "    // Preserve every existing channel when another light enters range.\n"
            "    return GltfToDisplay(base + local + specularLight * value + emission);\n"
            "}\n"
            "\n"
            "vec3 LightResponse(vec3 light) {\n"
            "    // Retain colour ratios and texture detail above the vanilla clamp.\n"
            "    float peak = max(light.r, max(light.g, light.b));\n"
            "    float over = max(peak - 0.86, 0.0);\n"
            "    return light * (1.0 - over * over / ((0.86 + over) * (0.58 + over)));\n"
            "}\n"
            "\n"
            "vec3 Energize(vec3 color) {\n"
            "    // Scene pass 3 is additive magic, flame and trails. Preserve fades,\n"
            "    // silhouettes, sky (tag 2), flash timing and premultiplied coverage.\n"
            "    if (u_matEmission.a < 2.5 || u_flashActive != 0) return color;\n"
            "    if (u_matEmission.a > 4.5)\n"
            "        return color * mix(vec3(0.15), GltfToLinear(clamp(u_matEmission.rgb, 0.0, 1.0)), 0.52);\n"
            "    // SimpleGlow already interpolates its RGB to zero at the fan edge.\n"
            "    // Keep its halo translucent over the coloured collectible underneath.\n"
            "    if (u_matEmission.a > 3.5) return color * (0.25 + 0.20 * v_color.a);\n"
            "    float peak = max(color.r, max(color.g, color.b));\n"
            "    return color * (1.0 + 0.65 * smoothstep(0.24, 0.95, peak));\n"
            "}\n"
            "\n"
            "\n"
            "\n"
            "#ifdef CAVER_EDITOR_PROFILE\n"
            "vec3 EditorStudioColor(vec3 albedo, vec3 normal) {\n"
            "    // Camera-space key preserves form while orbiting. Missing normals use an\n"
            "    // even fill, so billboard and incomplete mesh data do not invent a slope.\n"
            "    const vec3 key = vec3(-0.384, 0.704, 0.597);\n"
            "    float shape = u_hasNormal != 0 ? 0.5 + 0.5 * dot(normal, key) : 0.7;\n"
            "    vec3 color = mix(albedo, sqrt(albedo), 0.24) * mix(0.60, 0.98, shape);\n"
            "    float depth = max(-v_eyePos.z, 0.0) / max(u_editorFocusDistance, 1.0);\n"
            "    color *= 1.0 - 0.10 * smoothstep(1.15, 2.6, depth);\n"
            "\n"
            "    vec3 accents = vec3(0.0);\n"
            "    for (int i = 0; i < u_pointLightCount; ++i) {\n"
            "        vec3 offset = u_pointLightPosRadius[i].xyz - v_eyePos;\n"
            "        float radius = max(u_pointLightPosRadius[i].w, 1.0);\n"
            "        float distanceSq = dot(offset, offset);\n"
            "        if (distanceSq >= radius * radius)\n"
            "            continue;\n"
            "        float invDistance = inversesqrt(max(distanceSq, 1e-6));\n"
            "        float facing = u_hasNormal != 0 ? max(dot(normal, offset * invDistance), 0.0) : 1.0;\n"
            "        float edge = 1.0 - sqrt(distanceSq) / radius;\n"
            "        accents += max(u_pointLightColor[i].rgb, vec3(0.0)) *\n"
            "                   (edge * edge * (3.0 - 2.0 * edge)) * mix(0.32, 1.0, facing);\n"
            "    }\n"
            "    // Spend only the remaining highlight headroom; overlapping lights do\n"
            "    // not bleach the material or change exposure elsewhere in the view.\n"
            "    vec3 gain = accents / (vec3(1.0) + accents);\n"
            "    return color + color * (1.0 - color) * gain * 1.15;\n"
            "}\n"
            "#endif\n"
            "\n"
            "void main() {\n"
            "    // glEnable(GL_TEXTURE_2D) + GL_MODULATE: one bilinear tap.\n"
            "    vec4 tex = vec4(1.0);\n"
            "#ifdef USE_CONTACT_SHADOW\n"
            "    fragColor = PaintedContact(v_texcoord, v_color.a);\n"
            "    return;\n"
            "#endif\n"
            "    if (u_texturingEnabled != 0) {\n"
            "        tex = texture(u_texture, v_texcoord);\n"
            "        // glAlphaFunc(GL_GREATER, 0.05)\n"
            "        if (!IsGltf() && tex.a < 0.05) discard;\n"
            "    }\n"
            "    float coverage = GltfCoverage(tex.a);\n"
            "    if (IsGltf())\n"
            "        ApplyGltfAlphaTest(coverage);\n"
            "    vec4 primary = (u_useVertexColor != 0) ? v_color : u_color;\n"
            "#ifdef CAVER_EDITOR_PROFILE\n"
            "    if (u_editorObject.a != 0.0) {\n"
            "        fragColor = u_editorObject;\n"
            "        return;\n"
            "    }\n"
            "    if (u_editorUnlit == 2 && u_lightingEnabled != 0 && (!IsGltf() || u_gltfEmission.a == 0.0)) {\n"
            "        vec3 N = normalize(v_normal);\n"
            "        if (IsGltf()) {\n"
            "            if (u_gltfAlpha.w != 0.0 && !gl_FrontFacing) N = -N;\n"
            "            vec3 color = EditorStudioColor(clamp(GltfAlbedo(tex.rgb), 0.0, 1.0), N);\n"
            "            fragColor = GltfOutput(color + GltfEmission(), coverage);\n"
            "        } else {\n"
            "            vec4 tint = (u_useVertexColor != 0) ? v_color : vec4(1.0);\n"
            "            vec3 albedo = tex.rgb * clamp(u_matDiffuse.rgb * tint.rgb, 0.0, 1.0);\n"
            "            fragColor = vec4(EditorStudioColor(albedo, N), tex.a * u_matDiffuse.a * tint.a) * u_alpha;\n"
            "        }\n"
            "        return;\n"
            "    }\n"
            "    if (IsGltf() && u_editorUnlit == 1) {\n"
            "        fragColor = GltfOutput(GltfAlbedo(tex.rgb), coverage);\n"
            "        return;\n"
            "    }\n"
            "    if (u_editorUnlit == 1 && u_lightingEnabled != 0) {\n"
            "        vec3 vertexTint = (u_useVertexColor != 0) ? v_color.rgb : vec3(1.0);\n"
            "        vec3 albedo = tex.rgb * clamp(u_matDiffuse.rgb, 0.0, 1.0) * vertexTint;\n"
            "        float alpha = tex.a * u_matDiffuse.a * ((u_useVertexColor != 0) ? v_color.a : 1.0);\n"
            "        fragColor = vec4(mix(albedo, sqrt(albedo), 0.22), alpha) * u_alpha;\n"
            "        return;\n"
            "    }\n"
            "#endif\n"
            "\n"
            "    if (IsGltf() && (u_lightingEnabled == 0 || u_gltfEmission.a != 0.0)) {\n"
            "        vec3 color = GltfAlbedo(tex.rgb);\n"
            "        if (u_flashActive != 0) color += u_flashColor.rgb;\n"
            "        fragColor = GltfOutput(color, coverage);\n"
            "        return;\n"
            "    }\n"
            "\n"
            "    // glEnable(GL_LIGHTING)\n"
            "#ifdef USE_LIGHTING\n"
            "    if (u_lightingEnabled != 0) {\n"
            "        vec3 N = (length(v_normal) > 0.001) ? normalize(v_normal) : vec3(0.0, 0.0, 1.0);\n"
            "        if (IsGltf()) {\n"
            "            if (u_gltfAlpha.w != 0.0 && !gl_FrontFacing) N = -N;\n"
            "            N = ApplyGltfNormal(N);\n"
            "        }\n"
            "        vec3 V = (length(v_eyePos) > 0.001) ? normalize(-v_eyePos) : vec3(0.0, 0.0, 1.0);\n"
            "\n"
            "        vec3 vertCol = (u_useVertexColor != 0) ? v_color.rgb : vec3(1.0);\n"
            "        float vertAlpha = (u_useVertexColor != 0) ? v_color.a : 1.0;\n"
            "        vec3 matAmb = clamp(u_matAmbient.rgb, 0.0, 1.0) * vertCol;\n"
            "        vec3 matDiff = clamp(u_matDiffuse.rgb, 0.0, 1.0) * vertCol;\n"
            "        if (IsGltf()) {\n"
            "            matDiff = GltfAlbedo(vec3(1.0));\n"
            "            matAmb = matDiff;\n"
            "        }\n"
            "        float matAlpha = clamp(u_matDiffuse.a, 0.0, 1.0) * vertAlpha;\n"
            "#ifdef CAVER_EDITOR_PROFILE\n"
            "        vec3 globalAmb = max(clamp(u_globalAmbient.rgb, 0.0, 1.0), vec3(0.35));\n"
            "#else\n"
            "        vec3 globalAmb = max(clamp(u_globalAmbient.rgb, 0.0, 1.0), vec3(0.20));\n"
            "#endif\n"
            "        vec3 litSum = globalAmb * matAmb;\n"
            "        if (IsGltf())\n"
            "            litSum *= GltfOcclusion();\n"
            "\n"
            "\n"
            "        vec3 shaded = Illuminate(litSum, matDiff, N, V, tex.rgb);\n"
            "        if (IsGltf()) {\n"
            "            vec3 color = shaded + GltfEmission();\n"
            "            if (u_flashActive != 0) color += u_flashColor.rgb;\n"
            "            fragColor = GltfOutput(color, coverage);\n"
            "            return;\n"
            "        }\n"
            "        vec3 finalRgb = shaded * u_alpha;\n"
            "        float finalAlpha = (u_previewMode != 0) ? 1.0 : (tex.a * matAlpha * u_alpha);\n"
            "\n"
            "#ifdef CAVER_EDITOR_PROFILE\n"
            "        if (u_darknessIntensity > 0.0) {\n"
            "            float darkFactor = clamp(u_darknessIntensity, 0.0, 0.60);\n"
            "            finalRgb = mix(finalRgb, max(finalRgb * 0.45, vec3(0.12)), darkFactor);\n"
            "        }\n"
            "#else\n"
            "        if (u_darknessIntensity > 0.0) {\n"
            "            float darkFactor = clamp(u_darknessIntensity, 0.0, 1.0);\n"
            "            vec3 darkTint = max(u_darknessColor.rgb, vec3(0.12)) * 0.35;\n"
            "            finalRgb = mix(finalRgb, finalRgb * darkTint, darkFactor);\n"
            "        }\n"
            "#endif\n"
            "\n"
            "        if (u_flashActive != 0) {\n"
            "            finalRgb += u_flashColor.rgb * finalAlpha;\n"
            "        }\n"
            "\n"
            "        fragColor = vec4(finalRgb, finalAlpha);\n"
            "        return;\n"
            "    }\n"
            "#endif\n"
            "    {\n"
            "        vec4 c = primary * tex;\n"
            "        if (u_flashActive != 0) {\n"
            "            c.rgb += u_flashColor.rgb;\n"
            "        }\n"
            "        c.rgb = Energize(c.rgb) * u_alpha;\n"
            "        c.a *= u_alpha;\n"
            "        fragColor = c;\n"
            "    }\n"
            "}\n"
            "\n"
            "#endif\n";

        _setup(_vertex_code, _fragment_code, "WorldShaderGL3",
               56, _uniform_strings,
               0, nullptr,
               7, _texunit_pairs,
               13, _spec_pairs,
               1, _variant_defines);
    }
};

} // namespace Render
} // namespace Caver

#endif // CAVER_DESKTOP_EXPERIMENTAL

#endif // CAVER_RENDER_SHADER_GEN_WORLD_GLSL_H
