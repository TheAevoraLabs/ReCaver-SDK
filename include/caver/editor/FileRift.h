#ifndef CAVER_EDITOR_FILERIFT_H
#define CAVER_EDITOR_FILERIFT_H

#include <string>
#include <map>
#include <vector>

namespace Caver {
namespace FileRift {

// The native authoring codec is linked by the ReCaver editor build.
bool Supports(const std::string& type);
std::string DocumentType(const std::string& markdown);
bool ExportMarkdown(const std::string& bytes, const std::string& type,
                    std::string& markdown, std::string* error = nullptr);
bool ImportMarkdown(const std::string& markdown, const std::string& type,
                    std::string& bytes, std::string* error = nullptr);

// The editor uses the bare source. Markdown is a portable document envelope.
bool ExportSource(const std::string& bytes, const std::string& type,
                  std::string& source, std::string* error = nullptr);
bool ImportSource(const std::string& source, const std::string& type,
                  std::string& bytes, std::string* error = nullptr);
bool ExportSourceMarkdown(const std::string& bytes, const std::string& type,
                          std::string& markdown, std::string* error = nullptr);
std::string WrapSourceMarkdown(const std::string& source, const std::string& type);
bool UnwrapSourceMarkdown(const std::string& markdown, std::string& source);
bool CheckSource(const std::string& source, const std::string& type,
                 std::string* error = nullptr);
bool FormatSource(const std::string& source, const std::string& type,
                  std::string& formatted, std::string* error = nullptr);

struct LuaSourceRange {
    int openingLine;  // zero-based
    int closingLine;
};
std::vector<LuaSourceRange> LuaRanges(const std::string& source);
std::vector<std::string> SourceFieldsAt(const std::string& prefix, const std::string& type);

struct ComponentField {
    std::string name;
    std::vector<int> path;
    std::string value;
    std::vector<std::string> choices;
    bool authored = false;
    bool componentReference = false;
    bool plainText = false;
    std::string label;
    std::string section;
};

struct LuaHook {
    std::vector<int> path;
    std::string label;
    std::string source;
    bool bytecodeOnly = false;
};

std::string ComponentDisplayName(const std::string& className);
std::vector<LuaHook> LuaHooks(const std::string& bytes, const std::string& type);
bool ValidateLuaHookSource(const std::string& source, std::string* error = nullptr);
// An explicit empty Program masks any inherited hook and preserves its metadata.
bool ClearLuaHook(const std::string& bytes, const std::string& type, const std::vector<int>& path,
                  std::string& result, std::string* error = nullptr);
bool SetLuaHook(const std::string& bytes, const std::string& type, const std::vector<int>& path,
                const std::string& source, std::string& result, std::string* error = nullptr);

std::string NewComponent(const std::string& className);
std::vector<ComponentField> ComponentFields(const std::string& bytes);
bool SetComponentField(const std::string& bytes, const std::vector<int>& path,
                       const std::string* value, std::string& result,
                       std::string* error = nullptr, bool plainText = false);
std::vector<int> ComponentReferences(const std::string& bytes);
bool RemapComponentReferences(const std::string& bytes, const std::map<int, int>& identifiers,
                              std::string& result);

} // namespace FileRift
} // namespace Caver

#endif
