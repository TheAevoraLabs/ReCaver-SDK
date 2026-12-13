#pragma once

#include "../../core/Color.h"

#include <boost/shared_ptr.hpp>
#include <functional>
#include <string>

namespace Caver {
class GUIView;
namespace GUI {

// Available in native desktop builds. The content view and all of its
// controls use the same Caver GUI tree as an embedded engine view.
enum class WindowRenderer { LegacyGL, GL3, Vulkan };
enum class WindowMode { Windowed, Borderless, Fullscreen };

struct WindowOptions {
    std::string title = "Caver";
    int width = 1000;
    int height = 640;
    int minimumWidth = 360;
    int minimumHeight = 300;
    WindowRenderer renderer = WindowRenderer::GL3;
    WindowMode mode = WindowMode::Windowed;
    // Reserved strip for native dragging in borderless mode, in logical pixels.
    int borderlessTitleHeight = 32;
    bool escapeCloses = false;
    Color clearColor = {19, 21, 25, 255};
    unsigned int frameLimit = 0;
    std::string screenshotPath;
};

class WindowActions {
public:
    void Close() { m_shouldClose = true; }
    bool ShouldClose() const { return m_shouldClose; }

private:
    bool m_shouldClose = false;
};

using BuildContent = std::function<boost::shared_ptr<GUIView>(WindowActions&)>;

// Call on the desktop application thread before starting another renderer.
// The host owns the returned view tree. Release client-held view references
// before leaving the factory. A screenshot, when requested, is a binary PPM.
int RunWindow(const WindowOptions& options, const BuildContent& build);

}
}
