#ifndef MARVEL_ORIGINAL_FSM_STATE_REQUESTS_H
#define MARVEL_ORIGINAL_FSM_STATE_REQUESTS_H
#include "marvel_original_actor_fsm_constructor.h"

/* Generic actual original FSM byte fields and retained delegate list.
 * No selected Player/actor state or actual dispatch/activation in this
 * abstract source implementation; provider retains actual occurrences. */
typedef struct MarvelOriginalFSMStateOps {
    void *ctx;
    const MarvelOriginalFSMConstructorOps *fields; /* R191 actual slot setters/collection */
    bool (*owns_body)(void *,const MarvelOriginalFSMCall *,unsigned);
    bool (*current_state)(void *,const MarvelOriginalFSMCall *,uint8_t *);
    bool (*next_state)(void *,const MarvelOriginalFSMCall *,uint8_t *);
    bool (*previous_state)(void *,const MarvelOriginalFSMCall *,uint8_t *);
    bool (*state_count)(void *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef,int32_t *);
    bool (*add_state_delegate)(void *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef);
    bool (*state_delegate_at)(void *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef,uint8_t,MarvelOriginalAnimatorRef *);
    bool (*delegate_method)(void *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*member_name)(void *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*none_name_literal)(void *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef *);
    bool (*invalid_name_literal)(void *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef *);
    /* Actual source State delegate Invoke, original StateStep Int32 enum
     * and float dt. No simulated/forced transition or actor effects. */
    bool (*invoke_state_delegate)(void *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef,int32_t,float);
} MarvelOriginalFSMStateOps;
bool marvel_original_fsm_add_state(const MarvelOriginalFSMStateOps *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef);
bool marvel_original_fsm_is_in_state(const MarvelOriginalFSMStateOps *,const MarvelOriginalFSMCall *,uint8_t,bool *);
bool marvel_original_fsm_has_state(const MarvelOriginalFSMStateOps *,const MarvelOriginalFSMCall *,bool *);
bool marvel_original_fsm_is_changing(const MarvelOriginalFSMStateOps *,const MarvelOriginalFSMCall *,bool *);
bool marvel_original_fsm_get_state_name(const MarvelOriginalFSMStateOps *,const MarvelOriginalFSMCall *,uint8_t,MarvelOriginalAnimatorRef *);
bool marvel_original_fsm_get_current_state_name(const MarvelOriginalFSMStateOps *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef *);
bool marvel_original_fsm_get_next_state_name(const MarvelOriginalFSMStateOps *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef *);
bool marvel_original_fsm_get_previous_state_name(const MarvelOriginalFSMStateOps *,const MarvelOriginalFSMCall *,MarvelOriginalAnimatorRef *);
bool marvel_original_fsm_set_state(const MarvelOriginalFSMStateOps *,const MarvelOriginalFSMCall *,uint8_t);
bool marvel_original_fsm_change_state(const MarvelOriginalFSMStateOps *,const MarvelOriginalFSMCall *,uint8_t);
#endif
