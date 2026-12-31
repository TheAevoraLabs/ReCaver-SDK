#pragma once
// A hint only: never bypasses mod asset resolution or caches authoritative
// scene bytes. One bounded worker warms ordinary files before portal travel.
#if (defined(__ANDROID__) && !defined(CAVER_ORIGINAL) && !(defined(RUBY_CAVER) && RUBY_CAVER)) || defined(CAVER_SCENE_PREFETCH_TEST)
#include <algorithm>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

namespace Caver { namespace AndroidScenePrefetch {

inline bool Warm(const std::string& path) {
    // O_NONBLOCK avoids hanging on an unexpected FIFO, and the stat check
    // means this only ever advises regular files, not devices.
    const int fd = ::open(path.c_str(), O_RDONLY | O_CLOEXEC | O_NONBLOCK);
    if (fd < 0) return false;
    struct stat info{};
    bool advised = false;
    if (::fstat(fd, &info) == 0 && S_ISREG(info.st_mode) && info.st_size > 0) {
        const off_t limit = 4 * 1024 * 1024;
        // Android ARMv7 stat::st_size is wider than off_t. Clamp in the
        // stat field's type before narrowing to the bounded advisory range.
        const off_t length = static_cast<off_t>(
            std::min<decltype(info.st_size)>(info.st_size, limit));
        advised = ::posix_fadvise(fd, 0, length, POSIX_FADV_WILLNEED) == 0;
    }
    ::close(fd);
    return advised;
}
class Worker {
public:
    static Worker& Instance() {
        static Worker worker;
        return worker;
    }
    // Replace the pending batch; a busy worker completes at most one old
    // advisory call. Never block gameplay waiting for completion.
    void Replace(std::vector<std::string> paths) noexcept {
        try {
            std::lock_guard<std::mutex> guard(mutex_);
            pending_.clear();
            for (auto& path : paths) {
                if (pending_.size() == 4) break;
                if (!path.empty() && std::find(pending_.begin(), pending_.end(), path) == pending_.end())
                    pending_.push_back(std::move(path));
            }
            if (!pending_.empty() && !thread_.joinable())
                thread_ = std::thread([this] { Run(); });
            cv_.notify_one();
        } catch (...) {
            // Prefetch is optional, including under memory pressure.
        }
    }
    void Cancel() {
        std::lock_guard<std::mutex> guard(mutex_);
        pending_.clear();
    }
    ~Worker() {
        {
            std::lock_guard<std::mutex> guard(mutex_);
            stopping_ = true;
            pending_.clear();
        }
        cv_.notify_all();
        if (thread_.joinable()) thread_.join();
    }
private:
    void Run() {
        for (;;) {
            std::string path;
            {
                std::unique_lock<std::mutex> lock(mutex_);
                cv_.wait(lock, [this] { return stopping_ || !pending_.empty(); });
                if (stopping_) return;
                path = std::move(pending_.front());
                pending_.pop_front();
            }
            Warm(path);
        }
    }
    std::mutex mutex_;
    std::condition_variable cv_;
    std::deque<std::string> pending_;
    std::thread thread_;
    bool stopping_ = false;
};
}} // namespace Caver::AndroidScenePrefetch
#endif
