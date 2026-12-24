# Native GUI materials (Project Prism)

Opt in at the draw call. Unchanged widgets use their established renderer
behavior. This example uses stock premultiplied textures and tint. A named
material is a small value, not a shader or GPU resource; resolve once on
initialization and unregister with your token on mod shutdown.

```cpp
#include <caver/gui/GUIMaterial.h>
#include <caver/gui/GUITexturedRect.h>
#include <caver/render/RenderingContext.h>

using namespace Caver;
std::uint64_t panelToken = 0;
GUIMaterial panel{GUIAlphaEncoding::Premultiplied, GUICompositing::Standard};

void SetupMaterials() {
    panelToken = RegisterGUIMaterial("example.panel",
        {GUIAlphaEncoding::Premultiplied, GUICompositing::SoftTranslucent});
    if (panelToken) FindGUIMaterial("example.panel", &panel);
}

void DrawPanel(RenderingContext* context, const GUITexturedRect& quad,
               const GUITexturedRect& glow) {
    GUIMaterial resolved = panel;
    if (QueryGUIMaterialSupport(context, resolved) == GUIMaterialSupport::Unsupported)
        resolved.mode = GUICompositing::Legacy;
    {
        GUIMaterialScope scope(context, resolved);
        quad.Draw(context);
    }
    {
        GUIMaterialScope scope(context,
            {GUIAlphaEncoding::Premultiplied, GUICompositing::Additive});
        glow.Draw(context);
    }
}

void ShutdownMaterials() {
    if (panelToken) UnregisterGUIMaterial(panelToken);
    panelToken = 0;
}
```

For straight RGBA, declare Straight and use unassociated tint. For equivalent
filtered transparent edges, associate the image before upload and declare
Premultiplied. On FFP, straight Soft degrades to Standard; RGBOnly means
offscreen alpha may differ. For exact transparent-target compositing,
choose a supported contract. Opaque is for genuinely full-opacity content.
Scopes are synchronous and must not span a context or scene transition.
No shader is necessary. Use the existing drawable color and alpha APIs
for tint and opacity.
