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
