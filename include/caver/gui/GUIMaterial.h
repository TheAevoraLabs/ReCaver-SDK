#ifndef CAVER_GUI_MATERIAL_H
#define CAVER_GUI_MATERIAL_H

#include <cstdint>

namespace Caver {
class RenderingContext;

// Texture and all participating color inputs use the declared representation.
// In particular premultiplied tint/vertex RGB contains its own alpha factor.
// Opaque inputs have unit texture alpha; translucent tint is still associated.
enum class GUIAlphaEncoding : unsigned char { Premultiplied, Straight, Opaque };
enum class GUICompositing : unsigned char { Legacy, Standard, SoftTranslucent, Additive, Opaque };

struct GUIMaterial {
    GUIAlphaEncoding encoding = GUIAlphaEncoding::Premultiplied;
    GUICompositing mode = GUICompositing::Legacy;
};

// Optional named value registration. Identifiers are unique; registration
// returns a nonzero ownership token, or zero on invalid/duplicate input.
// Copy a registered material during widget initialization, never per frame.
// Unregister by token during plugin shutdown. Existing copied materials
// remain valid: the registry owns only values, never mod pointers/resources.
std::uint64_t RegisterGUIMaterial(const char* identifier, GUIMaterial material);
bool FindGUIMaterial(const char* identifier, GUIMaterial* material);
bool UnregisterGUIMaterial(std::uint64_t token);

enum class GUIMaterialSupport : unsigned char { Unsupported, Approximate, RGBOnly, Full };
// Static backend contract (runtime device/pipeline failure may still cause
// a logged legacy fallback). RGBOnly preserves ordinary opaque-target color
// but not necessarily associated alpha in an offscreen render target.
GUIMaterialSupport QueryGUIMaterialSupport(const RenderingContext*, GUIMaterial);

// Returns the innermost explicit draw material for this context, or nullptr.
// Borrowed pointer valid only for the enclosing synchronous draw scope.
const GUIMaterial* CurrentGUIMaterial(const RenderingContext*);

// Scope a material around a native GUI drawable's synchronous Draw call.
// Nested scopes restore prior blending and opacity. No original class layout
// changes or retained drawable pointers; ordinary legacy draws stay unchanged.
// Do not span a scene/context transition or use around world geometry.
class GUIMaterialScope {
public:
    GUIMaterialScope(RenderingContext* context, GUIMaterial material);
    ~GUIMaterialScope();
    GUIMaterialScope(const GUIMaterialScope&) = delete;
    GUIMaterialScope& operator=(const GUIMaterialScope&) = delete;
private:
    friend const GUIMaterial* CurrentGUIMaterial(const RenderingContext*);
    RenderingContext* context_;
    GUIMaterial material_;
    GUIMaterialScope* previous_;
    unsigned int savedSrc_, savedDst_;
    bool savedEnabled_;
    float savedAlpha_;
};

} // namespace Caver
#endif
