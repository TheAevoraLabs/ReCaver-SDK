#pragma once

#include "GUIStyleBox.h"
#include "GUIScrollView.h"
#include "GUILabel.h"
#include "GUIModernButton.h"
#include "GUIVectorSlider.h"
#include "GUIVectorSwitch.h"

#include <vector>

namespace Caver {

struct GUIFormTheme {
    Color background, surface, border, text, muted, accent, selection;
    bool touch;
    static GUIFormTheme Desktop();
    static GUIFormTheme Touch();
};

class GUIPanel : public GUIView {
public:
    explicit GUIPanel(const GUIStyleBox& style);
    void DrawRect(RenderingContext*, const Rectangle&, const Matrix4&) override;
private:
    GUIStyleBox m_style;
};

class GUIFormPage : public GUIScrollView {
public:
    GUIFormPage(const GUIFormTheme& theme, const std::string& heading);
    void AddRow(const boost::shared_ptr<GUILabel>& label,
                const boost::shared_ptr<GUIView>& control = {},
                const boost::shared_ptr<GUILabel>& value = {});
    void LayoutSubviews() override;
    void Refresh();
private:
    struct Row {
        boost::shared_ptr<GUILabel> label;
        boost::shared_ptr<GUIView> control;
        boost::shared_ptr<GUILabel> value;
        boost::shared_ptr<GUIPanel> panel;
    };

    GUIFormTheme m_theme;
    boost::shared_ptr<GUILabel> m_heading;
    std::vector<Row> m_rows;
    bool m_positioned = false;
};

namespace GUIForm {
boost::shared_ptr<GUILabel> Label(const std::string&, float, Color);
boost::shared_ptr<GUIModernButton> Button(const GUIFormTheme&, const std::string&);
boost::shared_ptr<GUIVectorSlider> Slider(const GUIFormTheme&, float minimum, float maximum);
boost::shared_ptr<GUIVectorSwitch> Switch(const GUIFormTheme&);
}
}
