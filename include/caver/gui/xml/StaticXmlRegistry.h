#ifndef CAVER_GUI_XML_STATICXMLREGISTRY_H
#define CAVER_GUI_XML_STATICXMLREGISTRY_H

#if !defined(CAVER_ORIGINAL)

#include <string>
#include <vector>

namespace Caver {
namespace GuiXml {

struct StaticXmlContainerDesc {
    std::string id;
    std::string type;
    float x;
    float y;
    float w;
    float h;
    bool hasBounds;
    std::string notes;

    StaticXmlContainerDesc()
        : x(0.0f), y(0.0f), w(0.0f), h(0.0f), hasBounds(false) {}

    StaticXmlContainerDesc(const std::string& inId,
                           const std::string& inType,
                           float inX = 0.0f,
                           float inY = 0.0f,
                           float inW = 0.0f,
                           float inH = 0.0f,
                           bool inHasBounds = false,
                           const std::string& inNotes = "")
        : id(inId),
          type(inType),
          x(inX),
          y(inY),
          w(inW),
          h(inH),
          hasBounds(inHasBounds),
          notes(inNotes) {}
};

struct StaticXmlViewDesc {
    std::string viewName;
    std::string parentClass;
    float defaultWidth;
    float defaultHeight;
    std::string description;
    std::vector<StaticXmlContainerDesc> containers;

    StaticXmlViewDesc()
        : defaultWidth(480.0f), defaultHeight(320.0f) {}
};

class StaticXmlViewRegistry {
public:
    static StaticXmlViewRegistry& Get();

    void RegisterDefaults();
    void RegisterView(const StaticXmlViewDesc& desc);
    const StaticXmlViewDesc* FindView(const std::string& viewName) const;
    const std::vector<StaticXmlViewDesc>& Views() const { return m_views; }

private:
    StaticXmlViewRegistry();
    bool m_defaultsRegistered;
    std::vector<StaticXmlViewDesc> m_views;
};

struct StaticXmlResolvedSource {
    enum SourceKind {
        SourceNone = 0,
        SourceModAsset,
        SourceEngineAsset,
        SourceDocumentsTemplate
    };

    SourceKind kind;
    std::string resolvedPath;
    std::string xmlContent;

    StaticXmlResolvedSource() : kind(SourceNone) {}
    bool Valid() const { return kind != SourceNone && !xmlContent.empty(); }
};

class StaticXmlTemplateGenerator {
public:
    static std::string DocumentsGuiDirectory();
    static std::string BuildTemplateXml(const StaticXmlViewDesc& desc);
    static int EnsureTemplatesGenerated(bool overwrite = false);
    static bool ResolveLayoutXml(const std::string& nameOrRelPath,
                                 StaticXmlResolvedSource* outSource);
};

} // namespace GuiXml
} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)
#endif // CAVER_GUI_XML_STATICXMLREGISTRY_H
