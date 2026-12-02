// Platform-agnostic text editing, selection, undo/redo, and clipboard controller.
// Credit: Quantum Creeper / Aevora Labs.

#ifndef CAVER_TEXT_TEXTEDITCONTROLLER_H
#define CAVER_TEXT_TEXTEDITCONTROLLER_H

#if !defined(CAVER_ORIGINAL)

#include <cstddef>
#include <string>
#include <vector>

namespace Caver {

class ITextClipboardProvider {
public:
    virtual ~ITextClipboardProvider() {}
    virtual bool SetClipboardText(const std::string& text) = 0;
    virtual std::string GetClipboardText() = 0;
};

class PlatformTextClipboardProvider : public ITextClipboardProvider {
public:
    static PlatformTextClipboardProvider& Shared();
    bool SetClipboardText(const std::string& text) override;
    std::string GetClipboardText() override;
};

class TextEditController {
public:
    explicit TextEditController(bool readOnly = false,
                                ITextClipboardProvider* clipboard = nullptr);

    const std::string& Text() const { return m_text; }
    void SetText(const std::string& text, bool resetHistory = true);

    int Caret() const { return m_caret; }
    int Anchor() const { return m_anchor; }
    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool readOnly) { m_readOnly = readOnly; }

    void SetClipboardProvider(ITextClipboardProvider* clipboard);

    void SetCaret(int index, bool extendSelection = false);
    void SetSelection(int anchor, int caret);

    // Selection helpers
    bool HasSelection() const { return m_caret != m_anchor; }
    int SelectionStart() const;
    int SelectionEnd() const;
    std::string SelectedText() const;
    void ClearSelection();
    void SelectAll();
    void SelectWordAt(int idx);
    void SelectSentenceOrLineAt(int idx);

    // Editing & cursor navigation
    bool InsertText(const std::string& str);
    bool Backspace(bool word = false);
    bool Delete(bool word = false);
    void MoveLeft(bool extend = false, bool word = false);
    void MoveRight(bool extend = false, bool word = false);
    void MoveHome(bool extend = false);
    void MoveEnd(bool extend = false);

    // Undo / Redo
    bool CanUndo() const;
    bool CanRedo() const;
    bool Undo();
    bool Redo();

    // Focus & IME text input area integration
    void SetFocused(bool focused, int areaX = 0, int areaY = 0,
                    int areaW = 0, int areaH = 0);
    bool IsFocused() const { return m_focused; }
    void UpdateTextInputArea(int areaX, int areaY, int areaW, int areaH);
    static bool IsSystemDarkThemeHint();

    // Clipboard operations
    bool Cut();
    bool Copy() const;
    bool Paste();

private:
    struct EditState {
        std::string text;
        int caret;
        int anchor;
    };

    static const size_t kMaxUndoDepth = 128;

    int ClampIndex(int index) const;
    int PrevCharBoundary(int index) const;
    int NextCharBoundary(int index) const;
    int PrevWordBoundary(int index) const;
    int NextWordBoundary(int index) const;
    void PushUndoState();
    void DeleteSelectionInternal();
    ITextClipboardProvider* Clipboard() const;

    std::string m_text;
    int m_caret;
    int m_anchor;
    bool m_readOnly;
    bool m_focused;
    ITextClipboardProvider* m_clipboard;
    std::vector<EditState> m_undoStack;
    std::vector<EditState> m_redoStack;
};

} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)

#endif // CAVER_TEXT_TEXTEDITCONTROLLER_H
