#pragma once

#include "../GUIView.h"

#include <functional>
#include <string>
#include <vector>

namespace Caver {
class GUILabel;
class GUIModernButton;
class GUIScrollView;
namespace GUI {

struct ReportLine {
    std::string text;
    enum class Tone { Body, Section, Detail } tone = Tone::Body;
};

struct ReportPage {
    std::string title;
    std::vector<ReportLine> lines;
};

struct DiagnosticsOptions {
    std::string title;
    std::string edition;
    std::string badge;
    std::string heading;
    std::string detail;
    std::function<void()> onClose;
    std::function<std::vector<ReportPage>()> collectReport;
};

// A crash-assistant-style shell for diagnostics and support tools.
class DiagnosticsView final : public GUIView {
public:
    explicit DiagnosticsView(DiagnosticsOptions options);
    void LayoutSubviews() override;

private:
    void Refresh();
    void SelectPage(std::size_t index);
    void CopyReport();

    DiagnosticsOptions m_options;
    std::vector<ReportPage> m_pages;
    std::size_t m_selected = 0;
    boost::shared_ptr<GUIView> m_titlebar, m_header, m_footer, m_reportFrame;
    boost::shared_ptr<GUIView> m_titleDot, m_editionFrame, m_badgeFrame, m_underline;
    boost::shared_ptr<GUILabel> m_title, m_edition, m_badge, m_heading, m_detail, m_feedback;
    boost::shared_ptr<GUIScrollView> m_report;
    std::vector<boost::shared_ptr<GUILabel>> m_reportLines;
    std::vector<boost::shared_ptr<GUIModernButton>> m_tabs;
    boost::shared_ptr<GUIModernButton> m_titleClose, m_copy, m_refresh, m_close;
};

}
}
