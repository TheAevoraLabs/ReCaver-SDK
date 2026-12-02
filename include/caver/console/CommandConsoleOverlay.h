// ReCaver Minecraft-Style Developer Command Console Overlay
// Credit: Quantum Creeper / Aevora Labs
// Built with direct 2-batch Sprite rendering (untinted quad batch + glyph batch)
// for crisp in-game '/' commands, Lua REPL, and floating autocomplete.

#ifndef CAVER_CONSOLE_COMMANDCONSOLEOVERLAY_H
#define CAVER_CONSOLE_COMMANDCONSOLEOVERLAY_H

#if !defined(CAVER_ORIGINAL)

#include <boost/intrusive_ptr.hpp>
#include <boost/shared_ptr.hpp>
#include <deque>
#include <string>
#include <vector>

#include "../core/Color.h"
#include "../gui/GUITextFieldImpl.h"
#include "../gui/GUIView.h"
#include "../render/Sprite.h"
#include "../text/GUIContextMenu.h"
#include "../text/TextEditController.h"

namespace Caver {

class Font;
class GameSceneView;
class GameViewController;
class RenderingContext;
class Texture;

namespace Console {

struct ConsoleOutputLine {
    std::string text;
    Color color;
    float age;

    ConsoleOutputLine() : age(0.0f) {
        color.r = 255;
        color.g = 255;
        color.b = 255;
        color.a = 255;
    }

    ConsoleOutputLine(const std::string& t, const Color& c)
        : text(t), color(c), age(0.0f) {}
};

class CommandConsoleOverlay : public GUIView, public ITextInputDelegate {
public:
    explicit CommandConsoleOverlay(GameSceneView* ownerSceneView = nullptr);
    ~CommandConsoleOverlay() override;

    static CommandConsoleOverlay* ActiveOverlay();

    void Open(bool startWithSlash);
    void Close();
    void Toggle(bool startWithSlash);
    bool IsOpen() const { return m_isOpen; }

    void AddOutput(const std::string& text, const Color& color);
    void ClearOutput();

    void HandleTab();
    void HandleHistoryUp();
    void HandleHistoryDown();
    void ScrollLines(int delta);

    // Context menu & text editing / mouse interaction
    bool IsContextMenuOpen() const { return m_contextMenu.IsVisible(); }
    void DismissContextMenu() { m_contextMenu.Hide(); }
    void HandleTextInput(const char* text);
    void HandleBackspace(bool word);
    void HandleDelete(bool word);
    void HandleMoveLeft(bool extend, bool word);
    void HandleMoveRight(bool extend, bool word);
    void HandleMoveHome(bool extend);
    void HandleMoveEnd(bool extend);
    void HandleSelectAll();
    void HandleCopy();
    void HandleCut();
    void HandlePaste();
    void HandleUndo();
    void HandleRedo();
    void HandleMouseDown(const Vector2& guiPos, int button, int clicks);
    void HandleMouseMove(const Vector2& guiPos);
    void HandleMouseUp(const Vector2& guiPos, int button);

    // GUIView overrides
    void Update(float deltaTime) override;
    void DrawRect(RenderingContext* context, const Rectangle& rect,
                  const Matrix4& transform) override;
    void LayoutSubviews() override;
    void TouchBegan(const FWTouch& touch) override;

    // ITextInputDelegate overrides
    std::string TextInputTextDidChange(const std::string& text) override;
    void TextInputDidFinish() override;

private:
    enum class FocusTarget {
        Input = 0,
        Log = 1
    };

    enum class DragTarget {
        None = 0,
        Input = 1,
        Log = 2
    };

    struct VisibleLogRow {
        std::string text;
        Rectangle rect;
        int textOffset;
    };

    void EnsureResourcesInitialized();
    void RebuildLayoutRects();
    void RefreshSuggestions();
    void SyncInputStateAfterEdit(bool resetHistoryIndex);
    int InputIndexAtPos(const Vector2& guiPos) const;
    int LogIndexAtPos(const Vector2& guiPos) const;
    GameViewController* ResolveViewController() const;
    static Color ColorForTokenKind(int tokenKind);

    // Direct 2-batch rendering & text layout helpers
    float MeasureTextWidth(const std::string& text) const;
    void DrawSolidRect(const Rectangle& rect, const Color& color);
    void DrawBorderedPanel(const Rectangle& rect, const Color& fillColor,
                           const Color& borderColor, float borderWidth = 1.0f);
    float DrawGlyphRun(float x, float y, const std::string& text,
                       const Color& color, float shadowAlphaScale = 0.85f);
    std::vector<std::string> WrapTextToWidth(const std::string& text,
                                             float maxWidth) const;
    std::string BuildGhostHint() const;
    float ComputeActiveTokenOffsetX() const;
    float ComputeBaselineY(float boxY, float boxH) const;

    static const size_t kMaxScrollbackLines = 128;
    static const size_t kMaxHistoryEntries = 64;

    GameSceneView* m_ownerSceneView;
    bool m_isOpen;
    bool m_resourcesInitialized;
    TextEditController m_inputEdit;
    TextEditController m_logEdit;
    GUIContextMenu m_contextMenu;
    FocusTarget m_activeFocus;
    DragTarget m_dragTarget;
    std::vector<VisibleLogRow> m_visibleLogRows;
    std::deque<ConsoleOutputLine> m_lines;
    std::vector<std::string> m_history;
    int m_historyIndex;
    std::string m_savedDraft;
    int m_scrollOffset;
    float m_cursorBlinkTimer;

    std::vector<std::string> m_suggestions;
    int m_selectedSuggestion;

    boost::shared_ptr<Font> m_font;
    boost::intrusive_ptr<Texture> m_whiteTexture;
    Sprite m_quadSprite;
    Sprite m_textSprite;

    Rectangle m_logRect;
    Rectangle m_inputRect;
    Rectangle m_suggestRect;
};

} // namespace Console
} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)

#endif // CAVER_CONSOLE_COMMANDCONSOLEOVERLAY_H
