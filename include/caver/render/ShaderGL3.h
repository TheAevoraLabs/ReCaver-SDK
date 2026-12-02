// ShaderGL3.h - Godot-inspired OpenGL 3.3 Core shader manager for CaverEngine.
// Supports #[modes] (variants), #[specializations] (64-bit feature masks),
// lazy (variant, specialization_mask) compilation and caching, uniform/texunit
// lookup, and UBO binding helpers.
// Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_RENDER_SHADERGL3_H
#define CAVER_RENDER_SHADERGL3_H

#ifdef CAVER_DESKTOP_EXPERIMENTAL

#include "GL3Loader.h"

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace Caver {
namespace Render {

class ShaderGL3 {
public:
    struct TexUnitPair {
        const char* name;
        int index;
    };

    struct UBOPair {
        const char* name;
        int index;
    };

    struct Specialization {
        const char* name;
        bool default_value;
    };

    ShaderGL3();
    virtual ~ShaderGL3();

    ShaderGL3(const ShaderGL3&) = delete;
    ShaderGL3& operator=(const ShaderGL3&) = delete;

    // Initializes stage templates and optional global preprocessor defines.
    // Safe to call multiple times; subsequent calls are no-ops unless Shutdown() was called.
    void Initialize(const char* p_general_defines = "");

    // Deletes all compiled OpenGL programs and shaders for this ShaderGL3 instance.
    void Shutdown();

    bool IsInitialized() const { return m_initialized; }

    // Binds a UBO buffer to the given binding index (GL_UNIFORM_BUFFER).
    static void BindUBOBase(GL3Uint p_binding_index, GL3Uint p_buffer);

    // Queries/updates uniform block binding on the currently bound program.
    GL3Uint GetUniformBlockIndex(const char* p_block_name) const;
    void SetUniformBlockBinding(const char* p_block_name, GL3Uint p_binding_index) const;

    // Returns the OpenGL program ID for the currently bound (variant, specialization), or 0.
    GL3Uint GetCurrentProgramId() const {
        return m_currentProgram ? m_currentProgram->id : 0;
    }

    // Returns (and lazily compiles if needed) the OpenGL program ID for (variant, specialization).
    GL3Uint GetProgramId(int p_variant, uint64_t p_specialization);

    uint64_t GetDefaultSpecializationMask() const { return m_specializationDefaultMask; }
    int GetVariantCount() const { return m_variantCount; }
    int GetSpecializationCount() const { return m_specializationCount; }
    const char* GetName() const { return m_name.c_str(); }

protected:
    struct CompiledProgram {
        GL3Uint id = 0;
        GL3Uint vert_id = 0;
        GL3Uint frag_id = 0;
        std::vector<GL3Int> uniform_locations;
        bool ok = false;
    };

    virtual void _Init() = 0;

    void _setup(const char* p_vertex_code,
                const char* p_fragment_code,
                const char* p_name,
                int p_uniform_count,
                const char* const* p_uniform_names,
                int p_ubo_count,
                const UBOPair* p_ubos,
                int p_texunit_count,
                const TexUnitPair* p_tex_units,
                int p_specialization_count,
                const Specialization* p_specializations,
                int p_variant_count,
                const char* const* p_variants);

    bool _bind_shader(int p_variant, uint64_t p_specialization);
    GL3Int _get_uniform(int p_which, int p_variant, uint64_t p_specialization);
    GL3Int _get_current_uniform(int p_which) const;

private:
    bool _ensure_initialized();
    CompiledProgram* _get_or_compile(int p_variant, uint64_t p_specialization);
    void _compile_specialization(CompiledProgram& p_out, int p_variant, uint64_t p_specialization);
    std::string _build_stage_code(int p_variant, uint64_t p_specialization, bool p_is_vertex) const;
    void _apply_bindings_and_fetch_uniforms(CompiledProgram& p_prog);

    std::string m_name;
    std::string m_generalDefines;
    std::string m_vertexCode;
    std::string m_fragmentCode;

    const char* const* m_uniformNames = nullptr;
    int m_uniformCount = 0;
    const UBOPair* m_uboPairs = nullptr;
    int m_uboCount = 0;
    const TexUnitPair* m_texunitPairs = nullptr;
    int m_texunitCount = 0;
    const Specialization* m_specializations = nullptr;
    int m_specializationCount = 0;
    uint64_t m_specializationDefaultMask = 0;
    const char* const* m_variantDefines = nullptr;
    int m_variantCount = 0;

    std::vector<std::unordered_map<uint64_t, CompiledProgram>> m_variants;
    CompiledProgram* m_currentProgram = nullptr;
    int m_currentVariant = -1;
    uint64_t m_currentSpecialization = 0;
    bool m_initialized = false;
};

} // namespace Render
} // namespace Caver

#endif // CAVER_DESKTOP_EXPERIMENTAL

#endif // CAVER_RENDER_SHADERGL3_H
