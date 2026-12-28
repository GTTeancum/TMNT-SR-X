#include "marvel_original_player_constructor_prefix.h"
#include <float.h>
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool fresh(MarvelOriginalAnimatorRef *seen,unsigned n,MarvelOriginalAnimatorRef ref)
{
    if (!ref) return false;
    for(unsigned i=0;i<n;++i)if(seen[i]==ref)return false;
    return true;
}
static bool publish(const MarvelOriginalPlayerCtorPrefixOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalPlayerCtorRefField f,MarvelOriginalAnimatorRef ref,MarvelOriginalAnimatorRef seen[12],unsigned *n)
{
    if (*n>=12 || !fresh(seen,*n,ref) || !CALL(o,store_ref_field,a,f,ref)) return false;
    seen[(*n)++]=ref;
    return true;
}
static bool animator(const MarvelOriginalPlayerCtorPrefixOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalPlayerCtorRefField f,unsigned offset,MarvelOriginalAnimatorRef seen[12],unsigned *n,uint64_t visits[3],unsigned index)
{
    MarvelOriginalAnimatorCall c={0};
    if (!CALL(o,reserve_animator,a,f,offset,&c) || !c.source_visit || !fresh(seen,*n,c.animator)) return false;
    for(unsigned i=0;i<index;++i) if(visits[i]==c.source_visit)return false;
    if (!marvel_original_animator_ctor(o->animator,&c) || !publish(o,a,f,c.animator,seen,n)) return false;
    visits[index]=c.source_visit;return true;
}
static bool list(const MarvelOriginalPlayerCtorPrefixOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalPlayerCtorRefField f,bool capacity,MarvelOriginalAnimatorRef seen[12],unsigned *n)
{
    int32_t count=0;MarvelOriginalAnimatorRef settings=0,r=0;
    if (capacity && (!CALL(o,engine_settings,a,&settings) || !settings || !CALL(o,max_players,a,settings,&count))) return false;
    return CALL(o,new_typed_list,a,f,capacity,count,&r) && publish(o,a,f,r,seen,n);
}
bool marvel_original_player_constructor_prefix(const MarvelOriginalPlayerCtorPrefixOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    if (!o || !a || !a->object || !a->source_visit || !CALL(o,owns_method,a,9581)) return false;
    MarvelOriginalAnimatorRef seen[12]={0},r=0,literal=0;unsigned n=0;uint64_t visits[3]={0};
    return CALL(o,reserve_sprint,a,&r) && fresh(seen,n,r) && CALL(o,sprint_object_ctor,a,r) &&
        publish(o,a,MARVEL_CTOR_SPRINT,r,seen,&n) &&
        CALL(o,store_zero_field,a,MARVEL_CTOR_INITIAL_INPUT_DIR) &&
        CALL(o,store_cutscene_collisions_enabled,a,true) && CALL(o,store_next_state,a,5) &&
        CALL(o,store_last_show_player_id_time,a,FLT_MAX) && CALL(o,store_state_before_deactivated,a,255) &&
        CALL(o,new_trail,a,5,0.03333333507180214f,1,&r) &&
        publish(o,a,MARVEL_CTOR_HERO_SWAP_TRAIL,r,seen,&n) &&
        CALL(o,store_zero_field,a,MARVEL_CTOR_ROOM_EXIT_TARGET) &&
        animator(o,a,MARVEL_CTOR_SPAWN_ID_ANIMATOR,0x58,seen,&n,visits,0) &&
        animator(o,a,MARVEL_CTOR_SWAP_IN_FX,0x63,seen,&n,visits,1) &&
        animator(o,a,MARVEL_CTOR_SWAP_OUT_FX,0x6e,seen,&n,visits,2) &&
        CALL(o,store_zero_field,a,MARVEL_CTOR_SWAP_FX_OFFSET) && CALL(o,store_zero_field,a,MARVEL_CTOR_CLIMB_OUT_POS) &&
        list(o,a,MARVEL_CTOR_GROUND_IMPACT_TARGETS,false,seen,&n) &&
        list(o,a,MARVEL_CTOR_TEAM_WAITING_IDS,true,seen,&n) && list(o,a,MARVEL_CTOR_TEAM_ACTIVATED_IDS,true,seen,&n) &&
        CALL(o,player_jump_literal,a,&literal) && literal &&
        CALL(o,new_double_tap_track_action,a,literal,&r) && publish(o,a,MARVEL_CTOR_FLY_DOUBLE_TAP,r,seen,&n) &&
        list(o,a,MARVEL_CTOR_ATTACKS,false,seen,&n) && list(o,a,MARVEL_CTOR_POWER_ATTACKS,false,seen,&n) &&
        list(o,a,MARVEL_CTOR_PARRY_ATTACKS,false,seen,&n);
}
#undef CALL
