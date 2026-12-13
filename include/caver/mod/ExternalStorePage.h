// Optional external-session pause page. Credit: Quantum Creeper / Aevora Labs.
#ifndef CAVER_EXTERNAL_STORE_PAGE_H
#define CAVER_EXTERNAL_STORE_PAGE_H

#include "ModSupport.h"

#if CAVER_MOD_ENABLED && !defined(CAVER_ORIGINAL)
#include <boost/shared_ptr.hpp>
#include "NativeHook.h"

namespace Caver {
class MenuViewPage;
class PlayerProfile;
class TabbedMenuView;
namespace Mod {

using ExternalStoreFactory = boost::shared_ptr<MenuViewPage> (*)(void*);
using ExternalStoreAvailable = bool (*)(void*);

// Game thread only. Unregister before unloading the provider library.
CAVER_MOD_API bool InstallExternalStorePage(void* context, ExternalStoreFactory factory,
                                            ExternalStoreAvailable available);
CAVER_MOD_API void RemoveExternalStorePage(void* context);

bool AddExternalStoreTab(PlayerProfile* profile, const boost::shared_ptr<TabbedMenuView>& menu);
boost::shared_ptr<MenuViewPage> BuildExternalStorePage(PlayerProfile* profile);

} // namespace Mod
} // namespace Caver
#endif
#endif
