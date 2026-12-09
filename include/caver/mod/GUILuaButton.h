#pragma once

#include "ModSupport.h"

#if CAVER_MOD_ENABLED

#include "caver/core/Color.h"
#include "caver/core/Geometry2D.h"
#include "caver/gui/FontText.h"
#include <string>
#include <boost/shared_ptr.hpp>
#include <boost/intrusive_ptr.hpp>

struct lua_State;

namespace Caver {

class RenderingContext;
class Texture;

namespace Mod {

enum class ButtonCoordinateMode {
    Normalized, // 0.0 to 1.0 (relative to screen width/height)
    Pixels      // Absolute screen pixel coordinates
};

class GUILuaButton {
public:
    explicit GUILuaButton(int id);
    ~GUILuaButton();

    int GetId() const { return m_id; }
    void SetTag(const std::string& tag) { m_tag = tag; }
    const std::string& GetTag() const { return m_tag; }

    // Position & Sizing
    void UseKiwiLayout() { m_kiwiLayout = true; }
    void SetPosition(float x, float y, ButtonCoordinateMode mode = ButtonCoordinateMode::Normalized);
    Vector2 GetPosition() const { return m_pos; }
    float GetPositionX() const { return m_pos.x; }
    float GetPositionY() const { return m_pos.y; }
    ButtonCoordinateMode GetCoordinateMode() const { return m_coordMode; }

    void SetSize(float width, float height);
    Vector2 GetSize() const { return m_size; }
    float GetWidth() const { return m_size.x; }
    float GetHeight() const { return m_size.y; }

    void SetCornerRadius(float radius) { m_radius = radius; }
    float GetCornerRadius() const { return m_radius; }

    void SetScaling(float scale) { m_scale = scale; }
    float GetScaling() const { return m_scale; }

    void SetAlpha(float alpha);
    float GetAlpha() const { return m_alpha; }

    void SetVisible(bool visible) { m_visible = visible; }
    bool IsVisible() const { return m_visible; }

    void SetClickable(bool clickable) { m_clickable = clickable; }
    bool IsClickable() const { return m_clickable; }

    void SetMovable(bool movable) { m_movable = movable; }
    bool IsMovable() const { return m_movable; }

    // Text & Styling
    void SetText(const std::string& text);
    const std::string& GetText() const { return m_text; }

    void SetTextColor(const Color& color);
    void SetBackgroundColor(const Color& color);
    void SetBorderColor(const Color& color);
    void SetBorderWidth(float width) { m_borderWidth = width; }
    void SetTextScale(float scale) { m_textScale = scale; }
    void SetBackgroundResource(const std::string& normalRes, const std::string& pressedRes = "");

    // State Queries
    bool IsPressed() {
        if (m_clickedLatch) {
            m_clickedLatch = false;
            return true;
        }
        return false;
    }
    bool IsDown() const { return m_isPressed; }
    bool IsDragging() const { return m_isDragging; }
    bool IsDeleted() const { return m_isDeleted; }
    void Delete();

    Rectangle GetScreenBounds(float screenW, float screenH) const;
    Vector2 GetScreenCenter(float screenW, float screenH) const;

    // Tick & Render
    void Update(float deltaTime);
    void Draw(RenderingContext* context, float screenW, float screenH);

    // Touch Event Dispatch
    bool OnTouchBegan(const Vector2& windowPoint, int touchId, float screenW, float screenH);
    bool OnTouchMoved(const Vector2& windowPoint, int touchId, float screenW, float screenH);
    bool OnTouchEnded(const Vector2& windowPoint, int touchId, float screenW, float screenH);

    // Lua Callback Registrations
    void SetOnClickRef(lua_State* L, int funcIndex);
    void SetOnPressRef(lua_State* L, int funcIndex);
    void SetOnReleaseRef(lua_State* L, int funcIndex);

private:
    int m_id;
    std::string m_tag;
    Vector2 m_pos;
    ButtonCoordinateMode m_coordMode;
    Vector2 m_size;
    bool m_sizeNormalized;
    bool m_kiwiLayout = false;
    float m_radius;
    float m_scale;
    float m_currentScaleAnim; // Spring feedback: 1.0 normal, 0.92 pressed
    float m_alpha;
    bool m_visible;
    bool m_clickable;
    bool m_movable;
    bool m_isDeleted;

    // Interactive state
    bool m_isPressed;
    bool m_clickedLatch;
    float m_cooldownTimer;
    bool m_isDragging;
    int m_activeTouchId;
    Vector2 m_dragOffset;

    // Visual attributes
    Color m_bgColor;
    Color m_borderColor;
    Color m_textColor;
    float m_borderWidth;
    float m_textScale;
    std::string m_text;

    // Text engine
    boost::shared_ptr<FontText> m_fontText;
    bool m_textDirty;
    bool m_customSurface;

    // Optional textured icon/background
    std::string m_bgResource;
    std::string m_bgPressedResource;
    boost::intrusive_ptr<Texture> m_bgTexture;
    boost::intrusive_ptr<Texture> m_bgPressedTexture;
    bool m_bgTexDirty;

    // Lua callback references
    lua_State* m_luaState;
    int m_onClickRef;
    int m_onPressRef;
    int m_onReleaseRef;

    void FireCallback(int ref);
    void RebuildText();
};

} // namespace Mod
} // namespace Caver

#endif // CAVER_MOD_ENABLED
