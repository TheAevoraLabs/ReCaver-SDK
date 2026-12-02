#pragma once

#include "ModSupport.h"

#if CAVER_MOD_ENABLED

#include "GUILuaButton.h"
#include <vector>
#include <mutex>
#include <boost/shared_ptr.hpp>

namespace Caver {

class RenderingContext;

namespace Mod {

class GUILuaButtonManager {
public:
    static GUILuaButtonManager& Shared();

    boost::shared_ptr<GUILuaButton> CreateButton();
    boost::shared_ptr<GUILuaButton> GetButton(int id);
    boost::shared_ptr<GUILuaButton> GetButtonByTag(const std::string& tag);
    void RemoveButton(int id);
    void RemoveAll();

    // Frame hooks
    void Update(float deltaTime);
    void Render(RenderingContext* context, float screenW, float screenH);

    // Input hooks (returns true if a button consumed the touch)
    bool HandleTouchBegan(const Vector2& windowPoint, int touchId, float screenW, float screenH);
    bool HandleTouchMoved(const Vector2& windowPoint, int touchId, float screenW, float screenH);
    bool HandleTouchEnded(const Vector2& windowPoint, int touchId, float screenW, float screenH);

    // Lifecycle
    void OnSceneUnload();

private:
    GUILuaButtonManager();
    ~GUILuaButtonManager() = default;

    std::recursive_mutex* m_mutex;
    std::vector<boost::shared_ptr<GUILuaButton>> m_buttons;
    int m_nextId;
};

} // namespace Mod
} // namespace Caver

#endif // CAVER_MOD_ENABLED
