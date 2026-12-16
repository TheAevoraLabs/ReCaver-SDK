#ifndef CAVER_SETTINGSPANELVIEWCONTROLLER_H
#define CAVER_SETTINGSPANELVIEWCONTROLLER_H

#include <boost/shared_ptr.hpp>

#include "GUIViewController.h"
#if !defined(CAVER_ORIGINAL)
#include "ConfigureOverlayView.h"
#endif

namespace Caver {

class SettingsPanelView;
class GUIEvent;
class PlayerProfile;

class SettingsPanelViewController : public GUIViewController
#if !defined(CAVER_ORIGINAL)
    , private IGUIAlertViewDelegate
#endif
{
public:
    SettingsPanelViewController();
    ~SettingsPanelViewController() override;

    void LoadView() override;
    void ViewDidAppear() override;
    void Update(float deltaTime) override;
    void Close();
    bool openedFromTitleScreen = false;
    int initialTab = 0;
    bool rendererChangeFailed = false;

    void ButtonPressed(void* sender, GUIEvent* event);
    void SliderValueChanged(void* sender, GUIEvent* event);
    void SwitchValueChanged(void* sender, GUIEvent* event);

    boost::shared_ptr<SettingsPanelView> m_settingsView;
    boost::shared_ptr<PlayerProfile> m_profile;
#if !defined(CAVER_ORIGINAL)
private:
    bool AlertViewClickedButtonAtIndex(GUIAlertView* alert, int index) override;
    void AlertViewWasDismissed(GUIAlertView* alert) override;
    boost::shared_ptr<GUIAlertView> m_clearCacheAlert;
    boost::shared_ptr<GUIAlertView> m_pauseLayoutAlert;
#endif
};

} // namespace Caver

#endif // CAVER_SETTINGSPANELVIEWCONTROLLER_H
