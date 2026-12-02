#ifndef CAVER_WORLDTEMPLATEREGISTRY_H
#define CAVER_WORLDTEMPLATEREGISTRY_H

#include "../render/WorldMeshAsset.h"
#include <boost/intrusive_ptr.hpp>
#include <boost/shared_ptr.hpp>
#include <map>
#include <string>
#include <vector>

namespace Caver {

class ObjectLibrary;
class ObjectTemplate;

struct WorldTemplateEntry {
    std::string templateName;
    std::string sourcePath;
    boost::shared_ptr<WorldMeshAsset> asset;
};

class WorldTemplateRegistry {
public:
    static WorldTemplateRegistry* Shared();
#if defined(RUBY_CAVER) && RUBY_CAVER
    WorldTemplateRegistry() = default;
    ~WorldTemplateRegistry() = default;
    static WorldTemplateRegistry* ExchangeEditorRegistry(WorldTemplateRegistry* registry);
#endif

    void Clear();

    // Scans assets/worlds/*.wmesh and assets/mod/**/worlds/*.wmesh
    size_t ScanAssets(const std::string& assetsRoot = "assets");

    // Registers a single .wmesh file under templateName (or file stem if empty).
    bool RegisterWMeshFile(const std::string& filePath,
                           const std::string& templateName = "");

    // Registers an in-memory WorldMeshAsset under templateName.
    void RegisterAsset(const std::string& templateName,
                       const boost::shared_ptr<WorldMeshAsset>& asset,
                       const std::string& sourcePath = "");

    boost::shared_ptr<WorldMeshAsset> FindAsset(const std::string& templateName) const;
    bool HasTemplate(const std::string& templateName) const;
    void GetRegisteredNames(std::vector<std::string>* outNames) const;

    // Synthesizes a Caver::ObjectTemplate with a WorldMeshComponent attached.
    boost::intrusive_ptr<ObjectTemplate> SynthesizeTemplate(
        const std::string& templateName) const;

    // Registers all discovered/synthesized templates into the given ObjectLibrary.
    size_t RegisterTemplatesIntoLibrary(ObjectLibrary* library) const;

    // Runtime hook for wt_gen.scl: supports both Proto::ObjectLibrary .scl files
    // and declarative wt_gen.scl world-template generation directives.
    bool ExecuteWtGenHook(const std::string& wtGenSclPath,
                          ObjectLibrary* library = nullptr);

    // Convenience one-shot: scans assets + runs wt_gen.scl if present + registers into library.
    size_t ScanAndRegister(const std::string& assetsRoot = "assets",
                           ObjectLibrary* library = nullptr);

private:
#if !defined(RUBY_CAVER) || !RUBY_CAVER
    WorldTemplateRegistry() = default;
    ~WorldTemplateRegistry() = default;
#endif

    std::map<std::string, WorldTemplateEntry> m_entries;
};

} // namespace Caver

#endif // CAVER_WORLDTEMPLATEREGISTRY_H
