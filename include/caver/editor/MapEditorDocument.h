#pragma once

#if (defined(RUBY_CAVER) && RUBY_CAVER) || defined(AEVORA_HAS_RECAVER)

#include <cstddef>
#include <string>
#include <vector>

namespace Caver {
namespace MapEditor {

struct Portal {
    std::string destination_name;
    bool has_destination_name = false;
    int direction = 1;
    int pass_direction = -1;
    int ignore_in_positioning = -1;
    bool has_direction = false;
    bool has_pass_direction = false;
    bool has_ignore_in_positioning = false;
    std::string extraFields;
};

struct Node {
    std::string level_name;
    bool has_level_name = false;
    std::vector<Portal> portals;
    int type = 0;
    bool hidden = false;
    int experience_level = -1;
    std::string music;
    bool has_portal = false;
    int num_treasures = 0;
    std::string title;
    bool ignore_in_statistics = false;
    bool has_type = false;
    bool has_hidden = false;
    bool has_experience_level = false;
    bool has_music = false;
    bool has_has_portal = false;
    bool has_num_treasures = false;
    bool has_title = false;
    bool has_ignore_in_stats = false;
    bool has_position = false;
    bool has_position_x = false;
    bool has_position_y = false;
    float position_x = 0;
    float position_y = 0;
    std::string extraPositionFields;
    std::string extraFields;
};

struct Zone {
    std::string name;
    bool has_name = false;
    std::string title;
    bool has_title = false;
    std::vector<Node> nodes;
    int experience_level = -1;
    bool has_experience_level = false;
    std::string music;
    bool has_music = false;
    std::string extraFields;
};

struct Document {
    std::vector<Zone> zones;
    std::string extraFields;
};

struct Placement {
    float x = 0;
    float y = 0;
    std::string title;
    std::string parent;
    std::string positionedFrom;
    std::size_t portalIndex = 0;
    int treasures = 0;
    bool hasPortal = false;
    bool reached = false;
};

struct Link {
    std::string from;
    std::string to;
    bool forward = false;
    bool backward = false;
    bool drawsInGame = false;
};

struct Issue {
    std::string level;
    std::string message;
};

struct Preview {
    std::vector<Placement> nodes;
    std::vector<Link> links;
    std::vector<Link> gameLinks;
    std::vector<Issue> issues;
};

Document Decode(const std::string& bytes);
std::string Encode(const Document& document);
constexpr float UnitsPerLink = 54.0f;
int DirectionForOffset(float dx, float dy);
bool MoveNode(Document& document, const std::string& level, float dx, float dy);
Preview BuildPreview(const Document& document);
std::vector<std::string> FindRoute(const Document& document,
                                   const std::string& from, const std::string& to);

} // namespace MapEditor
} // namespace Caver

#endif
