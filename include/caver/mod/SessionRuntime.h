#pragma once
#include "ModSupport.h"
#if CAVER_MOD_ENABLED
#include "ExternalSessionV2.h"
#include <boost/shared_ptr.hpp>
namespace Caver {
class GameViewController;
class GameSceneController;
class SceneObject;
class MonsterEntityComponent;
class PortalComponent;
class ProgramState;
class ProgramComponent;
class Scene;
namespace Mod {
bool SessionActive();
void BindSessionOwner(const boost::shared_ptr<ProgramState>&,SceneObject*);
GameSceneController* SessionOwner(const ProgramState*);
bool SessionSkipsTextures();
PortalComponent* SessionTapTarget(const GameSceneController*);
bool SessionPortalTap(SceneObject*);
bool HeadlessStopRequested();
bool SimulatesScene(const Scene*);
bool InactiveParticipant(const SceneObject*);
SceneObject* NearestPlayer(SceneObject*, float radius);
void IndexAuthored(Scene*, SceneObject*, uint32_t ordinal);
void ForgetScene(Scene*);
bool SessionClient();
bool SessionAttaching(SceneObject*);
bool SessionBoltReplica(SceneObject*);
bool SessionOpponents(SceneObject*,SceneObject*);
bool SessionBoltOpponent(SceneObject* projectile, SceneObject* target);
void SessionBoltCast(SceneObject*);
void SessionBoltReflected(SceneObject*);
void SessionBoltImpact(SceneObject*);
bool CanResumeProgram(const ProgramState*);
bool ControlledBody(SceneObject*);
bool AllowProgram(ProgramComponent*);
bool SilentPresentation();
bool PresentingUse();
SceneObject* InteractionOwner(SceneObject* source);
void AssignDrop(SceneObject* source, SceneObject* drop);
SceneObject* DropOwner(SceneObject* drop);
bool RequestTravel(GameViewController&,const std::string&,const std::string&);
// Presentation only. A blocked contact has value -1, a resisted hit 0.
void PresentImpact(MonsterEntityComponent&, int result);
void SessionRender();
void SessionButton(GameSceneController*, int, bool);
void SessionTick(GameViewController&, bool);
void SessionObject(SceneObject*, uint32_t kind, int value = 0);
bool StageTransition(GameViewController&, const char*, const char*);
GameSceneController* SessionGuestFor(GameSceneController* leader);
GameSceneController* StagedController();
void FinishTransition(GameViewController&, bool);
void ReleaseSessionScene(GameViewController*);
} }
#endif
