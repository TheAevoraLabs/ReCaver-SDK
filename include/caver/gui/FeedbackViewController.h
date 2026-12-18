#ifndef CAVER_FEEDBACKVIEWCONTROLLER_H
#define CAVER_FEEDBACKVIEWCONTROLLER_H

#include <string>

#include <boost/shared_ptr.hpp>

#include "GUIViewController.h"

namespace Caver {

class GUIButton;
class GUIEvent;
class GUIFrameView;
class GUILabel;
class GUITextField;
class StripeView;

// Modular feedback submission interface (unwired local stub; ready for webhook/Firebase).
struct FeedbackSubmission {
    std::string category;
    std::string message;
};

class FeedbackViewController : public GUIViewController {
public:
    FeedbackViewController();
    ~FeedbackViewController() override;

    void LoadView() override;
    void ViewDidLoad();
    void ViewWillAppear(bool animated);

    static void SubmitLocalFeedback(const FeedbackSubmission& submission);

private:
    void LayoutPanel();
    void SelectCategory(int index);
    void OnButtonPressed(void* sender, GUIEvent* event);

    boost::shared_ptr<GUIFrameView> m_panelFrame;
    boost::shared_ptr<StripeView> m_headerStripe;
    boost::shared_ptr<GUIButton> m_closeButton;
    boost::shared_ptr<GUIButton> m_catBugButton;
    boost::shared_ptr<GUIButton> m_catIdeaButton;
    boost::shared_ptr<GUIButton> m_catCrashButton;
    boost::shared_ptr<GUILabel> m_promptLabel;
    boost::shared_ptr<GUITextField> m_messageField;
    boost::shared_ptr<GUILabel> m_statusLabel;
    boost::shared_ptr<GUIButton> m_submitButton;
    int m_selectedCategory = 0;
};

} // namespace Caver

#endif
