// Camera demand and residency for static mesh render pages.
#pragma once

#ifndef CAVER_ORIGINAL
#include "MeshStreaming.h"

#include <boost/shared_ptr.hpp>
#include <chrono>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace Caver {

class Mesh;
class MeshInstance;
class RenderingContext;

class MeshRenderStream : public std::enable_shared_from_this<MeshRenderStream> {
public:
    using MeshFactory = std::function<boost::shared_ptr<Mesh>(size_t, bool)>;
    using Payload = std::shared_ptr<const void>;
    struct DecodeJob {
        size_t estimatedBytes = 0;
        std::function<Payload()> decode;
    };
    using Prepare = std::function<DecodeJob(size_t)>;
    using PreparedFactory = std::function<boost::shared_ptr<Mesh>(size_t, const Payload&)>;

    MeshRenderStream(std::vector<int> sourceIndices, std::vector<bool> collision, MeshFactory factory)
        : indices_(std::move(sourceIndices)), collision_(std::move(collision)),
          factory_(std::move(factory)), pages_(indices_.size()),
          owner_(MeshStreaming::Shared().CreateOwner()) {}

    bool HasCollision(size_t page) const { return collision_[page]; }
    boost::shared_ptr<Mesh> FullMesh(size_t page) const { return factory_(indices_[page], false); }

    boost::shared_ptr<Mesh> CollisionMesh(size_t page) const {
        return collision_[page] ? factory_(indices_[page], true) : boost::shared_ptr<Mesh>{};
    }

    void SetWorker(Prepare prepare, PreparedFactory publish) {
        prepare_ = std::move(prepare);
        preparedFactory_ = std::move(publish);
    }

    void SetEvictionCallback(std::function<void()> callback) { onEviction_ = std::move(callback); }

    boost::shared_ptr<MeshInstance> Request(size_t page, float priority, bool demand);
    void BeginDraw(RenderingContext* context);
    bool HasPendingLoads() const;
    static void BeginFrame(RenderingContext* context);

private:
    using Clock = std::chrono::steady_clock;

    struct Page {
        boost::shared_ptr<MeshInstance> instance;
        Clock::time_point lastDemand;
        bool pending = false;
        bool failed = false;
    };

    std::vector<int> indices_;
    std::vector<bool> collision_;
    MeshFactory factory_;
    std::vector<Page> pages_;
    Prepare prepare_;
    PreparedFactory preparedFactory_;
    std::function<void()> onEviction_;
    MeshStreaming::Owner owner_;
    void Prune(Clock::time_point now);
    Clock::time_point nextPrune_;
    RenderingContext* context_ = nullptr;
};

} // namespace Caver
#endif
