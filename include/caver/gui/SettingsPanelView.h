// SettingsPanelView.h - Native Caver Engine Settings Screen.
// Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_SETTINGSPANELVIEW_H
#define CAVER_SETTINGSPANELVIEW_H

#include <vector>
#include <string>
#include <boost/shared_ptr.hpp>
#include <boost/intrusive_ptr.hpp>

#ifdef CAVER_VULKAN
#include "../render/vulkan/VulkanLighting.h"
#endif
#include "GUIView.h"
#include "GUIButton.h"
#include "GUIForm.h"
#include "GUILabel.h"
#include "GUIModernButton.h"
#include "GUIVectorSlider.h"
#include "GUIVectorSwitch.h"

namespace Caver {

class SettingsPanelView : public GUIView {
public:
    SettingsPanelView();
    ~SettingsPanelView() override;

    void LayoutSubviews() override;
    void DrawRect(RenderingContext* context, const Rectangle& rect,
                  const Matrix4& transform) override;
    bool CanBecomeFirstResponder() override { return true; }

    bool allowRendererChange = false;
    bool rendererChangeFailed = false;
    void SelectTab(int index);
    int CurrentTab() const { return m_currentTab; }

    void UpdateAudioControls();
    void UpdateDisplayControls();
    void UpdateRenderControls();

    // Dialog Shell
    boost::shared_ptr<GUILabel> titleLabel;
    boost::shared_ptr<GUIButton> closeButton;

    // Tab Bar (0: AUDIO, 1: DISPLAY, 2: RENDER, 3: CONTROLS)
    boost::shared_ptr<GUIModernButton> audioTabBtn;
    boost::shared_ptr<GUIModernButton> displayTabBtn;
    boost::shared_ptr<GUIModernButton> renderTabBtn;
    boost::shared_ptr<GUIModernButton> controlsTabBtn;

    boost::shared_ptr<GUIModernButton> aboutTabBtn;
    boost::shared_ptr<GUIModernButton> extensionsTabBtn;
    struct ExtensionRow {
        std::string id;
        boost::shared_ptr<GUILabel> label;
        boost::shared_ptr<GUIControl> control;
    };
    boost::shared_ptr<GUIFormPage> extensionsPage;
    std::vector<ExtensionRow> extensionRows;
    void RefreshExtensionSettings();
    boost::shared_ptr<GUIFormPage> aboutPage;
    boost::shared_ptr<GUILabel> aboutBuild;
    boost::shared_ptr<GUILabel> aboutRenderer;

    // Tab Containers
    boost::shared_ptr<GUIFormPage> audioPage;
    boost::shared_ptr<GUIFormPage> displayPage;
    boost::shared_ptr<GUIFormPage> renderPage;
    boost::shared_ptr<GUIFormPage> controlsPage;

    // --- Audio Tab ---
    boost::shared_ptr<GUIVectorSwitch> musicEnabledSwitch;
    boost::shared_ptr<GUIVectorSwitch> soundEnabledSwitch;
    boost::shared_ptr<GUILabel> musicLabel;
    boost::shared_ptr<GUIVectorSlider> musicSlider;
    boost::shared_ptr<GUILabel> musicValueLabel;

    boost::shared_ptr<GUILabel> soundLabel;
    boost::shared_ptr<GUIVectorSlider> soundSlider;
    boost::shared_ptr<GUILabel> soundValueLabel;

    boost::shared_ptr<GUILabel> muteLabel;
    boost::shared_ptr<GUIVectorSwitch> muteSwitch;

    // --- Display Tab ---
    boost::shared_ptr<GUILabel> fullscreenLabel;
    boost::shared_ptr<GUIVectorSwitch> fullscreenSwitch;

    boost::shared_ptr<GUILabel> resolutionLabel;
    boost::shared_ptr<GUIModernButton> resolutionBtn;

    boost::shared_ptr<GUILabel> vsyncLabel;
    boost::shared_ptr<GUIVectorSwitch> vsyncSwitch;

    boost::shared_ptr<GUILabel> scaleLabel;
    boost::shared_ptr<GUIVectorSlider> scaleSlider;
    boost::shared_ptr<GUILabel> scaleValueLabel;

    boost::shared_ptr<GUILabel> asyncSaveLabel;
    boost::shared_ptr<GUIVectorSwitch> asyncSaveSwitch;
#if !defined(CAVER_ORIGINAL)
    boost::shared_ptr<GUIModernButton> clearCacheButton;
#endif

    // --- Render Tab ---
#ifdef CAVER_VULKAN
#ifdef CAVER_DESKTOP
    boost::shared_ptr<GUILabel> performanceLabels[2];
    boost::shared_ptr<GUIModernButton> performanceButtons[2];
#endif
    boost::shared_ptr<GUILabel> vulkanLabels[kVulkanOptions];
    boost::shared_ptr<GUIModernButton> vulkanButtons[kVulkanOptions];
    boost::shared_ptr<GUIModernButton> resetVulkan;
    bool vulkanSaveFailed = false;
#endif
    // Phase 8 backend selector: cycles the persisted render backend
    // (VULKAN CORE vs OPENGL 3.3 vs OPENGL ES1). The button shows the
    // stored preference when one exists, else the active backend;
    // rendererNameLabel always shows the ACTIVE backend.
    boost::shared_ptr<GUILabel> backendLabel;
    boost::shared_ptr<GUIModernButton> backendBtn;
#if defined(CAVER_DESKTOP_EXPERIMENTAL) && defined(CAVER_VULKAN) && defined(CAVER_DESKTOP) && !defined(__EMSCRIPTEN__)
    boost::shared_ptr<GUIVectorSwitch> deprecatedBackendsSwitch;
#endif

    boost::shared_ptr<GUILabel> presetLabel;
    boost::shared_ptr<GUIModernButton> presetBtn;

    boost::shared_ptr<GUILabel> rendererNameLabel;

    boost::shared_ptr<GUILabel> msaaLabel;
    boost::shared_ptr<GUIModernButton> msaaBtn;

    boost::shared_ptr<GUILabel> ssaoLabel;
    boost::shared_ptr<GUIVectorSwitch> ssaoSwitch;

    boost::shared_ptr<GUILabel> bloomLabel;
    boost::shared_ptr<GUIVectorSwitch> bloomSwitch;

    boost::shared_ptr<GUILabel> fxaaLabel;
    boost::shared_ptr<GUIVectorSwitch> fxaaSwitch;

    boost::shared_ptr<GUILabel> shadowsLabel;
    boost::shared_ptr<GUIVectorSwitch> shadowsSwitch;

    boost::shared_ptr<GUILabel> contactShadowsLabel;
    boost::shared_ptr<GUIModernButton> contactShadowsBtn;

    boost::shared_ptr<GUILabel> texDebugLabel;
    boost::shared_ptr<GUIVectorSwitch> texDebugSwitch;

    boost::shared_ptr<GUILabel> renderNoteLabel;

    // --- Controls Tab ---
    boost::shared_ptr<GUIModernButton> configureControlsBtn;
    boost::shared_ptr<GUILabel> touchControlsLabel;
    boost::shared_ptr<GUIVectorSwitch> touchControlsSwitch;
#if !defined(CAVER_ORIGINAL)
    boost::shared_ptr<GUILabel> originalPauseLabel;
    boost::shared_ptr<GUIVectorSwitch> originalPauseSwitch;
#endif

private:
    GUIFormTheme m_theme;
    std::vector<boost::shared_ptr<GUIFormPage>> m_pages;
    std::vector<boost::shared_ptr<GUIModernButton>> m_tabs;
    int m_currentTab;
};

} // namespace Caver

#endif // CAVER_SETTINGSPANELVIEW_H
