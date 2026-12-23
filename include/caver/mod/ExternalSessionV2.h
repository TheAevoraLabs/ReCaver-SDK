#pragma once
#include <stdint.h>
#if defined(CAVER_MOD_SUPPORT) && !defined(CAVER_ORIGINAL)
#ifdef __cplusplus
extern "C" {
#endif

// All calls run on the simulation thread. Handles expire at scene commit.
// Actor 1 is the local hero, 2 the additional authority slot or partner visual.
enum ExternalCapabilities {
    REC_SLOTS = 1, REC_INPUT = 2, REC_REPLICAS = 4, REC_BARRIER = 8,
    REC_SNAPSHOT = 16, REC_FACTS = 32, REC_NO_CHEATS = 64, REC_NO_TEXTURE_UPLOAD = 128
};
enum ExternalRole { REC_AUTHORITY = 1, REC_CLIENT = 2 };
enum ExternalEventKind {
    REC_ACTIVATED = 1, REC_DESPAWNED, REC_DAMAGE, REC_COIN, REC_PREPARED, REC_COMMITTED, REC_TREASURE, REC_BROKEN, REC_IMPACT, REC_PERSONAL_COIN, REC_BOLT_HIT, REC_BOLT_CAST
};
typedef struct RecHandle { uint64_t epoch; uint32_t id, generation; } RecHandle;
typedef struct RecMotion {
    RecHandle actor, support;
    float x, y, vx, vy, jumpSeconds, stunSeconds;
    int32_t facing, hp, coins;
    uint32_t grounded, jumping, swinging;
} RecMotion;
enum RecKind { REC_MONSTER = 1, REC_BREAKABLE = 2, REC_DROP = 3, REC_BUSH = 4, REC_DOOR = 5, REC_PRESSURE = 6, REC_PASSIVE = 7, REC_ELEVATOR = 8, REC_INTERACTIVE = 9, REC_BOLT = 10, REC_BOMB = 11, REC_GRASP = 12, REC_ROOM = 13, REC_MOVABLE = 14 };
typedef struct RecObject {
    RecMotion motion;
    uint32_t kind;
    char library[64], name[64];
} RecObject;
typedef struct RecEvent {
    RecHandle actor;
    uint32_t kind;
    int32_t value;
} RecEvent;
typedef struct ExternalSessionV2 {
    uint32_t size, version;
    uint64_t capabilityFlags;
    void* context;
    uint32_t role;
    void (*tick)(void*, uint64_t epoch, uint64_t tick, uint32_t held, uint32_t pressed, uint32_t post);
    void (*event)(void*, const RecEvent*);
} ExternalSessionV2;

#if defined(_WIN32)
#define REC_V2_API __declspec(dllexport)
#else
#define REC_V2_API __attribute__((visibility("default")))
#endif
REC_V2_API uint64_t recaver_session_install(const ExternalSessionV2*);
REC_V2_API void recaver_session_remove(uint64_t token);
REC_V2_API int recaver_request_headless_stop(uint64_t token);
REC_V2_API int recaver_read_actor(RecHandle, RecMotion*);
REC_V2_API int recaver_learn_skill(RecHandle, const char* skill);
// Remaining native controller lock in seconds, negative for an unavailable actor.
REC_V2_API float recaver_action_cooldown(RecHandle);
REC_V2_API int recaver_cast_skill(RecHandle, const char* skill);
REC_V2_API int recaver_equip(RecHandle, const char* item);
REC_V2_API int recaver_spawn(uint64_t epoch, const char* library, const char* name,
                             float x, float y, const char* fixedDrop);
// Zero means temporarily unavailable. Only REC_DESPAWNED retires an ID.
// The native chest flag is distinct from presentation and item grants.
// Read returns the location of a committed authored treasure. Apply only
// latches the matching level flag on a client, without running a script.
REC_V2_API int recaver_treasure(RecHandle, RecMotion* location, int apply);
REC_V2_API int recaver_tracked(RecHandle);
REC_V2_API int recaver_object(RecHandle, RecObject*);
// Optional native body adapter. Authority samples, clients reconcile by handle.
typedef struct RecBody {
    float depth, rotation, scale, angularVelocity;
    int32_t direction;
} RecBody;
// Synchronous simulation-thread calls. The caller owns all buffers.
// A revision is scoped to one attached actor and command stream.
enum RecTaskKind { REC_TASK_LOCOMOTION=1, REC_TASK_BREAK, REC_TASK_CUT, REC_TASK_DOOR, REC_TASK_TRAVEL, REC_TASK_HEALTH, REC_TASK_IMPACT, REC_TASK_INTERACTION, REC_TASK_FLIGHT, REC_TASK_DETONATE, REC_TASK_RELEASE_BOLT,
    REC_TASK_BOMB, REC_TASK_GRASP, REC_TASK_CARRY };
REC_V2_API int recaver_dimension(uint64_t epoch, int desired);
typedef struct RecTask {
    uint32_t size, version;
    RecHandle actor;
    uint64_t revision;
    uint32_t kind;
    int32_t direction, facing;
    uint32_t effects;
} RecTask;
typedef struct RecGrip {
    RecHandle target;
    float x,y;
} RecGrip;
typedef struct RecGraspTask { RecTask task; RecGrip grip; uint32_t localMember; } RecGraspTask;
REC_V2_API int recaver_grip(RecHandle hook,RecGrip*);
typedef struct RecTemplateInfo {
    char library[64], key[64];
    uint32_t componentCount, adapter;
} RecTemplateInfo;
// Adapter discovery and policy are separate. The delegate is immutable during
// scene load, may run on a loading thread, and expires with the install token.
typedef int (*RecOwnsTemplate)(void*, const char*, const char*, uint32_t adapter);
// Classify local activation programs during authority registration. The
// source buffer is borrowed for the call and must remain local.
enum RecProgramRequirement { REC_REQUIRE_TARGET = 1, REC_PRESENT_ONCE = 2, REC_PRESENT_INIT = 4 };
typedef uint32_t (*RecProgramRequirements)(void*, const char* source, uint32_t length);
REC_V2_API int recaver_bind_requirements(uint64_t token, RecProgramRequirements);
REC_V2_API int recaver_bind_policy(uint64_t token, RecOwnsTemplate);
typedef struct RecSample {
    uint32_t size, version;
    uint32_t operation;
    int32_t value, facing;
    float x, y, vx, vy;
    uint32_t components;
} RecSample;
// Inspect the actual native component on either side, never the network cache.
REC_V2_API int recaver_sample(RecHandle, RecSample*);
REC_V2_API int recaver_describe(RecHandle, RecTemplateInfo*);
REC_V2_API int recaver_component_name(RecHandle, uint32_t index, char* output, uint32_t capacity);
REC_V2_API int recaver_task(const RecTask*);
REC_V2_API int recaver_body(RecHandle, RecBody*);
REC_V2_API int recaver_apply_body(const RecObject*, const RecBody*);
REC_V2_API int recaver_release_body(RecHandle, int destroyed, int broken);
REC_V2_API int recaver_visual(const RecObject*, int visible);
// Authority only. Slot n is active when bit n-1 is set. Omitted slots retain
// their native controllers and attachments for a subsequent admission.
REC_V2_API int recaver_set_participants(uint64_t epoch, uint32_t mask);
REC_V2_API int recaver_input(RecHandle, uint32_t held, uint32_t pressed);
REC_V2_API int recaver_restore_actor(const RecMotion*);
// Profile arrays are caller-owned. Query count with rows == NULL, then read
// on the same simulation tick. Application is restricted to the local client.
enum RecProperty {
    REC_ITEM = 1, REC_SKILL, REC_SELECTED, REC_WEAPON_CHARM, REC_ARMOR_CHARM,
    REC_SKILL_CHARM, REC_WEAPON, REC_ARMOR, REC_MANA, REC_XP, REC_LEVEL,
    REC_HEALTH_STAT, REC_ATTACK_STAT, REC_MAGIC_STAT
};
typedef struct RecPropertyRow { uint32_t kind; int32_t value; char key[64]; } RecPropertyRow;
REC_V2_API int recaver_profile(RecHandle, RecPropertyRow* rows, uint32_t count, int apply);
// Trusted workers only. Imports require a parked slot. A null output queries the size.
typedef struct RecVitals { int32_t maxHealth, maxMana; } RecVitals;
REC_V2_API int recaver_export_character(RecHandle, void*, uint32_t, RecVitals*);
REC_V2_API int recaver_import_character(RecHandle, const void*, uint32_t, RecVitals);
// Read the active selector contact or apply an owner discovery to the native map.
REC_V2_API int recaver_selector_contact(RecHandle);
REC_V2_API int recaver_record_portal(RecHandle,const char* level);
REC_V2_API int recaver_can_fast_travel(RecHandle,const char* destination);
REC_V2_API int recaver_move_to_marker(RecHandle,const char* marker);
REC_V2_API int recaver_actor_depth(RecHandle,float* depth);
REC_V2_API int recaver_place_participant(RecHandle,const char* marker);
// Restoration requires all participants parked. Snapshot reads run on the game thread.
typedef struct RecSavedBody {
    float x,y,z,vx,vy,rotation,spin,originX,originY,targetX,targetY,timerA,timerB;
    int32_t phase;
} RecSavedBody;
REC_V2_API int recaver_saved_body(RecHandle,uint32_t kind,RecSavedBody*,int restore);
REC_V2_API int recaver_level_state(uint64_t epoch,void* data,uint32_t size,int restore);
REC_V2_API int recaver_restore_authored(RecHandle,uint32_t kind,int value,int removed);
REC_V2_API int recaver_nametag(RecHandle, const char* name);
REC_V2_API int recaver_visual_armor(RecHandle,const char* item);
typedef struct RecQuest {char key[128]; uint32_t completed;} RecQuest;
REC_V2_API int recaver_quests(uint64_t epoch,RecQuest* rows,uint32_t size,int apply);
REC_V2_API int recaver_visual_weapon(RecHandle, const char* item);
// Match the actual swing outlet on the authority, never a bone pose.
REC_V2_API int recaver_swing_index(RecHandle);
REC_V2_API int recaver_present(RecHandle, uint32_t swingIndex);
REC_V2_API int recaver_replica(const RecMotion*, int visible);
// Queries are scoped to the actor's actual authority contact.
REC_V2_API int recaver_actor_portal(RecHandle, char* level, char* marker, uint32_t capacity, int* tap);
REC_V2_API int recaver_take_travel(uint64_t epoch, char* level, char* marker, uint32_t capacity);
REC_V2_API int recaver_portal(uint64_t epoch, char* level, char* marker, uint32_t capacity);
REC_V2_API int recaver_prepare(uint64_t epoch, const char* level, const char* marker);
REC_V2_API int recaver_baseline(RecMotion* motion, int apply);
REC_V2_API int recaver_finish(uint64_t epoch, int commit);
REC_V2_API int recaver_scene_name(char* name, uint32_t capacity);
REC_V2_API void recaver_party_status(const char* text);
#undef REC_V2_API
#ifdef __cplusplus
}
#endif
#endif
