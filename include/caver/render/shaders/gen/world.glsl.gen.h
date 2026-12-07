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
        U_SPECGAIN,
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
        CAVER_EDITOR_PROFILE = (uint64_t(1) << 11),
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
            "u_specGain",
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
            "    vec3 nEye = inverse(transpose(mat3(modelViewMatrix))) * nRaw;\n"
            "    vec3 N = (u_rescaleNormal != 0)\n"
            "        ? nEye * length(mat3(modelViewMatrix)[0])\n"
            "        : nEye;\n"
            "    v_normal = (length(N) > 0.001) ? normalize(N) : vec3(0.0, 0.0, 1.0);\n"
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
            "uniform int u_editorUnlit;\n"
            "uniform vec4 u_editorObject;\n"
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
            "void main() {\n"
            "    // glEnable(GL_TEXTURE_2D) + GL_MODULATE: one bilinear tap.\n"
            "    vec4 tex = vec4(1.0);\n"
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
            "    if (IsGltf() && u_editorUnlit != 0) {\n"
            "        fragColor = GltfOutput(GltfAlbedo(tex.rgb), coverage);\n"
            "        return;\n"
            "    }\n"
            "    if (u_editorUnlit != 0 && u_lightingEnabled != 0) {\n"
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
            "            litSum += matDiff * vec3(0.70) * nDotL;\n"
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
            "        vec3 finalRgb = tex.rgb * clamp(litSum, 0.0, 1.0) * u_alpha;\n"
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
            "\n"
            "// ============================================================================\n"
            "//  TUNABLES\n"
            "// ============================================================================\n"
            "const vec3  kLuma            = vec3(0.299, 0.587, 0.114);\n"
            "\n"
            "const int   kBlockerTaps     = 12;\n"
            "const int   kFilterTaps      = 20;\n"
            "const float kSearchTexels    = 11.0;\n"
            "const float kMinPenumbra     = 1.25;\n"
            "const float kMaxPenumbra     = 11.0;\n"
            "\n"
            "const float kBicubicStart    = 0.60;\n"
            "const float kBicubicEnd      = 1.30;\n"
            "\n"
            "// ============================================================================\n"
            "//  UTILITY\n"
            "// ============================================================================\n"
            "float InterleavedGradientNoise(vec2 screenPos) {\n"
            "    vec3 magic = vec3(0.06711056, 0.00583715, 52.9829189);\n"
            "    return fract(magic.z * fract(dot(screenPos, magic.xy)));\n"
            "}\n"
            "\n"
            "#ifdef USE_PCSS\n"
            "// Fixed Vogel spirals rotated once per pixel for both PCSS tap loops.\n"
            "const vec2 kBlockerDisk[12] = vec2[12](\n"
            "    vec2( 0.204124,  0.000000), vec2(-0.260699,  0.238822), vec2( 0.039904, -0.454688),\n"
            "    vec2( 0.328595,  0.428593), vec2(-0.603011, -0.106664), vec2( 0.571225, -0.363367),\n"
            "    vec2(-0.191063,  0.710747), vec2(-0.364379, -0.701590), vec2( 0.790557,  0.288710),\n"
            "    vec2(-0.822442,  0.339493), vec2( 0.396471, -0.847237), vec2( 0.292983,  0.934074)\n"
            ");\n"
            "const vec2 kFilterDisk[20] = vec2[20](\n"
            "    vec2( 0.158114,  0.000000), vec2(-0.201937,  0.184991), vec2( 0.030910, -0.352200),\n"
            "    vec2( 0.254528,  0.331987), vec2(-0.467091, -0.082622), vec2( 0.442469, -0.281463),\n"
            "    vec2(-0.147997,  0.550542), vec2(-0.282247, -0.543449), vec2( 0.612363,  0.223634),\n"
            "    vec2(-0.637061,  0.262970), vec2( 0.307105, -0.656267), vec2( 0.226943,  0.723531),\n"
            "    vec2(-0.684010, -0.396397), vec2( 0.802421, -0.176410), vec2(-0.489705,  0.696555),\n"
            "    vec2(-0.113134, -0.873041), vec2( 0.694527,  0.585348), vec2(-0.934616,  0.038650),\n"
            "    vec2( 0.681730, -0.678413), vec2(-0.045610,  0.986367)\n"
            ");\n"
            "#endif\n"
            "\n"
            "// ============================================================================\n"
            "//  ALBEDO: Catmull-Rom (5-tap) smooth magnification.\n"
            "// ============================================================================\n"
            "#ifdef USE_CATMULL_ROM\n"
            "vec4 SampleCatmullRom5(vec2 uv) {\n"
            "    vec2 texSize = vec2(textureSize(u_texture, 0));\n"
            "    if (texSize.x < 2.0 || texSize.y < 2.0) return texture(u_texture, uv);\n"
            "    vec2 samplePos = uv * texSize;\n"
            "    vec2 texPos1 = floor(samplePos - 0.5) + 0.5;\n"
            "    vec2 f = samplePos - texPos1;\n"
            "\n"
            "    vec2 w0 = f * (-0.5 + f * (1.0 - 0.5 * f));\n"
            "    vec2 w1 = 1.0 + f * f * (-2.5 + 1.5 * f);\n"
            "    vec2 w2 = f * (0.5 + f * (2.0 - 1.5 * f));\n"
            "    vec2 w3 = f * f * (-0.5 + 0.5 * f);\n"
            "    vec2 w12 = w1 + w2;\n"
            "    vec2 offset12 = (abs(w12.x) > 1e-4 && abs(w12.y) > 1e-4) ? (w2 / w12) : vec2(0.0);\n"
            "\n"
            "    vec2 invSize = 1.0 / texSize;\n"
            "    vec2 p0  = (texPos1 - 1.0) * invSize;\n"
            "    vec2 p3  = (texPos1 + 2.0) * invSize;\n"
            "    vec2 p12 = (texPos1 + offset12) * invSize;\n"
            "\n"
            "    vec4 result = vec4(0.0);\n"
            "    result += textureLod(u_texture, vec2(p12.x, p0.y),  0.0) * (w12.x * w0.y);\n"
            "    result += textureLod(u_texture, vec2(p0.x,  p12.y), 0.0) * (w0.x  * w12.y);\n"
            "    result += textureLod(u_texture, vec2(p12.x, p12.y), 0.0) * (w12.x * w12.y);\n"
            "    result += textureLod(u_texture, vec2(p3.x,  p12.y), 0.0) * (w3.x  * w12.y);\n"
            "    result += textureLod(u_texture, vec2(p12.x, p3.y),  0.0) * (w12.x * w3.y);\n"
            "    float wSum = w12.x * w0.y + w0.x * w12.y + w12.x * w12.y + w3.x * w12.y + w12.x * w3.y;\n"
            "    if (abs(wSum) < 1e-5) return texture(u_texture, uv);\n"
            "    return clamp(result / wSum, 0.0, 1.0);\n"
            "}\n"
            "\n"
            "vec4 SampleAlbedo(vec2 uv) {\n"
            "    vec2 texSize = vec2(textureSize(u_texture, 0));\n"
            "    if (texSize.x < 2.0 || texSize.y < 2.0) {\n"
            "        return texture(u_texture, uv);\n"
            "    }\n"
            "    vec2 gx = dFdx(uv);\n"
            "    vec2 gy = dFdy(uv);\n"
            "    vec2 tx = gx * texSize;\n"
            "    vec2 ty = gy * texSize;\n"
            "    float footprint = sqrt(max(dot(tx, tx), dot(ty, ty)));\n"
            "    float t = smoothstep(kBicubicStart, kBicubicEnd, footprint);\n"
            "    if (t >= 0.999)\n"
            "        return textureGrad(u_texture, uv, gx, gy);\n"
            "    vec4 smooth_ = SampleCatmullRom5(uv);\n"
            "    if (t <= 0.001)\n"
            "        return smooth_;\n"
            "    return mix(smooth_, textureGrad(u_texture, uv, gx, gy), t);\n"
            "}\n"
            "#else\n"
            "vec4 SampleAlbedo(vec2 uv) {\n"
            "    return texture(u_texture, uv);\n"
            "}\n"
            "#endif\n"
            "\n"
            "// ============================================================================\n"
            "//  1. SHADOWS (Godot-inspired PCF5 / PCF13 + Swordigo-tuned PCSS)\n"
            "// ============================================================================\n"
            "float SampleSoftShadow(vec4 shadowCoord, float NdotL) {\n"
            "#if !defined(USE_PCSS) && !defined(USE_SHADOW_PCF13) && !defined(USE_SHADOW_PCF5)\n"
            "    return 1.0;\n"
            "#else\n"
            "    if (u_shadowEnabled == 0) return 1.0;\n"
            "    vec3 proj = shadowCoord.xyz / max(shadowCoord.w, 0.0001);\n"
            "    proj = proj * 0.5 + 0.5;\n"
            "    if (proj.z > 0.998 || proj.z < 0.002 ||\n"
            "        proj.x < 0.002 || proj.x > 0.998 ||\n"
            "        proj.y < 0.002 || proj.y > 0.998) {\n"
            "        return 1.0;\n"
            "    }\n"
            "    vec2 edgeFade = smoothstep(vec2(0.002), vec2(0.04), proj.xy) *\n"
            "                    (1.0 - smoothstep(vec2(0.96), vec2(0.998), proj.xy));\n"
            "    float borderWeight = edgeFade.x * edgeFade.y;\n"
            "\n"
            "    float baseBias = 0.0004 + 0.0008 * (1.0 - clamp(NdotL, 0.0, 1.0));\n"
            "\n"
            "#if defined(USE_SHADOW_PCF5)\n"
            "    float px = 1.0 / float(max(textureSize(u_shadowMap, 0).x, 1));\n"
            "    float zRef = proj.z - baseBias;\n"
            "    float avg = texture(u_shadowMap, vec3(proj.xy, zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2( px, 0.0), zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2(-px, 0.0), zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2(0.0,  px), zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2(0.0, -px), zRef));\n"
            "    float lit = avg * (1.0 / 5.0);\n"
            "    return mix(1.0, lit, borderWeight);\n"
            "#elif defined(USE_SHADOW_PCF13)\n"
            "    float px = 1.0 / float(max(textureSize(u_shadowMap, 0).x, 1));\n"
            "    float zRef = proj.z - baseBias;\n"
            "    float avg = texture(u_shadowMap, vec3(proj.xy, zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2( px * 2.0, 0.0), zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2(-px * 2.0, 0.0), zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2(0.0,  px * 2.0), zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2(0.0, -px * 2.0), zRef));\n"
            "    if (avg <= 0.000001) {\n"
            "        return mix(1.0, 0.0, borderWeight);\n"
            "    } else if (avg >= 4.999999) {\n"
            "        return 1.0;\n"
            "    }\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2( px, 0.0), zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2(-px, 0.0), zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2(0.0,  px), zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2(0.0, -px), zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2( px,  px), zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2(-px,  px), zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2( px, -px), zRef));\n"
            "    avg += texture(u_shadowMap, vec3(proj.xy + vec2(-px, -px), zRef));\n"
            "    float lit = avg * (1.0 / 13.0);\n"
            "    return mix(1.0, lit, borderWeight);\n"
            "#else // USE_PCSS\n"
            "    float texelWorld = (u_shadowParams.x > 0.0) ? u_shadowParams.x : 0.5;\n"
            "    float depthRange = (u_shadowParams.y > 0.0) ? u_shadowParams.y : 2000.0;\n"
            "    float lightSize  = (u_shadowParams.z > 0.0) ? u_shadowParams.z : 0.06;\n"
            "    vec2 texel = 1.0 / vec2(textureSize(u_shadowDepth, 0));\n"
            "\n"
            "    vec3 dpx = dFdx(proj);\n"
            "    vec3 dpy = dFdy(proj);\n"
            "    float det = dpx.x * dpy.y - dpx.y * dpy.x;\n"
            "    vec2 dzduv = vec2(0.0);\n"
            "    if (abs(det) > 1e-14) {\n"
            "        dzduv = vec2(dpx.z * dpy.y - dpy.z * dpx.y,\n"
            "                     dpy.z * dpx.x - dpx.z * dpy.x) / det;\n"
            "    }\n"
            "    dzduv = clamp(dzduv, vec2(-6.0), vec2(6.0));\n"
            "\n"
            "    float angle = InterleavedGradientNoise(gl_FragCoord.xy) * 6.2831853;\n"
            "    float rotationX = cos(angle);\n"
            "    float rotationY = sin(angle);\n"
            "    mat2 searchRotation = mat2(rotationX, rotationY, -rotationY, rotationX);\n"
            "    mat2 filterRotation = searchRotation * mat2(-0.128844, 0.991665, -0.991665, -0.128844);\n"
            "\n"
            "    float searchUV = kSearchTexels * texel.x;\n"
            "    float blockerSum = 0.0;\n"
            "    float blockerCnt = 0.0;\n"
            "    for (int i = 0; i < kBlockerTaps; ++i) {\n"
            "        vec2 off = (searchRotation * kBlockerDisk[i]) * searchUV;\n"
            "        float zRef = proj.z - baseBias + clamp(dot(off, dzduv), -0.004, 0.004);\n"
            "        float d = texture(u_shadowDepth, proj.xy + off).r;\n"
            "        if (d < zRef) {\n"
            "            blockerSum += d;\n"
            "            blockerCnt += 1.0;\n"
            "        }\n"
            "    }\n"
            "    if (blockerCnt < 0.5) return 1.0;\n"
            "\n"
            "    float blockerDepth = blockerSum / blockerCnt;\n"
            "    float distWorld = max(proj.z - blockerDepth, 0.0) * depthRange;\n"
            "    float penTexels = clamp(distWorld * lightSize / texelWorld, kMinPenumbra, kMaxPenumbra);\n"
            "\n"
            "    float lit = 0.0;\n"
            "    for (int i = 0; i < kFilterTaps; ++i) {\n"
            "        vec2 off = (filterRotation * kFilterDisk[i]) * penTexels * texel.x;\n"
            "        float zRef = proj.z - baseBias + clamp(dot(off, dzduv), -0.004, 0.004);\n"
            "        lit += texture(u_shadowMap, vec3(proj.xy + off, zRef));\n"
            "    }\n"
            "    lit /= float(kFilterTaps);\n"
            "    lit = lit * lit * (3.0 - 2.0 * lit);\n"
            "    return mix(1.0, lit, borderWeight);\n"
            "#endif\n"
            "#endif\n"
            "}\n"
            "\n"
            "// ============================================================================\n"
            "//  MATERIALS AND LIGHTING\n"
            "// ============================================================================\n"
            "// Swordigo authored surface grade, restored from Remaster V1 inside the V2\n"
            "// modular shader. Legacy painted surfaces only; glTF keeps its linear PBR path.\n"
            "// Call sites gate on USE_SWORDIGO_GRADE and !IsGltf().\n"
            "//\n"
            "// The masks here are intentionally conservative compared with V1: the earthy\n"
            "// cliff tint and the governor only touch low-saturation surfaces, so painted\n"
            "// characters and coloured props keep their authored colours.\n"
            "\n"
            "float GradeGrassMask(vec3 albedo) {\n"
            "    float greenExcess = albedo.g - max(albedo.r, albedo.b);\n"
            "    float greenDominance = (albedo.g - albedo.b) / max(albedo.g + albedo.b, 0.01);\n"
            "    float grassHue = smoothstep(0.08, 0.32, greenDominance) *\n"
            "                     smoothstep(-0.08, 0.18, albedo.g - albedo.r * 0.78);\n"
            "    float greenDominant = max(0.0, albedo.g - max(albedo.r, albedo.b) * 0.88);\n"
            "    return clamp(max(max(greenExcess * 3.8, greenDominant * 4.2), grassHue), 0.0, 1.0);\n"
            "}\n"
            "\n"
            "float GradeIceMask(vec3 albedo, int biomeId) {\n"
            "    float paleBlue = (albedo.b - albedo.r * 0.95) * smoothstep(0.35, 0.85, dot(albedo, kLuma));\n"
            "    float frost = (biomeId == 4) ? smoothstep(0.40, 0.90, dot(albedo, kLuma)) : 0.0;\n"
            "    return clamp(max(paleBlue * 3.0, frost), 0.0, 1.0);\n"
            "}\n"
            "\n"
            "float GradeStoneMask(vec3 albedo) {\n"
            "    float maxC = max(albedo.r, max(albedo.g, albedo.b));\n"
            "    float minC = min(albedo.r, min(albedo.g, albedo.b));\n"
            "    float sat = (maxC > 0.001) ? ((maxC - minC) / maxC) : 0.0;\n"
            "    return smoothstep(0.35, 0.08, sat);\n"
            "}\n"
            "\n"
            "vec3 GradeSurfaceAlbedo(vec3 albedo, vec3 worldNormal, int biomeId,\n"
            "                        out float grassMask, out float cliffMask, out float terrainMask) {\n"
            "    float isTop = clamp(worldNormal.y, 0.0, 1.0);\n"
            "    float isGroundTop = smoothstep(0.15, 0.65, worldNormal.y);\n"
            "    float isCliff = smoothstep(0.40, 0.85, abs(worldNormal.z));\n"
            "    float stoneMask = GradeStoneMask(albedo);\n"
            "\n"
            "    grassMask = GradeGrassMask(albedo) * isTop;\n"
            "    cliffMask = isCliff * stoneMask * (1.0 - isTop * 0.5);\n"
            "\n"
            "    vec3 graded = albedo;\n"
            "    if (grassMask > 0.05) {\n"
            "        vec3 moss = vec3(albedo.r * 0.22, albedo.g * 0.34, albedo.b * 0.18);\n"
            "        graded = mix(graded, moss, clamp(grassMask * 0.65, 0.0, 0.85));\n"
            "    }\n"
            "    if (cliffMask > 0.01) {\n"
            "        graded = mix(graded, albedo * vec3(0.68, 0.65, 0.62), cliffMask * 0.75);\n"
            "    }\n"
            "    float warm = clamp((albedo.r - albedo.b) * smoothstep(0.08, 0.28, albedo.g) * 1.8, 0.0, 1.0);\n"
            "    float woodMask = warm * (1.0 - grassMask) * (1.0 - cliffMask) * stoneMask;\n"
            "    graded = mix(graded, graded * vec3(1.04, 0.99, 0.94), woodMask * 0.50);\n"
            "\n"
            "    float iceMask = GradeIceMask(albedo, biomeId) * (1.0 - grassMask);\n"
            "    graded = mix(graded, graded * vec3(0.92, 0.98, 1.08), iceMask * 0.40);\n"
            "\n"
            "    terrainMask = clamp(isGroundTop + isCliff * stoneMask + grassMask * 0.5, 0.0, 1.0);\n"
            "    return clamp(graded, vec3(0.0), vec3(1.0));\n"
            "}\n"
            "\n"
            "// Soft luminance shoulder kept from V1 so large terrain planes and foliage\n"
            "// clumps cannot burn into one flat value.\n"
            "vec3 SoftLuminanceGovernor(vec3 rgb, float mask, float cap, float slope) {\n"
            "    if (mask <= 0.001)\n"
            "        return rgb;\n"
            "    float lum = dot(rgb, kLuma);\n"
            "    if (lum <= cap)\n"
            "        return rgb;\n"
            "    float scaled = (cap + (lum - cap) * slope) / lum;\n"
            "    return rgb * mix(1.0, scaled, clamp(mask, 0.0, 1.0));\n"
            "}\n"
            "struct SurfaceMaterial {\n"
            "    float roughness;\n"
            "    float reflectance;\n"
            "    float metallic;\n"
            "    float transmission;\n"
            "    vec3 gltfF0;\n"
            "    float specularGain;\n"
            "};\n"
            "\n"
            "// Authored response gain resolved from the bound asset family. Replaces the\n"
            "// old binary matte test, which silently removed every highlight from stone,\n"
            "// wood, cloth, foliage, snow and unknown assets.\n"
            "uniform float u_specGain;\n"
            "\n"
            "SurfaceMaterial ReadSurface() {\n"
            "    return SurfaceMaterial(u_surface.x, u_surface.y, u_surface.z, u_surface.w,\n"
            "                           vec3(0.0), clamp(u_specGain, 0.0, 1.0));\n"
            "}\n"
            "\n"
            "#ifdef USE_SURFACE_RELIEF\n"
            "vec3 SurfaceNormal(vec3 N, vec3 eyePos, vec3 paintedColor) {\n"
            "    if (u_surfaceRelief <= 0.0)\n"
            "        return N;\n"
            "\n"
            "    // Legacy diffuse maps already contain occlusion and brushwork. Treat their\n"
            "    // luminance as a small detail normal and limit it in screen space.\n"
            "    float luma = dot(paintedColor, kLuma);\n"
            "    vec3 dPdx = dFdx(eyePos);\n"
            "    vec3 dPdy = dFdy(eyePos);\n"
            "    vec3 r1 = cross(dPdy, N);\n"
            "    vec3 r2 = cross(N, dPdx);\n"
            "    float det = dot(dPdx, r1);\n"
            "    vec3 grad = sign(det) * (dFdx(luma) * r1 + dFdy(luma) * r2);\n"
            "    grad *= u_surfaceRelief / max(abs(det), 0.001);\n"
            "    return normalize(N - clamp(grad, vec3(-0.14), vec3(0.14)));\n"
            "}\n"
            "#endif\n"
            "\n"
            "float Pow5(float x) {\n"
            "    float x2 = x * x;\n"
            "    return x2 * x2 * x;\n"
            "}\n"
            "\n"
            "vec3 DirectSpecular(SurfaceMaterial surface, vec3 albedo, vec3 N, vec3 V, vec3 L, float nl) {\n"
            "    float gain = surface.specularGain;\n"
            "    if (nl <= 0.0 || gain <= 0.0)\n"
            "        return vec3(0.0);\n"
            "\n"
            "    vec3 sum = V + L;\n"
            "    vec3 H = sum * inversesqrt(max(dot(sum, sum), 0.0001));\n"
            "    float nh = max(dot(N, H), 0.0);\n"
            "    float nv = max(dot(N, V), 0.001);\n"
            "    float vh = clamp(dot(V, H), 0.0, 1.0);\n"
            "    float alpha = surface.roughness * surface.roughness;\n"
            "    float alpha2 = alpha * alpha;\n"
            "    float d = nh * nh * (alpha2 - 1.0) + 1.0;\n"
            "    float distribution = alpha2 / max(d * d, 0.0001);\n"
            "    float visV = nl * sqrt(nv * nv * (1.0 - alpha2) + alpha2);\n"
            "    float visL = nv * sqrt(nl * nl * (1.0 - alpha2) + alpha2);\n"
            "    float visibility = 0.5 / max(visV + visL, 0.001);\n"
            "    vec3 f0 = IsGltf() ? surface.gltfF0\n"
            "                      : mix(vec3(surface.reflectance), albedo, surface.metallic);\n"
            "    vec3 fresnel = f0 + (1.0 - f0) * Pow5(1.0 - vh);\n"
            "\n"
            "    // The authored light units are nonphysical and the maps bake highlights.\n"
            "    // A shoulder keeps small highlights readable on shiny surfaces. Metals\n"
            "    // keep the original lobe scale so their energy does not change.\n"
            "    float lobeScale = (surface.metallic > 0.0) ? 0.32 : 0.55;\n"
            "    float lobe = distribution * visibility * nl * lobeScale * gain;\n"
            "    return fresnel * (lobe / (1.0 + lobe));\n"
            "}\n"
            "\n"
            "float WrappedDiffuse(float nl, float wrap) {\n"
            "    return clamp((nl + wrap) / (1.0 + wrap), 0.0, 1.0);\n"
            "}\n"
            "// Matches Render::LightingEnvironment.\n"
            "const int kExterior = 0;\n"
            "const int kInterior = 1;\n"
            "const int kCavern = 2;\n"
            "const int kMenu = 3;\n"
            "\n"
            "vec3 EnvironmentIrradiance(vec3 worldNormal, float shadow) {\n"
            "    if (u_environment == kMenu)\n"
            "        return vec3(0.010, 0.013, 0.019);\n"
            "\n"
            "    vec3 base = vec3(0.33, 0.34, 0.36);\n"
            "    vec3 sky = vec3(0.58, 0.67, 0.81);\n"
            "    vec3 bounce = vec3(0.44, 0.37, 0.28);\n"
            "    float hemisphere = 0.26;\n"
            "    float darkFill = 0.25;\n"
            "    if (u_environment == kInterior) {\n"
            "        base = vec3(0.32, 0.28, 0.24);\n"
            "        sky = vec3(0.48, 0.49, 0.53);\n"
            "        bounce = vec3(0.47, 0.37, 0.27);\n"
            "        hemisphere = 0.14;\n"
            "        darkFill = 0.39;\n"
            "    } else if (u_environment == kCavern) {\n"
            "        base = vec3(0.26, 0.28, 0.30);\n"
            "        sky = vec3(0.33, 0.39, 0.47);\n"
            "        bounce = vec3(0.39, 0.32, 0.25);\n"
            "        hemisphere = 0.16;\n"
            "        darkFill = 0.33;\n"
            "    } else if (u_biomeId == 4) {\n"
            "        base = vec3(0.43, 0.48, 0.54);\n"
            "        sky = vec3(0.65, 0.75, 0.86);\n"
            "        bounce = vec3(0.54, 0.61, 0.71);\n"
            "    } else if (u_biomeId == 6) {\n"
            "        base = vec3(0.32, 0.26, 0.23);\n"
            "        sky = vec3(0.53, 0.36, 0.29);\n"
            "        bounce = vec3(0.65, 0.35, 0.21);\n"
            "    } else if (u_biomeId == 2 || u_biomeId == 3 || u_biomeId == 7) {\n"
            "        sky = vec3(0.47, 0.51, 0.64);\n"
            "        bounce = vec3(0.39, 0.35, 0.34);\n"
            "    }\n"
            "    vec3 authored = clamp(u_globalAmbient.rgb, vec3(0.0), vec3(0.85));\n"
            "    base = max(base, authored);\n"
            "    float above = max(worldNormal.y, 0.0);\n"
            "    float below = max(-worldNormal.y, 0.0);\n"
            "    vec3 irradiance = base + hemisphere * ((sky - base) * above + (bounce - base) * below);\n"
            "    float darkness = clamp(u_darknessIntensity, 0.0, 1.0);\n"
            "    vec3 darkTint = mix(vec3(0.82, 0.89, 1.0), clamp(u_darknessColor.rgb, 0.0, 1.0), 0.18);\n"
            "    vec3 envTint = mix(vec3(1.0), darkTint, darkness * 0.75);\n"
            "    return irradiance * envTint * mix(0.79, 1.0, shadow) * mix(1.0, darkFill, darkness);\n"
            "}\n"
            "\n"
            "vec3 CompressLight(vec3 color, float start, float strength) {\n"
            "    float luma = dot(color, kLuma);\n"
            "    float excess = max(luma - start, 0.0);\n"
            "    return color * ((start + excess / (1.0 + excess * strength)) / max(luma, start));\n"
            "}\n"
            "\n"
            "#ifdef USE_POINT_LIGHTS\n"
            "vec3 EvaluatePointLights(vec3 N, vec3 V, vec3 eyePos, vec3 albedo, SurfaceMaterial surface) {\n"
            "    float sceneGain = (u_environment == kInterior) ? 0.76 : 0.89;\n"
            "    if (u_environment == kMenu)\n"
            "        sceneGain = 0.07;\n"
            "\n"
            "    vec3 result = vec3(0.0);\n"
            "    for (int i = 0; i < u_pointLightCount; ++i) {\n"
            "        if (u_pointLightColor[i].a < 0.01)\n"
            "            continue;\n"
            "        vec4 light = u_pointLightPosRadius[i];\n"
            "        vec3 offset = light.xyz - eyePos;\n"
            "        vec3 distanceVector = offset;\n"
            "        if (u_is3DCamera == 0)\n"
            "            distanceVector.z *= 0.38;\n"
            "        float radius = max(light.w, 1.0);\n"
            "        float ratio2 = dot(distanceVector, distanceVector) / (radius * radius);\n"
            "        if (ratio2 >= 1.0)\n"
            "            continue;\n"
            "        if (u_is3DCamera == 0)\n"
            "            offset.z = max(offset.z, 22.0 + 0.32 * abs(offset.z));\n"
            "        vec3 L = offset * inversesqrt(max(dot(offset, offset), 0.0001));\n"
            "        float nl = dot(N, L);\n"
            "        float remaining = 1.0 - ratio2;\n"
            "        float attenuation = remaining * remaining / (1.0 + 3.0 * ratio2);\n"
            "        vec3 radiance = CompressLight(max(u_pointLightColor[i].rgb, vec3(0.0)), 0.85, 0.8);\n"
            "        vec3 diffuse = IsGltf()\n"
            "            ? albedo * (1.0 - surface.metallic) * (1.0 - surface.gltfF0) * max(nl, 0.0)\n"
            "            : albedo * (1.0 - surface.metallic * 0.45) * WrappedDiffuse(nl, 0.18);\n"
            "        vec3 specular = DirectSpecular(surface, albedo, N, V, L, max(nl, 0.0));\n"
            "        result += radiance * (diffuse + specular) * attenuation;\n"
            "    }\n"
            "    return result * sceneGain;\n"
            "}\n"
            "#endif\n"
            "\n"
            "void main() {\n"
            "    vec4 tex = vec4(1.0);\n"
            "    if (u_texturingEnabled != 0) {\n"
            "        if (IsGltf() || u_lightingEnabled == 0 || u_previewMode != 0)\n"
            "            tex = texture(u_texture, v_texcoord);\n"
            "        else {\n"
            "            tex = SampleAlbedo(v_texcoord);\n"
            "            if (tex.a < 0.01)\n"
            "                tex = texture(u_texture, v_texcoord);\n"
            "        }\n"
            "        if (!IsGltf() && tex.a < 0.01) discard;\n"
            "    }\n"
            "    float coverage = GltfCoverage(tex.a);\n"
            "    if (IsGltf())\n"
            "        ApplyGltfAlphaTest(coverage);\n"
            "    vec4 primary = (u_useVertexColor != 0) ? v_color : u_color;\n"
            "\n"
            "    if (IsGltf() && (u_lightingEnabled == 0 || u_gltfEmission.a != 0.0)) {\n"
            "        vec3 color = GltfAlbedo(tex.rgb);\n"
            "        if (u_flashActive != 0) color += u_flashColor.rgb;\n"
            "        fragColor = GltfOutput(color, coverage);\n"
            "        return;\n"
            "    }\n"
            "\n"
            "#ifdef USE_LIGHTING\n"
            "    if (u_lightingEnabled != 0) {\n"
            "        float normalSign = (IsGltf() && u_gltfAlpha.w != 0.0 && !gl_FrontFacing) ? -1.0 : 1.0;\n"
            "        vec3 N = normalize(v_normal) * normalSign;\n"
            "        vec3 V = normalize(vec3(-v_eyePos.xy, max(-v_eyePos.z, 0.001)));\n"
            "        vec3 vertexTint = (u_useVertexColor != 0) ? v_color.rgb : vec3(1.0);\n"
            "        float vertexAlpha = (u_useVertexColor != 0) ? v_color.a : 1.0;\n"
            "        vec3 albedo = tex.rgb * clamp(u_matDiffuse.rgb, 0.0, 1.0) * vertexTint;\n"
            "        if (IsGltf())\n"
            "            albedo = GltfAlbedo(tex.rgb);\n"
            "        float matAlpha = u_matDiffuse.a * vertexAlpha;\n"
            "\n"
            "        // Swordigo authored grade (legacy painted surfaces only). V2 shipped\n"
            "        // the raw albedo, which is what made the world read bright and flat.\n"
            "        float gradeGrass = 0.0;\n"
            "        float gradeCliff = 0.0;\n"
            "        float gradeTerrain = 0.0;\n"
            "#ifdef USE_SWORDIGO_GRADE\n"
            "        if (!IsGltf() && u_previewMode == 0)\n"
            "            albedo = GradeSurfaceAlbedo(albedo, v_worldNormal, u_biomeId,\n"
            "                                        gradeGrass, gradeCliff, gradeTerrain);\n"
            "#endif\n"
            "\n"
            "        SurfaceMaterial surface = ReadSurface();\n"
            "        if (IsGltf()) {\n"
            "            N = ApplyGltfNormal(N);\n"
            "            vec3 specularColor = u_gltfSpecular.rgb;\n"
            "            if ((u_gltfMapMask & 1) != 0) {\n"
            "                vec4 packedSurface = texture(u_gltfSurfaceMap, v_surfaceUV);\n"
            "                if (u_gltfSpecular.a != 0.0) {\n"
            "                    surface.roughness = max(0.045, 1.0 - (1.0 - surface.roughness) * packedSurface.a);\n"
            "                    specularColor *= GltfToLinear(packedSurface.rgb);\n"
            "                } else {\n"
            "                    surface.roughness = max(0.045, surface.roughness * packedSurface.g);\n"
            "                    surface.metallic *= packedSurface.b;\n"
            "                }\n"
            "            }\n"
            "            surface.gltfF0 = clamp(mix(specularColor, albedo, surface.metallic), 0.0, 1.0);\n"
            "        }\n"
            "#ifdef USE_SURFACE_RELIEF\n"
            "        if (u_previewMode == 0)\n"
            "            N = SurfaceNormal(N, v_eyePos, tex.rgb);\n"
            "#endif\n"
            "\n"
            "        float darkness = clamp(u_darknessIntensity, 0.0, 1.0);\n"
            "        vec3 L = normalize(u_keyLightDir);\n"
            "        float nl = dot(N, L);\n"
            "        float shadowMix = (u_biomeId == 4) ? 0.55 : 0.66;\n"
            "        float shadow = (u_previewMode != 0) ? 1.0 : mix(1.0, SampleSoftShadow(v_shadowCoord, max(nl, 0.0)), shadowMix);\n"
            "        vec3 ambient = EnvironmentIrradiance(normalize(v_worldNormal) * normalSign, shadow) * 0.86;\n"
            "        vec3 ambientAlbedo = tex.rgb * vertexTint * max(clamp(u_matAmbient.rgb, 0.0, 1.0),\n"
            "                                                       clamp(u_matDiffuse.rgb, 0.0, 1.0) * 0.78);\n"
            "        if (IsGltf())\n"
            "            ambientAlbedo = albedo * (1.0 - surface.metallic * 0.8) * GltfOcclusion();\n"
            "        vec3 lit = ambientAlbedo * ambient;\n"
            "        vec3 key = u_keyLightColor * (shadow * mix(1.0, 0.035, darkness));\n"
            "        float wrap = mix(0.12, 0.30, surface.transmission);\n"
            "        // Terrain tops receive a reduced key so painted ground cannot flatten\n"
            "        // into one bright value (the V1 ground dim, reintroduced softer).\n"
            "        float groundDim = 1.0;\n"
            "#ifdef USE_SWORDIGO_GRADE\n"
            "        if (!IsGltf() && u_previewMode == 0)\n"
            "            groundDim = mix(1.0, 0.62, smoothstep(0.15, 0.65, v_worldNormal.y) * gradeGrass);\n"
            "#endif\n"
            "        vec3 diffuse = albedo * (1.0 - surface.metallic * 0.45) * WrappedDiffuse(nl, wrap) * groundDim;\n"
            "        if (IsGltf()) {\n"
            "            diffuse = albedo * (1.0 - surface.metallic) * (1.0 - surface.gltfF0) * max(nl, 0.0);\n"
            "        }\n"
            "        vec3 specular = DirectSpecular(surface, albedo, N, V, L, max(nl, 0.0));\n"
            "        lit += key * (diffuse + specular);\n"
            "#ifdef USE_SWORDIGO_GRADE\n"
            "        if (!IsGltf() && u_previewMode == 0) {\n"
            "            // V1 fresnel rim and backlit foliage transmission, kept subtle and\n"
            "            // excluded from terrain so ground never gets a plastic edge.\n"
            "            float fres = pow(clamp(1.0 - max(dot(N, V), 0.0), 0.0, 1.0), 3.0) * (1.0 - gradeTerrain);\n"
            "            lit += key * (fres * 0.10) + vec3(0.55, 0.68, 0.95) * (fres * 0.10);\n"
            "            float leaf = gradeGrass * 0.40 * fres * clamp(nl + 0.20, 0.0, 1.0) * shadow * (1.0 - gradeTerrain);\n"
            "            lit += vec3(0.55, 1.10, 0.30) * (leaf * 0.35);\n"
            "        }\n"
            "#endif\n"
            "\n"
            "#ifdef USE_THIN_TRANSMISSION\n"
            "        // Thin leaves and packed snow transmit light at the edges. Matte\n"
            "        // opaque materials receive no synthetic rim highlight.\n"
            "        if (surface.transmission > 0.0) {\n"
            "            float edge = 1.0 - clamp(dot(N, V), 0.0, 1.0);\n"
            "            float backlight = max(dot(-N, L), 0.0);\n"
            "            lit += key * albedo * (edge * edge * backlight * surface.transmission * 0.48);\n"
            "        }\n"
            "#endif\n"
            "\n"
            "#ifdef USE_POINT_LIGHTS\n"
            "        lit += EvaluatePointLights(N, V, v_eyePos, albedo, surface);\n"
            "#endif\n"
            "        vec3 emission = (u_matEmission.a <= 1.05) ? max(u_matEmission.rgb, vec3(0.0)) * albedo : vec3(0.0);\n"
            "        if (IsGltf()) {\n"
            "            vec3 result = CompressLight(lit, 0.78, 2.0) + GltfEmission();\n"
            "            if (u_flashActive != 0) result += u_flashColor.rgb;\n"
            "            fragColor = GltfOutput(result, coverage);\n"
            "            return;\n"
            "        }\n"
            "        vec3 graded = CompressLight(lit, 0.78, 2.0) + emission;\n"
            "#ifdef USE_SWORDIGO_GRADE\n"
            "        if (!IsGltf() && u_previewMode == 0)\n"
            "            graded = SoftLuminanceGovernor(graded, gradeTerrain, 0.52, 0.35);\n"
            "#endif\n"
            "        vec3 finalRgb = graded * u_alpha;\n"
            "        float finalAlpha = (u_previewMode != 0) ? 1.0 : (tex.a * matAlpha * u_alpha);\n"
            "\n"
            "        if (u_flashActive != 0) finalRgb += u_flashColor.rgb * finalAlpha;\n"
            "        fragColor = vec4(finalRgb, finalAlpha);\n"
            "        return;\n"
            "    }\n"
            "#endif\n"
            "    {\n"
            "        vec4 c = primary * tex;\n"
            "        if (u_flashActive != 0) c.rgb += u_flashColor.rgb;\n"
            "        c.rgb *= u_alpha;\n"
            "        c.a *= u_alpha;\n"
            "\n"
            "        if (u_matEmission.a > 1.5 && u_matEmission.a < 2.5) {\n"
            "            fragColor = c;\n"
            "            return;\n"
            "        } else if (u_matEmission.a > 2.5) {\n"
            "            float luma = dot(c.rgb, kLuma);\n"
            "            float core = smoothstep(0.30, 0.95, luma);\n"
            "            vec3 hot = c.rgb * vec3(1.0, 0.97, 0.90) + c.rgb * vec3(0.10, 0.08, 0.05) * core;\n"
            "            c.rgb = mix(c.rgb, hot, 0.5) * (1.0 + core * 1.35);\n"
            "        }\n"
            "        fragColor = c;\n"
            "    }\n"
            "}\n"
            "#endif // !USE_VANILLA\n";

        _setup(_vertex_code, _fragment_code, "WorldShaderGL3",
               50, _uniform_strings,
               0, nullptr,
               7, _texunit_pairs,
               12, _spec_pairs,
               1, _variant_defines);
    }
};

} // namespace Render
} // namespace Caver

#endif // CAVER_DESKTOP_EXPERIMENTAL

#endif // CAVER_RENDER_SHADER_GEN_WORLD_GLSL_H
