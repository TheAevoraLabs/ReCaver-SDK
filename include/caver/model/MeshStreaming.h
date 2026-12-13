#pragma once

#include <algorithm>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstddef>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <system_error>
#include <thread>
#include <utility>
#include <vector>

namespace Caver {

// CPU work can run on bounded workers. Resource publication is explicitly
// pumped by the scene or viewport that owns the renderer and its context.
class MeshStreaming {
    struct OwnerState;
    struct Budget;
    struct Reservation;

public:
    using Owner = std::shared_ptr<OwnerState>;
    using Publication = std::function<void()>;
    using Decode = std::function<Publication()>;

    struct Usage {
        std::size_t jobs;
        std::size_t bytes;
        std::size_t failed;
    };

    static MeshStreaming& Shared() {
        static MeshStreaming streaming;
        return streaming;
    }

    // Dropping the last handle cancels queued work and discards results.
    // Each viewport or gameplay session should have its own owner.
    Owner CreateOwner() const {
        return std::make_shared<OwnerState>();
    }

    // The decode closure must own its input and may not use the VFS's
    // mutable scope, any scene objects, or a graphics context.
    bool Submit(const Owner& owner, float priority, std::size_t estimatedBytes, Decode decode) {
        if (!owner || !decode || !std::isfinite(priority))
            return false;
#if defined(__EMSCRIPTEN__) // Caver browser port
#if defined(__EMSCRIPTEN__) && !defined(__EMSCRIPTEN_PTHREADS__)
        if (owner->thread != std::this_thread::get_id())
            return false;
        // Keep decode deferred and budgeted. The owner pumps this closure on
        // the main thread when browser pthreads are unavailable.
        return SubmitOwner(owner, priority, [this, decode = std::move(decode)] {
            auto publication = decode();
            if (publication) publication();
        }, estimatedBytes);
#else
        {
            std::lock_guard<std::mutex> lock(workerMutex_);
            for (auto it = pending_.begin(); it != pending_.end();) {
                if (it->owner.expired())
                    it = pending_.erase(it);
                else
                    ++it;
            }
            auto reservation = Reserve(estimatedBytes);
            if (!reservation || stopping_ || workers_.empty())
                return false;
            pending_.push_back({priority, owner, std::move(decode), std::move(reservation)});
        }
        workAvailable_.notify_one();
        return true;
#endif
#else // Caver browser port
        {
            std::lock_guard<std::mutex> lock(workerMutex_);
            for (auto it = pending_.begin(); it != pending_.end();) {
                if (it->owner.expired())
                    it = pending_.erase(it);
                else
                    ++it;
            }
            auto reservation = Reserve(estimatedBytes);
            if (!reservation || stopping_ || workers_.empty())
                return false;
            pending_.push_back({priority, owner, std::move(decode), std::move(reservation)});
        }
        workAvailable_.notify_one();
        return true;
#endif // Caver browser port
    }

    // Existing mesh providers can stage GPU-bound work directly, without
    // passing renderer-sensitive imports to the CPU worker.
    bool SubmitOwner(const Owner& owner, float priority, Publication publication,
                     std::size_t estimatedBytes = 0) {
        if (!owner || !publication || !std::isfinite(priority))
            return false;
        auto reservation = Reserve(estimatedBytes);
        if (!reservation)
            return false;
        QueuePublication(*owner, priority, std::move(publication), std::move(reservation));
        return true;
    }

    // The time budget is checked between publications. A single upload can
    // exceed it, so providers should submit independently bounded chunks.
    std::size_t Pump(const Owner& owner, std::size_t maxPublications = 4, double maxMilliseconds = 2.0) {
        if (!owner || owner->thread != std::this_thread::get_id() ||
            !std::isfinite(maxMilliseconds) || maxMilliseconds <= 0)
            return 0;
        const std::weak_ptr<OwnerState> lane = owner;
        using Clock = std::chrono::steady_clock;
        const auto started = Clock::now();
        std::size_t published = 0;
        while (published < maxPublications &&
               std::chrono::duration<double, std::milli>(Clock::now() - started).count() < maxMilliseconds) {
            Completion completion;
            {
                const auto active = lane.lock();
                if (!active)
                    break;
                std::lock_guard<std::mutex> lock(active->mutex);
                if (active->ready.empty())
                    break;
                auto next = HighestPriority(active->ready);
                completion = std::move(*next);
                active->ready.erase(next);
            }
            try {
                completion.publish();
            } catch (...) {
                RecordFailure();
            }
            ++published;
        }
        return published;
    }

    Usage CurrentUsage() const {
        std::lock_guard<std::mutex> lock(budget_->mutex);
        return {budget_->jobs, budget_->bytes, budget_->failed};
    }

    MeshStreaming(const MeshStreaming&) = delete;
    MeshStreaming& operator=(const MeshStreaming&) = delete;

private:
    struct Budget {
        std::mutex mutex;
        std::size_t jobs = 0;
        std::size_t bytes = 0;
        std::size_t failed = 0;
    };

    struct Reservation {
        Reservation(std::shared_ptr<Budget> state, std::size_t bytes)
            : budget(std::move(state)), bytes(bytes) {}

        ~Reservation() {
            std::lock_guard<std::mutex> lock(budget->mutex);
            --budget->jobs;
            budget->bytes -= bytes;
        }

        std::shared_ptr<Budget> budget;
        std::size_t bytes;
    };

    struct Completion {
        float priority = 0;
        Publication publish;
        std::shared_ptr<Reservation> reservation;
    };

    struct OwnerState {
        const std::thread::id thread = std::this_thread::get_id();
        std::mutex mutex;
        std::deque<Completion> ready;
    };

    struct Request {
        float priority = 0;
        std::weak_ptr<OwnerState> owner;
        Decode decode;
        std::shared_ptr<Reservation> reservation;
    };

    MeshStreaming() {
#if defined(__EMSCRIPTEN__) // Caver browser port
#if !defined(__EMSCRIPTEN__) || defined(__EMSCRIPTEN_PTHREADS__)
        workers_.reserve(2);
        for (int i = 0; i < 2; ++i) {
            try {
                workers_.emplace_back([this] { RunWorker(); });
            } catch (const std::system_error&) {
                break;
            }
        }
#endif
#else // Caver browser port
        workers_.reserve(2);
        for (int i = 0; i < 2; ++i) {
            try {
                workers_.emplace_back([this] { RunWorker(); });
            } catch (const std::system_error&) {
                break;
            }
        }
#endif // Caver browser port
    }

    ~MeshStreaming() {
        {
            std::lock_guard<std::mutex> lock(workerMutex_);
            stopping_ = true;
            pending_.clear();
        }
        workAvailable_.notify_all();
        for (auto& worker : workers_)
            worker.join();
    }

    template <typename Job>
    static typename std::deque<Job>::iterator HighestPriority(std::deque<Job>& jobs) {
        return std::max_element(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) {
            return a.priority < b.priority;
        });
    }

    std::shared_ptr<Reservation> Reserve(std::size_t bytes) {
        constexpr std::size_t maxJobs = 128;
        constexpr std::size_t maxBytes = std::size_t(96) * 1024 * 1024;
        std::lock_guard<std::mutex> lock(budget_->mutex);
        if (budget_->jobs >= maxJobs || bytes > maxBytes - budget_->bytes)
            return {};
        auto reservation = std::make_shared<Reservation>(budget_, bytes);
        ++budget_->jobs;
        budget_->bytes += bytes;
        return reservation;
    }

    static void QueuePublication(OwnerState& owner, float priority, Publication publication,
                                 std::shared_ptr<Reservation> reservation) {
        std::lock_guard<std::mutex> lock(owner.mutex);
        owner.ready.push_back({priority, std::move(publication), std::move(reservation)});
    }

    void RecordFailure() {
        std::lock_guard<std::mutex> lock(budget_->mutex);
        ++budget_->failed;
    }

    void RunWorker() {
        for (;;) {
            Request request;
            {
                std::unique_lock<std::mutex> lock(workerMutex_);
                workAvailable_.wait(lock, [this] { return stopping_ || !pending_.empty(); });
                if (stopping_)
                    return;
                auto next = HighestPriority(pending_);
                request = std::move(*next);
                pending_.erase(next);
            }
            if (request.owner.expired())
                continue;
            try {
                auto publish = request.decode();
                if (publish) {
                    if (auto owner = request.owner.lock())
                        QueuePublication(*owner, request.priority, std::move(publish), std::move(request.reservation));
                }
            } catch (...) {
                RecordFailure();
            }
        }
    }

    std::shared_ptr<Budget> budget_ = std::make_shared<Budget>();
    std::mutex workerMutex_;
    std::condition_variable workAvailable_;
    std::deque<Request> pending_;
    std::vector<std::thread> workers_;
    bool stopping_ = false;
};

} // namespace Caver
