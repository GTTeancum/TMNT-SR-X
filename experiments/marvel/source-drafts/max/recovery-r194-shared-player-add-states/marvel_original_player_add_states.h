#ifndef MARVEL_ORIGINAL_PLAYER_ADD_STATES_H
#define MARVEL_ORIGINAL_PLAYER_ADD_STATES_H
#include "marvel_original_fsm_state_requests.h"

/* Original reusable Player.AddStates source registration, not a per-hero
 * diagnostic table or selected actor. Actual source body proof and
 * genuine class-resolved method/delegate creation providers required. */
typedef struct MarvelOriginalPlayerAddStatesOps {
    void *ctx;
    const MarvelOriginalFSMStateOps *fsm;
    bool (*owns_body)(void *,const MarvelOriginalGameObjectCall *,unsigned);
    bool (*fsm_field)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*fsm_visit)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalFSMCall *);
    /* Original ldvirtftn actual method resolution on same Player class;
     * no inherited default or guessed hero-name dispatch. */
    bool (*resolve_virtual_state_method)(void *,const MarvelOriginalGameObjectCall *,unsigned,unsigned *);
    /* Actual newobj original State delegate, target same retained
     * Player, source method and actual resolved method. */
    bool (*new_state_delegate)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,unsigned,unsigned,MarvelOriginalAnimatorRef *);
} MarvelOriginalPlayerAddStatesOps;
bool marvel_original_actor2d_add_states(const MarvelOriginalPlayerAddStatesOps *,const MarvelOriginalGameObjectCall *);
bool marvel_original_player_add_states(const MarvelOriginalPlayerAddStatesOps *,const MarvelOriginalGameObjectCall *);
#endif
