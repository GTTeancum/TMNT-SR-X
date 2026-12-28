#include "marvel_original_player_constructor_fields_tail.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
bool marvel_original_character_replication_ctor(const MarvelOriginalPlayerReplicationCtorOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatorRef array=0;
    return o && a && a->object && a->source_visit && CALL(o,owns_ctor,a,5580) &&
        CALL(o,new_bool_array,a,2,&array) && array &&
        CALL(o,store_replicate_homing_data,a,array) && CALL(o,object_ctor,a);
}
bool marvel_original_player_replication_ctor(const MarvelOriginalPlayerReplicationCtorOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    return o && a && a->object && a->source_visit && CALL(o,owns_ctor,a,9822) &&
        marvel_original_character_replication_ctor(o,a);
}
static bool fresh(const MarvelOriginalPlayerCtorFieldsTailOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalPlayerCtorTailField f,MarvelOriginalAnimatorRef r,const MarvelOriginalAnimatorRef *seen,unsigned n)
{
    if (!r || r==a->object || n>=9) return false;
    for(unsigned i=0;i<n;++i)if(seen[i]==r)return false;
    return CALL(o,owns_new_child,a,f,r);
}
static bool store(const MarvelOriginalPlayerCtorFieldsTailOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalPlayerCtorTailField f,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef *seen,unsigned *n)
{
    if (!fresh(o,a,f,r,seen,*n) || !CALL(o,store_ref,a,f,r)) return false;
    seen[(*n)++]=r;return true;
}
static bool pulse(const MarvelOriginalPlayerCtorFieldsTailOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalPlayerCtorTailField f,MarvelOriginalPlayerCtorColor tint,float duration,int32_t steps,MarvelOriginalAnimatorRef seen[9],unsigned *n)
{
    MarvelOriginalPlayerFlashColor c;
    MarvelOriginalAnimatorRef r=0;
    return CALL(o,color,a,tint,&c) && CALL(o,with_alpha,a,c,.5f,&c) &&
        CALL(o,create_pulse,a,0,c,duration,.016f,duration,.016f,steps,&r) &&
        store(o,a,f,r,seen,n);
}
bool marvel_original_player_constructor_fields_tail(const MarvelOriginalPlayerCtorFieldsTailOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    if (!o || !a || !a->object || !a->source_visit || !CALL(o,owns_method,a,9581) || !CALL(o,completed_prefix,a)) return false;
    MarvelOriginalPlayerFlashColor start,end;
    MarvelOriginalAnimatorRef seen[9]={0},r=0;
    unsigned n=0;
    MarvelOriginalAnimatorCall hud={0};
    MarvelOriginalAnimatedObjectCall replication={0};
    if (!CALL(o,color,a,MARVEL_CTOR_WHITE,&start) || !CALL(o,with_alpha,a,start,.9f,&start) ||
        !CALL(o,color,a,MARVEL_CTOR_TRANSPARENT,&end) ||
        !CALL(o,create_lerp,a,0,start,end,0.f,.2f,0.f,&r) ||
        !store(o,a,MARVEL_CTOR_SPECIAL_PRESS_FLASH,r,seen,&n) ||
        !pulse(o,a,MARVEL_CTOR_SPECIAL_TEAM_READY_FLASH,MARVEL_CTOR_MEDIUM_PURPLE,.03f,5,seen,&n) ||
        !pulse(o,a,MARVEL_CTOR_SPECIAL_SOLO_ACTIVATED_FLASH,MARVEL_CTOR_MAGENTA,.016f,3,seen,&n) ||
        !pulse(o,a,MARVEL_CTOR_SPECIAL_TEAM_ACTIVATED_FLASH,MARVEL_CTOR_LIME_GREEN,.016f,3,seen,&n) ||
        !CALL(o,reserve_hud_animator,a,&hud) || !hud.source_visit ||
        !fresh(o,a,MARVEL_CTOR_SPECIAL_HUD_ANIMATOR,hud.animator,seen,n) ||
        !marvel_original_animator_ctor(o->animator,&hud) || !CALL(o,store_ref,a,MARVEL_CTOR_SPECIAL_HUD_ANIMATOR,hud.animator)) return false;
    seen[n++]=hud.animator;
    if (!CALL(o,store_can_interrupt_special_after_hit,a,true)) return false;
    for(unsigned i=MARVEL_CTOR_PASSIVE_START_SOUND;i<=MARVEL_CTOR_PASSIVE_EXPIRED_SOUND;++i){
        const MarvelOriginalPlayerCtorTailField f=(MarvelOriginalPlayerCtorTailField)i;
        if (!CALL(o,new_sound_id,a,f,&r) || !store(o,a,f,r,seen,&n)) return false;
    }
    if (!CALL(o,color,a,MARVEL_CTOR_TRANSPARENT,&end) || !CALL(o,store_custom_flash_color,a,end) ||
        !CALL(o,reserve_replication,a,&replication) || !replication.source_visit || replication.source_visit==hud.source_visit ||
        !fresh(o,a,MARVEL_CTOR_PLAYER_REPLICATION,replication.object,seen,n) ||
        !marvel_original_player_replication_ctor(o->replication,&replication) ||
        !CALL(o,store_ref,a,MARVEL_CTOR_PLAYER_REPLICATION,replication.object)) return false;
    return true;
}
#undef CALL
