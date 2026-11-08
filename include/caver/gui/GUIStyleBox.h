#ifndef CAVER_GUISTYLEBOX_H
#define CAVER_GUISTYLEBOX_H

#include <boost/intrusive_ptr.hpp>
#include "../core/Color.h"
#include "../core/Rectangle.h"
#include "../core/Vector2.h"
#include "../render/RenderingContext.h"
#include "../render/Texture.h"

namespace Caver {

class GUIStyleBox {
public:
    GUIStyleBox();
    ~GUIStyleBox();

    // Fluent configuration
    GUIStyleBox& SetBackground(const Color& color);
    GUIStyleBox& SetGradient(const Color& top, const Color& bottom);
    GUIStyleBox& SetBorder(const Color& color, float width = 1.0f);
    GUIStyleBox& SetCornerRadius(float radius);
    GUIStyleBox& SetShadow(const Color& color, const Vector2& offset = Vector2(0.0f, 2.0f), float spread = 2.0f);
    GUIStyleBox& SetPadding(float top, float right, float bottom, float left);
    GUIStyleBox& SetPadding(float uniformPadding);
    GUIStyleBox& SetNinePatch(const boost::intrusive_ptr<Texture>& tex, float top, float right, float bottom, float left);

    // Drawing
    void Draw(RenderingContext* context, const Rectangle& rect) const;

    // Presets
    static GUIStyleBox Solid(const Color& bg, float radius = 0.0f);
    static GUIStyleBox Gradient(const Color& top, const Color& bottom, float radius = 0.0f);
    static GUIStyleBox Card(const Color& bg, const Color& border = Color(255, 255, 255, 35), float radius = 6.0f, float borderWidth = 1.0f);
    static GUIStyleBox Glass(const Color& tint = Color(24, 28, 38, 200), float radius = 8.0f);
    static GUIStyleBox ButtonDefault();
    static GUIStyleBox ButtonHover();
    static GUIStyleBox ButtonPressed();
    static GUIStyleBox ButtonDisabled();

public:
    Color backgroundColor;
    bool useGradient;
    Color gradientTopColor;
    Color gradientBottomColor;

    Color borderColor;
    float borderWidth;
    float cornerRadius;

    bool drawShadow;
    Color shadowColor;
    Vector2 shadowOffset;
    float shadowSpread;

    float paddingTop;
    float paddingRight;
    float paddingBottom;
    float paddingLeft;

    // 9-slice texture support
    boost::intrusive_ptr<Texture> texture;
    float patchTop;
    float patchRight;
    float patchBottom;
    float patchLeft;
};

} // namespace Caver

#endif // CAVER_GUISTYLEBOX_H
