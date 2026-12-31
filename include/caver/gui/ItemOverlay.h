#ifndef CAVER_ITEMOVERLAY_H
#define CAVER_ITEMOVERLAY_H

#include "caver/core/NativeLayout.h"
#include <map>
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>

#include "FontText.h"
#include "GUIView.h"
#include "../render/Sprite.h"

namespace Caver {

class GameState;
class Item;

class ItemOverlay : public GUIView {
public:
    struct ItemInfo {
        boost::shared_ptr<Item> item;
        int count;
        ItemInfo() : item(), count(0) {}
        ItemInfo(const boost::shared_ptr<Item>& it, int cnt = 1) : item(it), count(cnt) {}
        ~ItemInfo();
    };

    ItemOverlay();
    ~ItemOverlay() override;

    void InitWithGameState(const boost::shared_ptr<GameState>& gameState);
    bool IsOverlayItem(const boost::shared_ptr<Item>& item);
    void UpdateItemCount(const boost::shared_ptr<Item>& item);
    void Update(float deltaTime) override;
    void UpdateSprites();
    void DrawRect(RenderingContext* context, const Rectangle& rect,
                  const Matrix4& transform) override;

private:
    boost::shared_ptr<GameState> m_gameState;           // +256
    bool m_active;                                      // +272
    char _pad273[7];                                    // +273..279
    std::vector<ItemInfo> m_items;                      // +280
    std::map<std::string, unsigned long> m_itemCounts;  // +304
    Sprite m_sprite1;                                   // +328
    Sprite m_sprite2;                                   // +416
    FontText m_fontText;                                // +504
};

#if defined(CAVER_ORIGINAL)
static_assert(sizeof(ItemOverlay) == CAVER_LAYOUT_VALUE(744, 556), "ItemOverlay size mismatch");
#elif (defined(_GLIBCXX_USE_CXX11_ABI) && _GLIBCXX_USE_CXX11_ABI) || defined(CAVER_EXPT)
// GNU libstdc++ C++11 ABI: size/layout differs from libc++ due to std::string/STL layout
#elif !defined(_MSC_VER) && !(defined(RUBY_CAVER) && RUBY_CAVER)
static_assert(sizeof(ItemOverlay) == CAVER_LAYOUT_VALUE(744, 556), "ItemOverlay size mismatch");
#endif

} // namespace Caver

#endif // CAVER_ITEMOVERLAY_H
