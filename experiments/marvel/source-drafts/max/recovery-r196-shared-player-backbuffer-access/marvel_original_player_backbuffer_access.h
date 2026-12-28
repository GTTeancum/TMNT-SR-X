#ifndef MARVEL_ORIGINAL_PLAYER_BACKBUFFER_ACCESS_H
#define MARVEL_ORIGINAL_PLAYER_BACKBUFFER_ACCESS_H
#include "marvel_original_player_jump_ctor.h"

/* Shared original Player retained action-array access. Reuse Jump R1
 * actual MOOriginalClearOps and its base/Web ClearBackBuffer bodies.
 * No controller query, actual actor, input simulation or activation. */
typedef struct MarvelOriginalPlayerBackBufferOps {
    void *ctx;
    const MOOriginalClearOps *clear;
    bool (*owns_method)(void *,MOJumpActor *,unsigned);
    /* Actual original array slot. For Increment, same retained array
     * and index represent original byref element address. */
    bool (*read_float_cell)(void *,MOActionBuffer *,int32_t,float *);
    bool (*resolve_count_method)(void *,MOJumpActor *,unsigned *);
    bool (*resolve_clear_method)(void *,MOJumpActor *,MOClearMethod *);
} MarvelOriginalPlayerBackBufferOps;
bool marvel_original_player_action_back_buffer_count(const MarvelOriginalPlayerBackBufferOps *,MOJumpActor *,int32_t *);
bool marvel_original_web_action_back_buffer_count(const MarvelOriginalPlayerBackBufferOps *,MOJumpActor *,int32_t *);
bool marvel_original_player_resolved_action_back_buffer_count(const MarvelOriginalPlayerBackBufferOps *,MOJumpActor *,int32_t *);
bool marvel_original_player_is_back_buffer_active(const MarvelOriginalPlayerBackBufferOps *,MOJumpActor *,int32_t,bool,bool *);
bool marvel_original_player_get_back_buffer(const MarvelOriginalPlayerBackBufferOps *,MOJumpActor *,int32_t,float *);
bool marvel_original_player_set_back_buffer(const MarvelOriginalPlayerBackBufferOps *,MOJumpActor *,int32_t,float);
bool marvel_original_player_increment_back_buffer(const MarvelOriginalPlayerBackBufferOps *,MOJumpActor *,int32_t,float);
bool marvel_original_player_clear_menu_pause_back_buffer(const MarvelOriginalPlayerBackBufferOps *,MOJumpActor *);
#endif
