// Stateless glyph-level hit-testing and text range measurement utility.
// Credit: Quantum Creeper / Aevora Labs.

#ifndef CAVER_TEXT_TEXTHITTESTER_H
#define CAVER_TEXT_TEXTHITTESTER_H

#if !defined(CAVER_ORIGINAL)

#include <string>

#include "../core/Rectangle.h"

namespace Caver {

class Font;

class TextHitTester {
public:
    static float MeasureWidth(const Font* font, const std::string& text,
                              int start = 0, int count = -1);
    static float CaretXForIndex(const Font* font, const std::string& text,
                                int index);
    static int IndexAtX(const Font* font, const std::string& text,
                        float localX);
    static Rectangle RectForRange(const Font* font, const std::string& text,
                                  float originX, float baselineY,
                                  float lineHeight, int startIdx, int endIdx);
};

} // namespace Caver

#endif // !defined(CAVER_ORIGINAL)

#endif // CAVER_TEXT_TEXTHITTESTER_H
