#include <caver/gui/AdventurerProfile.h>
#include <caver/mod/ModEvents.h>
#include <caver/scene/Scene.h>
#include <caver/scene/SceneObject.h>
#include <cstdio>
using namespace Caver::AdventurerProfile;
static void Refresh(void*) { RefreshHiroProfileView(); }
static int CustomTitle(CaverProfileTextV1* out,void*) {
    out->objective_detail="Explore the world with your companion";
    return 1;
}
#ifdef _WIN32
#define DEMO_EXPORT __declspec(dllexport)
#else
#define DEMO_EXPORT __attribute__((visibility("default")))
#endif
extern "C" DEMO_EXPORT void recaver_mod_init(){
    CaverProfileActionV1 a={sizeof(a),"example.adventurer.refresh","Portrait","ui_tab_char",0,Refresh,nullptr,nullptr};
    RegisterProfileAction(a);
    recaver_profile_register_provider_v1(CustomTitle,nullptr);
    CaverPortraitConfigV1 cfg={sizeof(cfg),.25f,1.f,.73f,"hiro_stand"};
    SetPortraitConfig(cfg);
    // Optional visual-only replacement. If this object isn't authored in a
    // mod scene, the active real Hiro remains the default.
    Caver::Mod::Events::OnSceneLoaded([](Caver::Scene* scene,const std::string&){
        if(auto hero=scene->ObjectWithIdentifier("mod_profile_hero"))SetHiroObject(hero.get());
    });
}
