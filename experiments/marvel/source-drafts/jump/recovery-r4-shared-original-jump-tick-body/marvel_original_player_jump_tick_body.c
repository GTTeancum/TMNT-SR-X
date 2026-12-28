#include "marvel_original_player_jump_tick_body.h"
#define CALL(o,name,...) ((o)->name && (o)->name((o)->ctx,__VA_ARGS__))
static bool lookup(const MOOriginalJumpOps *o,MOJumpActor *a,MOJumpBody **b,MOJumpDisplacement **d)
{
    return CALL(o,body_component,a,b)&&*b&&CALL(o,displacement,*b,d)&&*d;
}
static bool same(const MOOriginalJumpOps *o,MOJumpActor *a,MOJumpBody *b,MOJumpDisplacement *d)
{
    MOJumpBody *b2;MOJumpDisplacement*d2;
    return lookup(o,a,&b2,&d2)&&b2==b&&d2==d;
}
#undef CALL
#define GET(owner,name,...) do {if (!(owner)->name || !(owner)->name(ctx,__VA_ARGS__)) return false;} while(0)
bool marvel_original_player_state_jump_tick_body(const MOOriginalJumpTickBodyOps *p,MOJumpActor *a,const MOJumpTickOccurrence *q)
{
    if(!p||!p->shared||!a||!q)return false;
    const MOOriginalJumpOps *o=p->shared;
    void *ctx=o->ctx;
    MOJumpBody*b;MOJumpDisplacement*d;MOJumpVec3 v;
    GET(p,owns_body_boundary,a,q);
    if(!lookup(o,a,&b,&d))return false;
    GET(o,read_speed,d,&v);
    if(v.z<0.0f){
        if(!same(o,a,b,d)||!same(o,a,b,d))return false;
        GET(o,read_acceleration,d,&v);
        float g;
        GET(p,gravity_acceleration_virtual,a,&g);
        v.z=g;
        GET(o,write_acceleration,d,v);
    }
    if(!same(o,a,b,d))return false;
    GET(o,read_speed,d,&v);
    MOJumpSettings*s;
    GET(o,game_settings,&s);
    if(!s)return false;
    float peak;
    GET(p,jump_peak_required_speed,s,&peak);
    if(v.z<peak){
        MOJumpAnimator*animator;
        GET(p,animator,a,&animator);
        if(!animator)return false;
        const char *current,*up_id,*apex_id;
        GET(p,current_animation_name,animator,&current);
        MOJumpAnimation*up,*apex;
        GET(o,jump_up_anim,a,&up);
        if(!up)return false;
        GET(o,animation_id,up,&up_id);
        bool equal;
        GET(p,string_equality,current,up_id,&equal);
        if(equal){
            GET(p,jump_apex_anim,a,&apex);
            if(!apex)return false;
            GET(o,animation_id,apex,&apex_id);
            GET(o,play_animation_virtual,a,apex_id,false,1.0f);
        }
    }
    return true;
}
#undef GET
