#pragma once

#include <cstdint>
#include <initializer_list>
#include <string>
#include <vector>

namespace Caver {
namespace Editor {

enum class SceneObjectRole { Anchor, Spawn, Portal, PointLight, LightRig, CameraRegion, TeleportRegion, Trigger, Collider, UtilityShape, Effects, Audio, Program, Trigger3D, TeleportDestination };

struct SceneObjectRoleFacts {
    bool spawn = false;
    bool portal = false;
    int lights = 0;
    bool pointLight = false;
    bool camera = false;
    bool teleport = false;
    bool trigger = false;
    bool collision = false;
    bool utility = false;
    bool effects = false;
    bool audio = false;
    bool program = false;
    bool trigger3D = false;
};

inline SceneObjectRole ResolveSceneObjectRole(const SceneObjectRoleFacts& facts) {
    if (facts.portal) return SceneObjectRole::Portal;
    if (facts.spawn) return SceneObjectRole::Spawn;
    if (facts.teleport) return SceneObjectRole::TeleportRegion;
    if (facts.camera) return SceneObjectRole::CameraRegion;
    if (facts.trigger3D) return SceneObjectRole::Trigger3D;
    if (facts.trigger) return SceneObjectRole::Trigger;
    if (facts.effects) return SceneObjectRole::Effects;
    if (facts.audio) return SceneObjectRole::Audio;
    if (facts.program) return SceneObjectRole::Program;
    if (facts.collision) return SceneObjectRole::Collider;
    if (facts.utility) return SceneObjectRole::UtilityShape;
    if (facts.lights > 1 || (facts.lights == 1 && !facts.pointLight))
        return SceneObjectRole::LightRig;
    if (facts.pointLight) return SceneObjectRole::PointLight;
    return SceneObjectRole::Anchor;
}

// Scan bounded source tokens, skipping line comments and Lua long comments
// and strings. These roles require calls, rather than substrings in names.
inline void ObserveSceneRoleCallback(const std::string& source, SceneObjectRoleFacts& facts,
                                    std::vector<std::string>* cameraTargets = nullptr) {
    if (source.empty()) return;
    facts.trigger = true;
    if (source.size() > 65536) return;
    std::vector<std::string> tokens;
    const auto word = [](unsigned char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
               (c >= '0' && c <= '9') || c == '_';
    };
    const auto skipLong = [&source](std::size_t& position) {
        if (position >= source.size() || source[position] != '[') return false;
        auto delimiter = position + 1;
        while (delimiter < source.size() && source[delimiter] == '=') ++delimiter;
        if (delimiter >= source.size() || source[delimiter] != '[') return false;
        const auto marks = source.substr(position + 1, delimiter - position - 1);
        position = delimiter + 1;
        for (auto end = source.find(']', position); end != source.npos; end = source.find(']', end + 1)) {
            if (source.substr(end + 1, marks.size()) == marks &&
                end + 1 + marks.size() < source.size() && source[end + 1 + marks.size()] == ']') {
                position = end + 2 + marks.size();
                return true;
            }
        }
        position = source.size();
        return true;
    };
    for (std::size_t pos = 0; pos < source.size();) {
        if (static_cast<unsigned char>(source[pos]) <= ' ') { ++pos; continue; }
        if (source.substr(pos, 2) == "--") {
            pos += 2;
            if (!skipLong(pos)) {
                pos = source.find_first_of("\r\n", pos);
                if (pos == source.npos) break;
            }
            continue;
        }
        if (skipLong(pos)) { tokens.emplace_back(); continue; }
        const auto start = pos++;
        const char first = source[start];
        if (first == '"' || first == '\'') {
            while (pos < source.size()) {
                if (source[pos++] == first) break;
                if (source[pos - 1] == '\\' && pos < source.size()) ++pos;
            }
            tokens.push_back(source.substr(start, pos - start));
        } else {
            if (word(first)) while (pos < source.size() && word(source[pos])) ++pos;
            if (first == '.' && pos < source.size() && source[pos] == '.') ++pos;
            tokens.push_back(source.substr(start, pos - start));
        }
    }
    const auto match = [&tokens](std::size_t start, std::initializer_list<const char*> pattern) {
        if (pattern.size() > tokens.size() - start) return false;
        for (const auto expected : pattern) if (tokens[start++] != expected) return false;
        return true;
    };
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        const bool topLevelReceiver = i == 0 || (tokens[i - 1] != "." && tokens[i - 1] != ":");
        if (topLevelReceiver) {
            facts.camera |= match(i, {"Camera", ".", "FocusAtShape", "(", "self", ","}) ||
                            match(i, {"Camera", ".", "FocusAtShape", "(", "self", ")"}) ||
                            match(i, {"Camera", ".", "FollowShape", "(", "self", ","}) ||
                            match(i, {"Camera", ".", "FollowShape", "(", "self", ")"});
        }
        if (cameraTargets && topLevelReceiver && i + 10 < tokens.size() &&
            (match(i, {"Camera", ".", "FocusAtShape", "(", "Scene", ".", "Find", "("}) ||
             match(i, {"Camera", ".", "FollowShape", "(", "Scene", ".", "Find", "("}))) {
            const auto& name = tokens[i + 8];
            if (name.size() > 2 && (name.front() == '"' || name.front() == '\'') &&
                name.back() == name.front() && name.find('\\') == name.npos &&
                tokens[i + 9] == ")" && (tokens[i + 10] == ")" || tokens[i + 10] == ","))
                cameraTargets->push_back(name.substr(1, name.size() - 2));
        }
        facts.teleport |= match(i, {":", "setPosition", "(", "Scene", ".", "Find", "(", "self",
                                    ":", "identifier", "(", ")", "..", "\"_spawn\"",
                                    ")", ":", "position", "(", ")", ")"}) ||
                          match(i, {":", "setPosition", "(", "Scene", ".", "Find", "(", "self",
                                    ":", "identifier", "(", ")", "..", "'_spawn'",
                                    ")", ":", "position", "(", ")", ")"});
    }
}

struct SceneObjectRoleStyle {
    const char* label;
    std::uint32_t rgb;
};

inline SceneObjectRoleStyle SceneObjectRoleInfo(SceneObjectRole role) {
    switch (role) {
    case SceneObjectRole::Portal: return {"Portal", 0x74BBFF};
    case SceneObjectRole::Spawn: return {"Spawn point", 0x69DDA2};
    case SceneObjectRole::PointLight: return {"Point light", 0xFFD477};
    case SceneObjectRole::LightRig: return {"Scene light / rig", 0xFF9C61};
    case SceneObjectRole::CameraRegion: return {"Camera region", 0xADABFF};
    case SceneObjectRole::TeleportRegion: return {"Scripted teleport region", 0x6DDFE8};
    case SceneObjectRole::Trigger: return {"Scripted trigger", 0xFFAA91};
    case SceneObjectRole::Collider: return {"Collision shape", 0xDB9DAA};
    case SceneObjectRole::UtilityShape: return {"Utility shape", 0xBDCBDD};
    case SceneObjectRole::Effects: return {"Effects emitter", 0xFF987A};
    case SceneObjectRole::Audio: return {"Sound effect", 0x85E5BE};
    case SceneObjectRole::Program: return {"Program host", 0xE5AFFF};
    case SceneObjectRole::Trigger3D: return {"3D trigger", 0xF7BC80};
    case SceneObjectRole::TeleportDestination: return {"Teleport destination", 0x6DDFE8};
    case SceneObjectRole::Anchor: return {"Unclassified anchor", 0xB1BCCE};
    }
    return {"Unclassified anchor", 0xB1BCCE};
}

// Unit-square strokes shared by the desktop and touch marker renderers.
template<class Line>
void DrawSceneObjectRole(SceneObjectRole role, Line line) {
    switch (role) {
    case SceneObjectRole::Portal:
        line(-.65f, .8f, -.65f, -.8f); line(-.65f, -.8f, .2f, -.8f); line(.2f, -.8f, .2f, .8f);
        line(-.4f, .8f, .8f, .8f); line(.34f, .15f, .86f, .15f);
        line(.6f, -.08f, .86f, .15f); line(.6f, .38f, .86f, .15f);
        break;
    case SceneObjectRole::Effects:
        line(0, -.85f, -.67f, .18f); line(-.67f, .18f, -.38f, .73f);
        line(-.38f, .73f, .44f, .73f); line(.44f, .73f, .72f, .2f);
        line(.72f, .2f, .3f, -.25f); line(.3f, -.25f, .22f, .21f); line(.22f, .21f, 0, -.85f);
        break;
    case SceneObjectRole::Audio:
        line(-.75f, -.28f, -.32f, -.28f); line(-.32f, -.28f, .2f, -.69f);
        line(.2f, -.69f, .2f, .69f); line(.2f, .69f, -.32f, .28f);
        line(-.32f, .28f, -.75f, .28f); line(-.75f, .28f, -.75f, -.28f);
        line(.44f, -.37f, .75f, 0); line(.75f, 0, .44f, .37f);
        break;
    case SceneObjectRole::Program:
        line(-.26f, -.47f, -.76f, 0); line(-.76f, 0, -.26f, .47f);
        line(.26f, -.47f, .76f, 0); line(.76f, 0, .26f, .47f);
        line(.16f, -.74f, -.16f, .74f);
        break;
    case SceneObjectRole::TeleportDestination:
        line(0, -.8f, 0, .22f); line(-.36f, -.12f, 0, .22f); line(.36f, -.12f, 0, .22f);
        line(-.68f, .26f, -.68f, .64f); line(-.68f, .64f, .68f, .64f);
        line(.68f, .64f, .68f, .26f);
        break;
    case SceneObjectRole::Trigger3D:
        line(-.6f, -.32f, 0, -.73f); line(0, -.73f, .6f, -.32f);
        line(.6f, -.32f, .6f, .4f); line(.6f, .4f, 0, .8f);
        line(0, .8f, -.6f, .4f); line(-.6f, .4f, -.6f, -.32f);
        line(-.6f, -.32f, 0, .06f); line(0, .06f, .6f, -.32f); line(0, .06f, 0, .8f);
        break;
    case SceneObjectRole::CameraRegion:
    case SceneObjectRole::Trigger:
    case SceneObjectRole::Collider:
    case SceneObjectRole::UtilityShape:
    case SceneObjectRole::TeleportRegion:
        line(-.72f, -.66f, .72f, -.66f); line(.72f, -.66f, .72f, .66f);
        line(.72f, .66f, -.72f, .66f); line(-.72f, .66f, -.72f, -.66f);
        if (role == SceneObjectRole::CameraRegion) {
            line(-.35f, 0, .35f, 0); line(0, -.3f, 0, .3f);
        } else if (role == SceneObjectRole::Trigger) {
            line(0, -.37f, 0, .12f); line(0, .31f, 0, .42f);
        } else if (role == SceneObjectRole::TeleportRegion) {
            line(-.37f, 0, .39f, 0); line(.12f, -.25f, .39f, 0); line(.12f, .25f, .39f, 0);
        } else if (role == SceneObjectRole::Collider) {
            line(-.46f, .28f, .45f, .28f);
        }
        break;
    case SceneObjectRole::Spawn:
        line(0, .95f, -.63f, -.12f); line(-.63f, -.12f, -.5f, -.65f);
        line(-.5f, -.65f, .5f, -.65f); line(.5f, -.65f, .63f, -.12f);
        line(.63f, -.12f, 0, .95f); line(-.23f, -.2f, .23f, -.2f);
        break;
    case SceneObjectRole::PointLight:
    case SceneObjectRole::LightRig:
        line(-.48f, -.5f, .48f, -.5f); line(.48f, -.5f, .48f, .15f);
        line(.48f, .15f, 0, .5f); line(0, .5f, -.48f, .15f); line(-.48f, .15f, -.48f, -.5f);
        line(-.23f, .73f, .23f, .73f); line(-.88f, -.22f, -.64f, -.22f);
        line(.64f, -.22f, .88f, -.22f); line(0, -.68f, 0, -.96f);
        if (role == SceneObjectRole::LightRig) {
            line(-.62f, -.62f, -.85f, -.85f); line(.62f, -.62f, .85f, -.85f);
        }
        break;
    case SceneObjectRole::Anchor:
        line(0, -.8f, .77f, 0); line(.77f, 0, 0, .8f);
        line(0, .8f, -.77f, 0); line(-.77f, 0, 0, -.8f);
        line(-.18f, -.23f, .2f, -.23f); line(.2f, -.23f, 0, .08f);
        line(0, .28f, 0, .36f);
        break;
    }
}

enum class SceneRoleValue { Number, Integer, Boolean, Text };
struct SceneRoleField {
    int payload;
    unsigned field;
    SceneRoleValue type;
    const char* label;
    double minimum;
    double maximum;
    double defaultValue;
    const char* defaultText = "";
};

inline const SceneRoleField* FindSceneRoleField(int payload, unsigned field) {
    static constexpr SceneRoleField fields[] = {
        {130, 2, SceneRoleValue::Number, "Intensity", 0, 100, 1},
        {130, 7, SceneRoleValue::Number, "Radius", 0, 1000000, 250},
        {121, 3, SceneRoleValue::Boolean, "Solid collision", 0, 1, 0},
        {121, 6, SceneRoleValue::Number, "Minimum depth", -1000000, 1000000, -15},
        {121, 7, SceneRoleValue::Number, "Maximum depth", -1000000, 1000000, 15},
        {121, 11, SceneRoleValue::Boolean, "Collider enabled", 0, 1, 1},
        {140, 1, SceneRoleValue::Text, "Sound asset", 0, 0, 0},
        {140, 2, SceneRoleValue::Number, "Delay (seconds)", 0, 3600, 0},
        {140, 3, SceneRoleValue::Number, "Volume", 0, 1, 1},
        {157, 1, SceneRoleValue::Boolean, "Execute once", 0, 1, 0},
        {157, 3, SceneRoleValue::Boolean, "Program enabled", 0, 1, 0},
        {157, 4, SceneRoleValue::Integer, "Program trigger", 0, 10, 1},
        {250, 4, SceneRoleValue::Integer, "Maximum particles", 1, 100000, 30},
        {250, 6, SceneRoleValue::Boolean, "Destroy when finished", 0, 1, 0},
        {250, 8, SceneRoleValue::Boolean, "Use local particle space", 0, 1, 0},
        {566, 1, SceneRoleValue::Number, "Trigger radius", 0.001, 1000000, 2},
        {566, 3, SceneRoleValue::Boolean, "Use box extents", 0, 1, 0},
        {566, 4, SceneRoleValue::Text, "Target tag", 0, 0, 0, "hero"},
        {566, 5, SceneRoleValue::Boolean, "One shot", 0, 1, 0},
        {501, 1, SceneRoleValue::Integer, "Facing (-1 or 1)", -1, 1, 1},
        {500, 1, SceneRoleValue::Text, "Destination scene", 0, 0, 0},
        {500, 2, SceneRoleValue::Text, "Destination spawn", 0, 0, 0},
        {500, 3, SceneRoleValue::Boolean, "Tap to enter", 0, 1, 0},
    };
    for (const auto& entry : fields)
        if (entry.payload == payload && entry.field == field) return &entry;
    return nullptr;
}

} // namespace Editor
} // namespace Caver
