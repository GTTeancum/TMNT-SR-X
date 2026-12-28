#ifndef MARVEL_ORIGINAL_FSM_TICK_PHASES_H
#define MARVEL_ORIGINAL_FSM_TICK_PHASES_H
#include "marvel_original_fsm_state_requests.h"

/* Original logical source phase wrappers. No actual actor, state
 * activation, tick effects or render execution here. */
typedef struct MarvelOriginalFSMTickOps {
    void *ctx;
    const MarvelOriginalFSMStateOps *state;
    bool (*can_change_between_ticks)(void *,const MarvelOriginalFSMCall *,bool *);
    bool (*set_can_change_between_ticks)(void *,const MarvelOriginalFSMCall *,bool);
} MarvelOriginalFSMTickOps;
bool marvel_original_fsm_pre_tick(const MarvelOriginalFSMTickOps *,const MarvelOriginalFSMCall *);
bool marvel_original_fsm_tick(const MarvelOriginalFSMTickOps *,const MarvelOriginalFSMCall *,float);
bool marvel_original_fsm_post_tick(const MarvelOriginalFSMTickOps *,const MarvelOriginalFSMCall *,float);
/* Source phase3 request only; no renderer or output provider. */
bool marvel_original_fsm_render_phase(const MarvelOriginalFSMTickOps *,const MarvelOriginalFSMCall *);
#endif
