#include "marvel_original_player_backbuffer_access.h"
#include <stddef.h>
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool own(const MarvelOriginalPlayerBackBufferOps *o,MOJumpActor *a,unsigned method)
{return o && a && CALL(o,owns_method,a,method);}
static bool array(const MarvelOriginalPlayerBackBufferOps *o,MOJumpActor *a,MOActionBuffer **out)
{
    *out=NULL;
    return o->clear && CALL(o->clear,action_back_buffers,a,out) && *out;
}
static bool count_body(const MarvelOriginalPlayerBackBufferOps *o,MOJumpActor *a,unsigned method,int32_t n,int32_t *out)
{
    if (!out) return false;
    *out=0;
    return own(o,a,method) && ((*out=n),true);
}
bool marvel_original_player_action_back_buffer_count(const MarvelOriginalPlayerBackBufferOps *o,MOJumpActor *a,int32_t *out)
{return count_body(o,a,9409,8,out);}
bool marvel_original_web_action_back_buffer_count(const MarvelOriginalPlayerBackBufferOps *o,MOJumpActor *a,int32_t *out)
{return count_body(o,a,9830,10,out);}
bool marvel_original_player_resolved_action_back_buffer_count(const MarvelOriginalPlayerBackBufferOps *o,MOJumpActor *a,int32_t *out)
{
    if (!out) return false;
    *out=0;
    unsigned method;
    if (!o || !a || !CALL(o,resolve_count_method,a,&method)) return false;
    if (method==9409) return marvel_original_player_action_back_buffer_count(o,a,out);
    if (method==9830) return marvel_original_web_action_back_buffer_count(o,a,out);
    return false;
}
bool marvel_original_player_is_back_buffer_active(const MarvelOriginalPlayerBackBufferOps *o,MOJumpActor *a,int32_t action,bool clear,bool *out)
{
    if (!out) return false;
    *out=false;
    MOActionBuffer *b;float v;
    if (!own(o,a,9648) || !array(o,a,&b) || !CALL(o,read_float_cell,b,action,&v)) return false;
    if (!(v>0.f)) return true; /* original ble.un includes unordered */
    /* Original direct slot write, not virtual ClearBackBuffer. Fresh
     * array getter only on positive + requested consume path; retained
     * actual array identity must remain the same through this field-only
     * source occurrence. */
    if (clear) {
        MOActionBuffer *again;
        if (!array(o,a,&again) || again!=b || !CALL(o->clear,write_float_cell,again,action,0.f)) return false;
    }
    *out=true;
    return true;
}
bool marvel_original_player_get_back_buffer(const MarvelOriginalPlayerBackBufferOps *o,MOJumpActor *a,int32_t action,float *out)
{
    if (!out) return false;
    *out=0.f;
    MOActionBuffer *b;
    return own(o,a,9650) && array(o,a,&b) && CALL(o,read_float_cell,b,action,out);
}
bool marvel_original_player_set_back_buffer(const MarvelOriginalPlayerBackBufferOps *o,MOJumpActor *a,int32_t action,float value)
{
    MOActionBuffer *b;
    return own(o,a,9651) && array(o,a,&b) && CALL(o->clear,write_float_cell,b,action,value);
}
bool marvel_original_player_increment_back_buffer(const MarvelOriginalPlayerBackBufferOps *o,MOJumpActor *a,int32_t action,float value)
{
    MOActionBuffer *b;float old;
    /* Original ldelema/dup/ldind.r4/add/stind.r4: same retained array
     * element, one field getter, no fresh array or clamp. */
    return own(o,a,9652) && array(o,a,&b) && CALL(o,read_float_cell,b,action,&old) &&
        CALL(o->clear,write_float_cell,b,action,old+value);
}
bool marvel_original_player_clear_menu_pause_back_buffer(const MarvelOriginalPlayerBackBufferOps *o,MOJumpActor *a)
{
    MOClearMethod method;
    if (!own(o,a,9632) || !o->clear || !CALL(o,resolve_clear_method,a,&method)) return false;
    /* Actual original virtual ClearBackBuffer(ActionBackBuffers.MenuPause=6)
     * via canonical Jump R1 base or Web source body; no method default. */
    if (method==MO_CLEAR_PLAYER_BASE) return marvel_original_player_clear_back_buffer(o->clear,a,6);
    if (method==MO_CLEAR_WEB_OVERRIDE) return marvel_original_web_clear_back_buffer(o->clear,a,6);
    return false;
}
#undef CALL
