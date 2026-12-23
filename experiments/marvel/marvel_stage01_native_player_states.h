#ifndef MARVEL_STAGE01_NATIVE_PLAYER_STATES_H
#define MARVEL_STAGE01_NATIVE_PLAYER_STATES_H

#include "player.h"
#include "marvel_scene_participants.h"

/* Source Player.AddStates ordinals, not stock PLAYER_STATE_* enum.
 * Verified Game.exe Player.AddStates: 41 base states, WebUsingPlayer
 * appends 4, Spiderman appends 1. Actor2d.AddStates is empty. */
enum {
    MARVEL_NATIVE_SOURCE_WAIT_PLAYER_INFO=0,
    MARVEL_NATIVE_SOURCE_CUTSCENE=1,
    MARVEL_NATIVE_SOURCE_IDLE=5,
    MARVEL_NATIVE_SOURCE_WALK=6,
    MARVEL_NATIVE_SOURCE_SPRINT=7,
    MARVEL_NATIVE_SOURCE_JUMP=8,
    MARVEL_NATIVE_SOURCE_FALL=9,
    MARVEL_NATIVE_SOURCE_LAND=10,
    MARVEL_NATIVE_SOURCE_NOVA_STATE_COUNT=41,
    MARVEL_NATIVE_SOURCE_SPIDERMAN_STATE_COUNT=46,
    MARVEL_NATIVE_SOURCE_NOVA_BUFFER_COUNT=8,
    MARVEL_NATIVE_SOURCE_SPIDERMAN_BUFFER_COUNT=10
};

typedef struct MarvelStage01NativePlayerStateOps {
    void *ctx;
    /* Actual source member/room owner pins body and committed source
     * state through ordinary native phase visit. */
    bool (*owns_live_body)(void *, const Player *, const Scene *);
    bool (*read_authority)(void *, const Player *, bool *);
    bool (*read_player_info)(void *, const Player *, MarvelSceneIdentity *);
    bool (*read_editor)(void *, bool *);
    bool (*detect_original_cutscene_lock)(void *, Player *);
    /* Source RigidBody.Enabled operation (including source invalidation
     * and linked-child effects). Separate explicit invalidation pair is
     * also reached by source State0/1. */
    bool (*set_body_enabled)(void *, Player *, bool);
    bool (*invalidate_game_object)(void *, Player *);
    bool (*invalidate_rigid_body)(void *, Player *);
    bool (*play_original_idle)(void *, Player *); /* actual virtual IdleAnimName/PlayAnimation */
    bool (*set_force_network_sync)(void *, Player *, bool);
    bool (*request_source_state)(void *, Player *, uint8_t);
} MarvelStage01NativePlayerStateOps;

/* Verified Player.SelectStartState(false), source constructor/tick/
 * destructor of StateWaitForGameToLoad and StateCutscene. Only actual
 * source states 0 and 1; no stock state mapping or duplicate timer.
 * Missing reached source calls are failure, not fake no-op. */
bool marvel_stage01_native_select_start_state(Player *,Scene *,const MarvelStage01NativePlayerStateOps *);
bool marvel_stage01_native_player_wait_state(Player *,Scene *,const MarvelStage01NativePlayerStateOps *,int step,float dt);
bool marvel_stage01_native_player_cutscene_state(Player *,Scene *,const MarvelStage01NativePlayerStateOps *,int step,float dt);
/* Actual source virtual setter writes field, then if StateCutscene body
 * Enabled differs runs the same source body/explicit invalidations. */
bool marvel_stage01_native_cutscene_collisions(Player *,Scene *,const MarvelStage01NativePlayerStateOps *,bool);
#endif
