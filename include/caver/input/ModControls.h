#pragma once

#ifdef _WIN32
#define CAVER_CONTROL_API __declspec(dllexport)
#else
#define CAVER_CONTROL_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Engine thread only. Register a namespaced gameplay action for both modes.
 * The returned GUIButton is borrowed until unregister. Do not wrap or attach
 * it yourself. Unregister before unloading the callback's module. */
typedef struct CaverControlV1 {
    const char* id;
    const char* label;
    const char* defaultKey;
    float x, y, width, height;
    void (*changed)(int pressed);
} CaverControlV1;

CAVER_CONTROL_API void* recaver_control_register_v1(const CaverControlV1* control);
CAVER_CONTROL_API void recaver_control_unregister_v1(void* button);
/* Clear a held input without delivering a click or invoking a mod callback. */
CAVER_CONTROL_API void recaver_control_cancel_v1(void* button);

/* Attach a clipping, touch-claiming scroll view. The parent owns the result. */
CAVER_CONTROL_API void* recaver_scroll_add_v1(void* parent, float x, float y,
                                             float width, float height);

/* GUI objects use engine layouts, not the layouts of a game binary.
 * create returns an unowned object for wrapping once in an engine shared_ptr. */
typedef enum CaverGuiKindV1 {
    CAVER_GUI_VIEW, CAVER_GUI_BUTTON, CAVER_GUI_LABEL
} CaverGuiKindV1;
typedef enum CaverGuiFlagV1 {
    CAVER_GUI_HIDDEN, CAVER_GUI_INTERACTIVE, CAVER_GUI_PASSTHROUGH
} CaverGuiFlagV1;
typedef struct CaverGuiV1 {
    void* (*create)(CaverGuiKindV1 kind);
    void (*rect)(const void* view, int bounds, float result[4]);
    int (*get_flag)(const void* view, CaverGuiFlagV1 flag);
    void (*set_flag)(void* view, CaverGuiFlagV1 flag, int value);
    void (*touch_bounds)(void* view, const float rect[4]);
    int (*gameplay_overlay_active)(const void* overlay);
    void (*button_fit_image)(void* button, float padding);
    void (*button_tint)(void* button, unsigned rgba, int tint_frames);
    void (*button_sound)(void* button, const char* name);
    int (*button_pressed)(const void* button);
    void (*label_setup)(void* label, const char* text, unsigned rgba,
                        int alignment, int shadow, int title_font);
    void (*overlay_set_opacity)(void* overlay, unsigned alpha);
} CaverGuiV1;
CAVER_CONTROL_API const CaverGuiV1* recaver_gui_v1(void);

#ifdef __cplusplus
}
#endif
