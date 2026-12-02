#ifndef CAVER_RENDER_WORLD_WIND_SETTINGS_H
#define CAVER_RENDER_WORLD_WIND_SETTINGS_H

// Runtime, Component, and Lua-configurable 3D world wind & breeze settings.
// Copyright (c) Quantum Creeper / Aevora Labs.

#include <algorithm>
#include <cmath>

namespace Caver {

struct WorldWindConfig {
    bool enabled = true;
    bool activeInScene = false;
    float windX = 5.5f;
    float windZ = 2.8f;
    float gustStrength = 1.0f;
    float swayStrength = 0.85f;
    float breezeRate = 10.0f;
    float travel = 0.0f;
};

class WorldWind {
public:
    static WorldWindConfig& Config() {
        static WorldWindConfig s_config;
        return s_config;
    }

    static void Update(float dt, bool isWorld3D) {
        WorldWindConfig& cfg = Config();
        cfg.activeInScene = isWorld3D && cfg.enabled;
        if (!cfg.activeInScene || dt <= 0.0f)
            return;
        const float speed = std::sqrt(cfg.windX * cfg.windX + cfg.windZ * cfg.windZ);
        cfg.travel += std::max(0.5f, speed * 0.45f) * dt;
        if (cfg.travel > 10000.0f)
            cfg.travel -= 10000.0f;
    }
};

} // namespace Caver

#endif // CAVER_RENDER_WORLD_WIND_SETTINGS_H
