#pragma once

#include "../core/Vector3.h"
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace Caver {

enum class NavigationStatus3D { Unavailable, Unreachable, Partial, Complete };
const char* NavigationStatusName(NavigationStatus3D status);

struct NavigationPath3D {
    NavigationStatus3D status = NavigationStatus3D::Unavailable;
    std::vector<Vector3> points;
};

struct NavigationProfile3D {
    float radius = 14;
    float height = 56;
    float maxClimb = 8;
    float maxSlope = 45;
};

class Navigation3D {
public:
    Navigation3D();
    ~Navigation3D();
    bool LoadRegion(const void* key, const std::string& assetPath);
    bool SetRegion(const void* key, const unsigned char* bytes, size_t size);
    void RemoveRegion(const void* key);
    void Clear();
    NavigationPath3D FindPath(const Vector3& from, const Vector3& to,
                              const NavigationProfile3D& agent) const;
    bool ProjectPoint(const Vector3& point, const NavigationProfile3D& agent, Vector3& projected) const;
    uint64_t Revision() const;
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

#ifdef CAVER_NAVIGATION_BAKER
struct NavigationGeometry3D {
    std::vector<float> vertices;
    std::vector<int> indices;
};
std::vector<unsigned char> BakeNavigation3D(const NavigationGeometry3D& geometry,
                                           const NavigationProfile3D& profile,
                                           float cellSize, float cellHeight, std::string& error);
#endif

} // namespace Caver
