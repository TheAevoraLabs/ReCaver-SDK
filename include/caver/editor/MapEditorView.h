#pragma once

#if (defined(RUBY_CAVER) && RUBY_CAVER) || defined(AEVORA_HAS_RECAVER)

#include <vector>

namespace Caver {

class MapEditorView {
public:
    enum class Art { Hex, Town, Boss, Portal, Treasure, Selection };

    struct Badge {
        Art art;
        float x;
        float y;
    };

    struct NodeArt {
        Art emblem = Art::Hex;
        float scale = 1;
        float radius = 16;
        float opacity = 1;
        bool selected = false;
        std::vector<Badge> badges;
    };

    struct PathArt {
        float start = 0;
        float end = 0;
        float cap = 0;
        float width = 0;
        float capLeftUV = 0;
        float capRightUV = 0;
    };

    static NodeArt ComposeNode(int type, bool portal, int treasures, bool interior,
                               bool selected, bool dimmed);
    static const char* BackgroundFragmentShader();
    static PathArt ComposePath(float distance, float fromScale, float toScale);
};

} // namespace Caver

#endif
