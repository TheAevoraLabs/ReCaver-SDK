// Recovered from libswordigo.so (1.4.13) evidence — Map
// ctor @0x4778E8, LoadFromProtobufMessage @0x47790C,
// UnflagAllNodes @0x478290, RecursivelySetNodePositions @0x4782FC,
// NodeForName @0x4784D8, SaveToProtobufMessage @0x478550, FindPath @0x478868.
//
// sizeof 0x48 (72 bytes).
// Field layout:
//   +0   std::vector<boost::shared_ptr<MapNode>> m_nodes    (24 bytes)
//   +24  std::map<std::string, boost::shared_ptr<MapNode>> m_nodeMap (24 bytes)
//   +48  std::map<std::string, boost::shared_ptr<MapZone>> m_zones   (24 bytes)
//
// Credits: Quantum Creeper / Aevora Labs.
#ifndef CAVER_MAP_H
#define CAVER_MAP_H

#include "caver/core/NativeLayout.h"
#include <cstddef>
#include <string>
#include <map>
#include <vector>
#include <boost/shared_ptr.hpp>

#include "MapZone.h"
#include "MapNode.h"

namespace Caver {

class MapPath {
public:
    std::string NodeAtIndex(int index);
    void InsertNode(int index, const std::string& name);
    void EraseNode(int index);
    std::vector<std::string> m_names;  // +0
};

namespace Proto {
class Map;
}

class Map {
public:
    Map();
    ~Map();

    void LoadFromProtobufMessage(const Proto::Map& message);
    void SaveToProtobufMessage(Proto::Map* message) const;
    boost::shared_ptr<MapNode> NodeForName(const std::string& name);
    void UnflagAllNodes();
    boost::shared_ptr<MapNode> nodeAtIndex(int index);
    boost::shared_ptr<MapPath> FindPath(const std::string& from, const std::string& to);
    void RecursivelySetNodePositions(MapNode* node);

#if defined(RUBY_CAVER) && RUBY_CAVER
    struct PlacementLink {
        const MapNode* source = nullptr;
        std::size_t portalIndex = 0;
    };
    void LoadEditorPreview(const Proto::Map& message, std::vector<PlacementLink>& placement);
#endif

    std::vector<boost::shared_ptr<MapNode> > m_nodes;                     // +0
    std::map<std::string, boost::shared_ptr<MapNode> > m_nodeMap;         // +24
    std::map<std::string, boost::shared_ptr<MapZone> > m_zones;           // +48

#if defined(RUBY_CAVER) && RUBY_CAVER
private:
    void LoadMap(const Proto::Map& message, std::vector<PlacementLink>* placement);
    void PositionNodes(MapNode* node, std::vector<PlacementLink>* placement);
#endif
};

// Golden aarch64 NDK-libc++ layout anchor; MSVC STL member sizes differ,
// so this assert is Android/Linux-only (the Windows build is self-consistent
// under MSVC STL and does not claim golden byte-layout parity).
#if defined(CAVER_ORIGINAL)
static_assert(sizeof(Map) == CAVER_LAYOUT_VALUE(72, 36), "Map sizeof must be 72 bytes");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(Map) == CAVER_LAYOUT_VALUE(72, 36), "Map sizeof must be 72 bytes");
#endif

} // namespace Caver

#endif // CAVER_MAP_H
