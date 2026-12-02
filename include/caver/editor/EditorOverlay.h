#pragma once
// ============================================================================
// EditorOverlay.h — Native In-Viewport Dear ImGui & ImGuizmo Subsystem
//
// Encapsulates all Dear ImGui and ImGuizmo rendering inside ReCaver's native
// OpenGL 3.3 rendering pass. 100% guarded under #ifdef RUBY_CAVER.
// ============================================================================

#if defined(RUBY_CAVER) && RUBY_CAVER && defined(CAVER_DESKTOP_EXPERIMENTAL)

#include <imgui.h>
#include <ImGuizmo.h>
#include <implot.h>

namespace Caver {
namespace Editor {

enum GizmoOp {
    GIZMO_TRANSLATE = ImGuizmo::TRANSLATE,
    GIZMO_ROTATE    = ImGuizmo::ROTATE,
    GIZMO_SCALE     = ImGuizmo::SCALE,
    GIZMO_BOUNDS    = ImGuizmo::BOUNDS
};

enum GizmoMode {
    GIZMO_LOCAL = ImGuizmo::LOCAL,
    GIZMO_WORLD = ImGuizmo::WORLD
};

// Lifecycle
void InitViewportOverlay(void* sdlWindow, void* glContext);
void ShutdownViewportOverlay();
bool ProcessEvent(const void* sdlEvent);

// Frame Loop
void BeginViewportOverlay(int viewportWidth, int viewportHeight);
bool RenderGizmos(const float* viewMatrix, const float* projMatrix, float* modelMatrix,
                  GizmoOp op = GIZMO_TRANSLATE, GizmoMode mode = GIZMO_WORLD);
void RenderViewportToolbar();
void EndViewportOverlay();

// Engine Editor State Hooks
bool IsEditorActive();
void SetEditorActive(bool active);

bool IsWorldFrozen();
void SetWorldFrozen(bool frozen);

bool IsPlayMode();
void SetPlayMode(bool play);

} // namespace Editor
} // namespace Caver

#else

// Stubs for production non-editor builds (zero overhead, compiles out completely)
namespace Caver {
namespace Editor {
    inline void InitViewportOverlay(void*, void*) {}
    inline void ShutdownViewportOverlay() {}
    inline bool ProcessEvent(const void*) { return false; }
    inline void BeginViewportOverlay(int, int) {}
    inline bool RenderGizmos(const float*, const float*, float*, int = 0, int = 0) { return false; }
    inline void RenderViewportToolbar() {}
    inline void EndViewportOverlay() {}
    inline bool IsEditorActive() { return false; }
    inline void SetEditorActive(bool) {}
    inline bool IsWorldFrozen() { return false; }
    inline void SetWorldFrozen(bool) {}
    inline bool IsPlayMode() { return true; }
    inline void SetPlayMode(bool) {}
} // namespace Editor
} // namespace Caver

#endif
