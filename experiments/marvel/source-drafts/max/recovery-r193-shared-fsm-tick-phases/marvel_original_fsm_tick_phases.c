#include "marvel_original_fsm_tick_phases.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
static bool own(const MarvelOriginalFSMTickOps *o,const MarvelOriginalFSMCall *c,unsigned method)
{
    return o && c && c->fsm && c->source_visit && o->state && o->state->fields &&
        CALL(o->state,owns_body,c,method);
}
bool marvel_original_fsm_pre_tick(const MarvelOriginalFSMTickOps *o,const MarvelOriginalFSMCall *c)
{
    bool can_change;
    return own(o,c,9749) && CALL(o,can_change_between_ticks,c,&can_change) &&
        (can_change || CALL(o->state->fields,store_has_changed,c,false));
}
/* Original methods test actual current byte against 255, then fresh
 * actual list getter and current byte, original indexed delegate.
 * No state count check or invented fallback. */
static bool logical_phase(const MarvelOriginalFSMTickOps *o,const MarvelOriginalFSMCall *c,int32_t phase,float dt)
{
    const MarvelOriginalFSMStateOps *s=o->state;
    uint8_t current;
    MarvelOriginalAnimatorRef list=0,delegate=0;
    if (!CALL(s,current_state,c,&current)) return false;
    if (current==255) return true;
    return CALL(s->fields,state_collection,c,&list) && list &&
        CALL(s,current_state,c,&current) && CALL(s,state_delegate_at,c,list,current,&delegate) && delegate &&
        CALL(s,invoke_state_delegate,c,delegate,phase,dt);
}
bool marvel_original_fsm_tick(const MarvelOriginalFSMTickOps *o,const MarvelOriginalFSMCall *c,float dt)
{return own(o,c,9750) && logical_phase(o,c,1,dt);}
bool marvel_original_fsm_post_tick(const MarvelOriginalFSMTickOps *o,const MarvelOriginalFSMCall *c,float dt)
{
    bool can_change;
    return own(o,c,9751) && logical_phase(o,c,2,dt) &&
        CALL(o,can_change_between_ticks,c,&can_change) &&
        (!can_change || CALL(o,set_can_change_between_ticks,c,false));
}
bool marvel_original_fsm_render_phase(const MarvelOriginalFSMTickOps *o,const MarvelOriginalFSMCall *c)
{return own(o,c,9752) && logical_phase(o,c,3,0.f);}
#undef CALL
