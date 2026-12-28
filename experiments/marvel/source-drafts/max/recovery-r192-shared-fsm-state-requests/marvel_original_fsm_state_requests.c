#include "marvel_original_fsm_state_requests.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
static bool own(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,unsigned method)
{return o && c && c->fsm && c->source_visit && o->fields && CALL(o,owns_body,c,method);}
static bool states(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,MarvelOriginalAnimatorRef *out)
{*out=0;return CALL(o->fields,state_collection,c,out) && *out;}
static bool count(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,int32_t *out)
{
    MarvelOriginalAnimatorRef list;
    return states(o,c,&list) && CALL(o,state_count,c,list,out) && *out>=0;
}
bool marvel_original_fsm_add_state(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,MarvelOriginalAnimatorRef delegate)
{
    MarvelOriginalAnimatorRef list;
    /* Source Add accepts supplied delegate as-is, including nullable;
     * no inferred method/name, duplicate check or arbitrary index. */
    return own(o,c,9753) && states(o,c,&list) && CALL(o,add_state_delegate,c,list,delegate);
}
bool marvel_original_fsm_is_in_state(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,uint8_t state,bool *out)
{
    if (!out) return false;
    *out=false;uint8_t current;
    return own(o,c,9754) && CALL(o,current_state,c,&current) && ((*out=current==state),true);
}
bool marvel_original_fsm_has_state(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,bool *out)
{
    if (!out) return false;
    *out=false;uint8_t current;
    return own(o,c,9743) && CALL(o,current_state,c,&current) && ((*out=current!=255),true);
}
bool marvel_original_fsm_is_changing(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,bool *out)
{
    if (!out) return false;
    *out=false;uint8_t next;
    return own(o,c,9741) && CALL(o,next_state,c,&next) && ((*out=next!=255),true);
}
bool marvel_original_fsm_get_state_name(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,uint8_t state,MarvelOriginalAnimatorRef *out)
{
    if (!out) return false;
    *out=0;
    int32_t n;MarvelOriginalAnimatorRef list,delegate=0,method=0;
    if (!own(o,c,9756)) return false;
    if (state==255) return CALL(o,none_name_literal,c,out) && *out;
    if (!count(o,c,&n)) return false;
    if ((int32_t)state>=n) return CALL(o,invalid_name_literal,c,out) && *out;
    return states(o,c,&list) && CALL(o,state_delegate_at,c,list,state,&delegate) && delegate &&
        CALL(o,delegate_method,c,delegate,&method) && method && CALL(o,member_name,c,method,out);
}
bool marvel_original_fsm_get_current_state_name(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,MarvelOriginalAnimatorRef *out)
{
    if (!out) return false;
    *out=0;uint8_t state;
    return own(o,c,9744) && CALL(o,current_state,c,&state) && marvel_original_fsm_get_state_name(o,c,state,out);
}
bool marvel_original_fsm_get_next_state_name(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,MarvelOriginalAnimatorRef *out)
{
    if (!out) return false;
    *out=0;uint8_t state;
    return own(o,c,9745) && CALL(o,next_state,c,&state) && marvel_original_fsm_get_state_name(o,c,state,out);
}
bool marvel_original_fsm_get_previous_state_name(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,MarvelOriginalAnimatorRef *out)
{
    if (!out) return false;
    *out=0;uint8_t state;
    return own(o,c,9746) && CALL(o,previous_state,c,&state) && marvel_original_fsm_get_state_name(o,c,state,out);
}
static bool invoke_current(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,int32_t phase)
{
    MarvelOriginalAnimatorRef list,delegate=0;uint8_t state;
    return states(o,c,&list) && CALL(o,current_state,c,&state) &&
        CALL(o,state_delegate_at,c,list,state,&delegate) && delegate &&
        CALL(o,invoke_state_delegate,c,delegate,phase,0.f);
}
bool marvel_original_fsm_set_state(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,uint8_t state)
{
    if (!own(o,c,9757)) return false;
    const MarvelOriginalFSMConstructorOps *f=o->fields;
    int32_t n;
    if (!CALL(f,store_previous_state,c,255) || !CALL(f,store_current_state,c,state) || !count(o,c,&n)) return false;
    /* Byte can't be negative. Invalid requested still preserved in
     * current field, hasChanged=true, but no delegate invocation. */
    return ((int32_t)state>=n || invoke_current(o,c,0)) && CALL(f,store_has_changed,c,true);
}
bool marvel_original_fsm_change_state(const MarvelOriginalFSMStateOps *o,const MarvelOriginalFSMCall *c,uint8_t state)
{
    if (!own(o,c,9758)) return false;
    const MarvelOriginalFSMConstructorOps *f=o->fields;
    int32_t n;uint8_t old;
    if (!count(o,c,&n)) return false;
    if ((int32_t)state>=n) return true; /* genuine original invalid return */
    if (!CALL(f,store_next_state,c,state) || !CALL(o,current_state,c,&old) ||
        !CALL(o,current_state,c,&old) || !count(o,c,&n)) return false;
    /* Original current-state negative test can never be true for Byte;
     * its first read still occurs. Actual Exit delegate may mutate
     * current state; source re-reads after it for PreviousState. */
    if ((int32_t)old<n && !invoke_current(o,c,4)) return false;
    return CALL(o,current_state,c,&old) && CALL(f,store_previous_state,c,old) &&
        CALL(f,store_current_state,c,state) && invoke_current(o,c,0) &&
        CALL(f,store_has_changed,c,true) && CALL(f,store_next_state,c,255);
}
#undef CALL
