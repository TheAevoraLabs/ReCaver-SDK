#pragma once

#if !defined(CAVER_ORIGINAL)
#include <boost/shared_ptr.hpp>
#include <string>
#include <vector>

namespace Caver {

class GameEvent;

// The current load is synchronous on the game thread. Its events are
// published only after the incoming controller owns the world.
struct SceneTransitionPreparation {
    SceneTransitionPreparation();
    ~SceneTransitionPreparation();
    SceneTransitionPreparation(const SceneTransitionPreparation&) = delete;
    SceneTransitionPreparation& operator=(const SceneTransitionPreparation&) = delete;

    static SceneTransitionPreparation* Current();
    static void ReportError(const char* details);
    static void PublishEvents(std::vector<boost::shared_ptr<GameEvent>> events);

    std::string scenePath;
    std::string error;
    std::vector<boost::shared_ptr<GameEvent>> events;
};

} // namespace Caver
#endif
