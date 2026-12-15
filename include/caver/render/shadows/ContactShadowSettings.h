// ContactShadowSettings.h — Settings, persistence, and telemetry for the
// Caver Contact Shadow System.
// Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_RENDER_SHADOWS_CONTACTSHADOWSETTINGS_H
#define CAVER_RENDER_SHADOWS_CONTACTSHADOWSETTINGS_H

#include <cstdint>
#include <string>

namespace Caver {

class RenderingContext;

enum ContactShadowMode {
    kContactShadowOff = 0,
    kContactShadowOriginal = 1,
    kContactShadowEnhanced = 2,
    kContactShadowModeCount = 3
};

// Orthogonal shading mode override for A/B benchmarking and fallback testing.
// Auto uses procedural shading when Enhanced is active on supported backends
// (GL3, GLES3, WebGL2, Vulkan), and textured shading for Original/GLES1.
enum ContactShadowShading {
    kContactShadowShadingAuto = 0,
    kContactShadowShadingTextured = 1,
    kContactShadowShadingProcedural = 2
};

struct ContactShadowMetrics {
    uint64_t frameIndex;
    double cpuGenerateMs;
    double submitCpuMs; // CPU wall time to queue the draw, not a GPU timer.
    uint32_t casterCount;
    uint32_t visibleCasters;
    uint32_t renderedCasters;
    uint32_t cacheHits;
    uint32_t cacheMisses;
    uint32_t collisionQueries;
    uint32_t segmentCount;
    uint32_t vertexCount;
    uint32_t uploadedBytes;
    uint32_t drawCalls;
    uint32_t meshTriangles;
    uint32_t riserTriangles;
    uint32_t proceduralDraws;
};

// Persisted user preference in <DocumentsDirectory>/contact_shadows.txt.
ContactShadowMode ContactShadowGetMode();
void ContactShadowSetMode(ContactShadowMode mode);
const char* ContactShadowModeName(ContactShadowMode mode);
const char* ContactShadowModeToken(ContactShadowMode mode);
bool ContactShadowModeFromToken(const std::string& token, ContactShadowMode* out);
bool ContactShadowLoad(const std::string& directory, ContactShadowMode* out);
bool ContactShadowSave(const std::string& directory, ContactShadowMode mode);

// True when `context` supports the Enhanced contact shadow pipeline (GL3,
// GLES3/WebGL2, or Vulkan; false on GLES1 or CAVER_ORIGINAL).
bool ContactShadowSupportsEnhanced(const RenderingContext* context);

// Effective runtime mode after clamping unsupported backends to Original.
ContactShadowMode ContactShadowEffectiveMode(const RenderingContext* context);

// Shading override (Auto by default; overrideable for benchmarking).
ContactShadowShading ContactShadowGetShadingOverride();
void ContactShadowSetShadingOverride(ContactShadowShading shading);
bool ContactShadowUsesProceduralShader(const RenderingContext* context);

// Last-frame telemetry for benchmarks and diagnostics.
const ContactShadowMetrics& ContactShadowGetLastMetrics();
void ContactShadowSetLastMetrics(const ContactShadowMetrics& metrics);
void ContactShadowResetMetrics();

} // namespace Caver

#endif // CAVER_RENDER_SHADOWS_CONTACTSHADOWSETTINGS_H
