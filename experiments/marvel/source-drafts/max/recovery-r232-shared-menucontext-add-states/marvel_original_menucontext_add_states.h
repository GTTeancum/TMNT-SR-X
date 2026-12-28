#ifndef MARVEL_ORIGINAL_MENUCONTEXT_ADD_STATES_H
#define MARVEL_ORIGINAL_MENUCONTEXT_ADD_STATES_H
#include "marvel_original_fsm_state_requests.h"

/* Actual selected original AddStates override source identity, not
 * guessed from authored menu or active state. No state invocation. */
typedef enum MarvelOriginalMenuAddStatesMethod {
    MARVEL_MENU_ADD_STATES_MAIN_MENU=1840,
    MARVEL_MENU_ADD_STATES_MISSION_SELECT=1900,
    MARVEL_MENU_ADD_STATES_CHARACTER_SELECT=1633,
    MARVEL_MENU_ADD_STATES_MULTIPLAYER_DASH=1966,
    MARVEL_MENU_ADD_STATES_HERO_LAB=1810,
    MARVEL_MENU_ADD_STATES_PLAYER_HUD=2058
} MarvelOriginalMenuAddStatesMethod;
typedef struct MarvelOriginalMenuAddStatesOps {
    void *ctx;
    const MarvelOriginalFSMStateOps *fsm;
    /* Genuine source method and actual declaring class/receiver
     * qualification, Engine #13926 or one actual Game.exe override. */
    bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*fsm_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    /* Actual newobj State delegate bound to same original receiver and
     * exact nonvirtual ldftn target. No replacement state or execution. */
    bool (*new_state_delegate)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatedObjectCall *);
    bool (*fsm_add_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalFSMCall *);
} MarvelOriginalMenuAddStatesOps;
bool marvel_original_menu_context_add_states_base(const MarvelOriginalMenuAddStatesOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_menu_context_add_states_override(const MarvelOriginalMenuAddStatesOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuAddStatesMethod);
#endif
