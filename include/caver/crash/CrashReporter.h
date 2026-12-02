// Modular Crash Intelligence Core for CaverEngine / ReCaver.
// Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_CRASH_CRASHREPORTER_H
#define CAVER_CRASH_CRASHREPORTER_H

#include <cstdint>
#include <string>
#include <vector>

namespace Caver {
namespace Crash {

struct CrashBreadcrumbSnapshot {
    static const int kMaxLogLines = 48;
    static const int kMaxLogLineLen = 192;

    char activeScene[128];
    char rendererApi[64];
    char engineEdition[64];
    uint64_t luaStatePtr;
    char luaBackend[32];
    char luaVersion[64];
    bool luaJitActive;
    int luaHeapKb;
    char luaScriptHint[192];
    int modCount;
    char modNames[512];
    char logLines[kMaxLogLines][kMaxLogLineLen];
    uint32_t logWriteCount;

    CrashBreadcrumbSnapshot();
};

struct CrashRegisterEntry {
    std::string name;
    uint64_t value;

    CrashRegisterEntry() : value(0) {}
    CrashRegisterEntry(const std::string& n, uint64_t v) : name(n), value(v) {}
};

struct CrashStackFrame {
    uint64_t address;
    std::string moduleName;
    std::string rawSymbol;
    std::string demangledSymbol;
    std::string fileLine;
    uint64_t offset;

    CrashStackFrame() : address(0), offset(0) {}
};

struct CrashAttachment {
    std::string id;
    std::string title;
    std::string content;

    CrashAttachment() {}
    CrashAttachment(const std::string& i, const std::string& t, const std::string& c)
        : id(i), title(t), content(c) {}
};

struct CrashReportBundle {
    int signalNumber;
    std::string signalName;
    int siCode;
    std::string siCodeReason;
    uint64_t faultAddress;
    int pid;
    int tid;
    std::string timestamp;
    std::string binaryPath;
    uint64_t binaryBaseAddress;

    std::vector<CrashRegisterEntry> registers;
    std::vector<uint64_t> rawAddresses;
    std::vector<CrashStackFrame> frames;
    CrashBreadcrumbSnapshot breadcrumb;
    std::vector<std::string> recentLogs;
    std::vector<CrashAttachment> attachments;

    CrashReportBundle()
        : signalNumber(0), siCode(0), faultAddress(0), pid(0), tid(0),
          binaryBaseAddress(0) {}
};

class ICrashAttachmentProvider {
public:
    virtual ~ICrashAttachmentProvider() {}
    virtual const char* Id() const = 0;
    virtual const char* Title() const = 0;
    virtual std::string Collect() const = 0;
};

class ICrashReceiver {
public:
    virtual ~ICrashReceiver() {}
    virtual void OnCrashReport(const CrashReportBundle& bundle) = 0;
};

class FileBundleCrashReceiver : public ICrashReceiver {
public:
    explicit FileBundleCrashReceiver(const std::string& outputDir = ".");
    void OnCrashReport(const CrashReportBundle& bundle) override;

    const std::string& LastBundlePath() const { return m_lastBundlePath; }
    const std::string& LastLogPath() const { return m_lastLogPath; }

private:
    std::string m_outputDir;
    std::string m_lastBundlePath;
    std::string m_lastLogPath;
};

class StderrCrashReceiver : public ICrashReceiver {
public:
    void OnCrashReport(const CrashReportBundle& bundle) override;
};

class CrashReporter {
public:
    static CrashReporter& Get();

    // Extensible attachment providers
    void RegisterAttachmentProvider(ICrashAttachmentProvider* provider);
    void UnregisterAttachmentProvider(const char* id);
    void CollectAttachments(CrashReportBundle* bundle) const;

    // Extensible crash receivers
    void RegisterReceiver(ICrashReceiver* receiver);
    void UnregisterReceiver(ICrashReceiver* receiver);
    void DispatchReport(const CrashReportBundle& bundle) const;

    // Lightweight, signal-safe breadcrumb updates
    void SetActiveScene(const char* name);
    void SetRendererInfo(const char* api, const char* edition);
    void SetLuaContext(const void* luaState, const char* backend,
                       const char* version, bool jitActive,
                       int heapKb, const char* scriptHint);
    void SetModSummary(int count, const char* names);
    void AppendLogLine(const char* line);

    // Async-signal-safe snapshot copy (no heap allocations, no mutexes)
    void GetBreadcrumbSnapshot(CrashBreadcrumbSnapshot* out) const;

    // Symbol + file:line resolution (intended for out-of-process child dialog)
    static void ResolveSymbols(CrashReportBundle* bundle);

    // Structured bundle & human-readable formatting
    static std::string SerializeBundle(const CrashReportBundle& bundle);
    static bool ParseBundleFile(const std::string& path, CrashReportBundle* out);
    static std::string FormatHumanReadableReport(const CrashReportBundle& bundle);
    static std::string FormatSummarySection(const CrashReportBundle& bundle);
    static std::string FormatStackTraceSection(const CrashReportBundle& bundle);
    static std::string FormatLuaModsSection(const CrashReportBundle& bundle);
    static std::string FormatLogsAttachmentsSection(const CrashReportBundle& bundle);

    static const char* SignalName(int sig);
    static const char* SignalCodeReason(int sig, int siCode);

private:
    CrashReporter();
    CrashReporter(const CrashReporter&);
    CrashReporter& operator=(const CrashReporter&);

    CrashBreadcrumbSnapshot m_breadcrumb;
    std::vector<ICrashAttachmentProvider*> m_attachmentProviders;
    std::vector<ICrashReceiver*> m_receivers;
};

} // namespace Crash
} // namespace Caver

#endif // CAVER_CRASH_CRASHREPORTER_H
