#ifndef CAVER_GUI_XML_STATICXMLLOADER_H
#define CAVER_GUI_XML_STATICXMLLOADER_H

#if !defined(CAVER_ORIGINAL)

#include "caver/gui/xml/StaticXmlRegistry.h"

#include <boost/shared_ptr.hpp>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct lua_State;

namespace Caver {

class GUIView;

namespace GuiXml {

enum StaticXmlScope {
    ScopeView = 0,
    ScopeScene,
    ScopeMod
};

struct StaticXmlWidgetEntry {
    std::string id;
    std::string type;
    boost::shared_ptr<GUIView> view;
    GUIView* parentContainer;
    bool isTopLevel;

    std::string onClickExpr;
    std::string onPressExpr;
    std::string onReleaseExpr;
    std::string onChangeExpr;

    int luaClickRef;
    int luaPressRef;
    int luaReleaseRef;
    int luaChangeRef;

    StaticXmlWidgetEntry();
};

class StaticXmlInstance {
public:
    StaticXmlInstance();
    ~StaticXmlInstance();

    int handleId;
    std::string viewName;
    std::string layoutKey;
    std::string resolvedPath;
    StaticXmlScope scope;
    GUIView* rootView;
    std::vector<StaticXmlWidgetEntry> widgets;
    std::vector<std::pair<std::string, std::string> > reservedHooks;

    GUIView* FindWidget(const std::string& id) const;
    StaticXmlWidgetEntry* FindEntry(const std::string& id);
    const StaticXmlWidgetEntry* FindEntry(const std::string& id) const;
    bool BindLuaCallback(const std::string& id,
                         const std::string& eventName,
                         lua_State* L,
                         int funcRef);
    void Unload();
};

class StaticXmlHost {
public:
    StaticXmlHost();
    ~StaticXmlHost();

    void SetViewName(const std::string& viewName);
    const std::string& ViewName() const { return m_viewName; }

    void RegisterContainer(const std::string& id, GUIView* container);
    GUIView* ResolveContainer(const std::string& id, GUIView* fallbackRoot) const;

    bool AutoLoad(GUIView* ownerView);
    bool Reload(GUIView* ownerView);
    void DetachAll();

    const std::vector<int>& ActiveHandles() const { return m_handles; }

private:
    std::string m_viewName;
    std::map<std::string, GUIView*> m_containers;
    std::vector<int> m_handles;
    bool m_registeredWithManager;
};

class StaticXmlManager {
public:
    static StaticXmlManager& Get();

    int LoadLayout(const std::string& layoutPath,
                   GUIView* targetView,
                   StaticXmlHost* host,
                   StaticXmlScope scope,
                   const std::string& defaultContainerId = "root");

    boost::shared_ptr<StaticXmlInstance> GetInstance(int handleId) const;
    bool UnloadHandle(int handleId);
    bool ReloadHandle(int handleId);

    void UnloadByScope(StaticXmlScope scope);
    void UnloadByView(GUIView* view);
    int ReloadAllForViewName(const std::string& viewName);

    void RegisterHost(const std::string& viewName, GUIView* view, StaticXmlHost* host);
    void UnregisterHost(StaticXmlHost* host);
    StaticXmlHost* FindHostForView(const std::string& viewName, GUIView** outView = 0) const;

    bool AttachAndAutoLoad(const std::string& viewName, GUIView* view);
    void RegisterContainerForView(GUIView* view, const std::string& id, GUIView* container);

    std::vector<std::string> DescribeActiveLayouts() const;

private:
    StaticXmlManager();
    ~StaticXmlManager();

    struct HostBinding {
        std::string viewName;
        GUIView* view;
        StaticXmlHost* host;
    };

    int m_nextHandleId;
    std::vector<boost::shared_ptr<StaticXmlInstance> > m_instances;
    std::vector<HostBinding> m_hosts;
    std::map<GUIView*, boost::shared_ptr<StaticXmlHost> > m_ownedHosts;
};

} // namespace GuiXml
} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)
#endif // CAVER_GUI_XML_STATICXMLLOADER_H
