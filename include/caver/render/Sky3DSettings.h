#ifndef CAVER_RENDER_SKY3D_SETTINGS_H
#define CAVER_RENDER_SKY3D_SETTINGS_H

// Runtime and Lua-configurable 3D physical sky, cloud, and tone-map settings.
// Copyright (c) Quantum Creeper / Aevora Labs.

#include <string>

namespace Caver {

struct Sky3DConfig {
    bool enabled = true;
    bool cloudsEnabled = true;
    bool neglectMissingBackgroundIn3D = true;

    float sunAzimuthDeg = 42.0f;
    float sunElevationDeg = 28.0f;
    float sunIntensity = 1.0f;
    float sunDiscScale = 1.0f;

    float airDensity = 1.0f;
    float hazeDensity = 1.0f;
    float hazeGlow = 0.78f;
    float ozoneDensity = 1.0f;

    float cloudCoverage = 0.44f;
    float cloudDensity = 0.78f;
    float cloudSpeed = 0.014f;
    float cloudHeight = 1.0f;

    float exposure = 1.15f;
    float saturation = 1.08f;
    float gamma = 1.0f;

    float airColor[3] = {1.0f, 1.0f, 1.0f};
    float groundColor[3] = {0.22f, 0.25f, 0.28f};
    float cloudTint[3] = {1.0f, 0.98f, 0.94f};
};

class Sky3D {
public:
    static Sky3DConfig& Config() {
        static Sky3DConfig s_config;
        return s_config;
    }

    static bool ApplyPreset(const std::string& preset) {
        Sky3DConfig& cfg = Config();
        if (preset == "day" || preset == "default") {
            cfg = Sky3DConfig();
            return true;
        }
        if (preset == "sunset" || preset == "golden") {
            cfg = Sky3DConfig();
            cfg.sunAzimuthDeg = 58.0f;
            cfg.sunElevationDeg = 7.5f;
            cfg.sunIntensity = 1.25f;
            cfg.hazeDensity = 1.65f;
            cfg.hazeGlow = 0.84f;
            cfg.ozoneDensity = 1.35f;
            cfg.cloudCoverage = 0.52f;
            cfg.exposure = 1.25f;
            cfg.saturation = 1.18f;
            cfg.cloudTint[0] = 1.0f; cfg.cloudTint[1] = 0.84f; cfg.cloudTint[2] = 0.72f;
            return true;
        }
        if (preset == "twilight" || preset == "dusk") {
            cfg = Sky3DConfig();
            cfg.sunAzimuthDeg = 72.0f;
            cfg.sunElevationDeg = 1.8f;
            cfg.sunIntensity = 0.95f;
            cfg.airDensity = 1.2f;
            cfg.hazeDensity = 1.35f;
            cfg.ozoneDensity = 1.8f;
            cfg.cloudCoverage = 0.48f;
            cfg.exposure = 1.05f;
            cfg.saturation = 1.15f;
            cfg.cloudTint[0] = 0.85f; cfg.cloudTint[1] = 0.72f; cfg.cloudTint[2] = 0.92f;
            return true;
        }
        if (preset == "storm" || preset == "overcast") {
            cfg = Sky3DConfig();
            cfg.sunElevationDeg = 22.0f;
            cfg.sunIntensity = 0.55f;
            cfg.airDensity = 1.15f;
            cfg.hazeDensity = 2.4f;
            cfg.cloudCoverage = 0.76f;
            cfg.cloudDensity = 0.92f;
            cfg.cloudSpeed = 0.032f;
            cfg.exposure = 0.92f;
            cfg.saturation = 0.88f;
            cfg.cloudTint[0] = 0.68f; cfg.cloudTint[1] = 0.73f; cfg.cloudTint[2] = 0.80f;
            return true;
        }
        if (preset == "night") {
            cfg = Sky3DConfig();
            cfg.sunElevationDeg = -4.0f;
            cfg.sunIntensity = 0.30f;
            cfg.airDensity = 0.85f;
            cfg.hazeDensity = 0.75f;
            cfg.ozoneDensity = 1.4f;
            cfg.cloudCoverage = 0.35f;
            cfg.exposure = 0.85f;
            cfg.saturation = 0.95f;
            cfg.cloudTint[0] = 0.45f; cfg.cloudTint[1] = 0.52f; cfg.cloudTint[2] = 0.70f;
            return true;
        }
        return false;
    }
};

} // namespace Caver

#endif // CAVER_RENDER_SKY3D_SETTINGS_H
