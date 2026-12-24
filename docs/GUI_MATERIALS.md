# Alpha and compositing contracts

Let c be the product of the sampled texel and supplied color (uniform or
vertex tint). Their declared representation must agree: associated RGB has
its alpha included; straight color does not. An opaque texture has alpha 1,
with associated tint. Let o be inherited context opacity, coverage A=c.a*o,
and P=c.rgb*o for associated material, or c.rgb*c.a*o for straight material.
No automatic alpha guessing. Use Image::PremultiplyAlpha at upload when
equivalent associated edge filtering is required.

| Mode | RGB output | Destination alpha |
|---|---|---|
| Standard | P + D*(1-A) | A + Da*(1-A) |
| Soft Translucent | P*A + D*(1-A) | A + Da*(1-A) |
| Additive | P + D | A + Da*(1-A) |
| Opaque | c.rgb | 1 |
| Legacy | unmodified historical renderer equation | historical renderer equation |

Opaque is exclusively for opaque content at full opacity. Transparent
content must use Standard, Soft or Additive. Soft deliberately weights
emission by coverage while leaving destination coverage alone, not lowered
ordinary opacity. Clamp on normalized targets is the native framebuffer's
behavior.

GL3 and Vulkan normalize straight inputs to associated shader output;
ordinary GL1 uses straight source-alpha blending plus alpha-only animation
modulation. Associated Soft on GL1 uses SRC_ALPHA blending with both RGB
and alpha modulated by opacity. Straight Soft on GL1 falls back to Standard
because a second coverage weight cannot be expressed portably with the
available fixed-function stages. QueryGUIMaterialSupport exposes this
approximation. Where glBlendFuncSeparate/core/EXT/OES is unavailable,
straight/soft or additive RGB still works but offscreen destination alpha
may not match the mathematically defined equation. Query reports RGBOnly.
No GPU synchronization is added for the effect.

Equivalent straight/premultiplied *texels* do not interpolate equivalently
across transparent edges under bilinear filtering; premultiply at explicit
upload to guarantee identical filtered edges rather than claiming shader
post-sample multiplication can undo filtering. Match color representation
on all participating inputs. The engine's existing GUI color domain and
texture filtering are retained; this is not a new linear/sRGB conversion.
