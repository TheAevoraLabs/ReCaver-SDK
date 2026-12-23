#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define CAVER_REPLAY_SERVICE_NAME "caver.replay"
enum CaverReplayStatusV1 { CAVER_REPLAY_IDLE=0,CAVER_REPLAY_RECORDING=1,CAVER_REPLAY_ERROR=2,CAVER_REPLAY_PLAYING=3,CAVER_REPLAY_PAUSED=4 };
typedef struct CaverReplayInfoV1 {
    uint32_t size,state;
    uint64_t frames,bytes,objects,position;
    double seconds;
    char error[256];
    char title[128];
    char firstScene[128],lastScene[128];
    uint32_t markerCount;
} CaverReplayInfoV1;
enum CaverReplayEventV1 {CAVER_REPLAY_EVENT_START=1,CAVER_REPLAY_EVENT_STOP,CAVER_REPLAY_EVENT_MARKER,CAVER_REPLAY_EVENT_PLAY,CAVER_REPLAY_EVENT_SEEK,CAVER_REPLAY_EVENT_PAUSE,CAVER_REPLAY_EVENT_CLOSE,CAVER_REPLAY_EVENT_FINISHED,CAVER_REPLAY_EVENT_ERROR,CAVER_REPLAY_EVENT_SPEED};
typedef struct CaverReplayMarkerV1 {uint32_t size;uint64_t frame;double seconds;char label[257];} CaverReplayMarkerV1;
typedef void (*CaverReplayCallbackV1)(void*,uint32_t,const CaverReplayInfoV1*);
typedef struct CaverReplayServiceV1 {
    uint32_t size,version;
    // Game thread only. Names are UTF-8. Strings are copied synchronously.
    // path must be a new .rtr file; the recorder never overwrites a take.
    int (*start)(const char* path,const char* title,const char* metadata);
    int (*stop)();
    int (*marker)(const char* label);
    int (*query)(CaverReplayInfoV1*);
    int (*inspect)(const char* path,CaverReplayInfoV1*);
    int (*play)(const char* path);
    int (*pause)(int paused);
    int (*seek)(uint64_t frame);
    int (*speed)(double multiplier);
    void (*close)();
    // Game-thread callbacks are synchronous, borrowed for the call only.
    // Unsubscribe before consumer unload; requery the service after reload.
    uint64_t (*subscribe)(CaverReplayCallbackV1,void*);
    int (*unsubscribe)(uint64_t);
    // Return required UTF-8 buffer bytes including terminator, or 0 on failure.
    uint32_t (*metadata)(const char* path,char* output,uint32_t capacity);
    int (*readMarker)(const char* path,uint32_t index,CaverReplayMarkerV1*);
} CaverReplayServiceV1;
#ifdef __cplusplus
}
#endif
