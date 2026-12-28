#ifndef MARVEL_ORIGINAL_COLLISION_MANAGER_RESET_H
#define MARVEL_ORIGINAL_COLLISION_MANAGER_RESET_H
#include "marvel_original_scene_get_player.h"
typedef enum MarvelOriginalCollisionActorCacheField {
    MARVEL_ORIGINAL_COLLISION_ATTACKER_CACHE_1FC2,
    MARVEL_ORIGINAL_COLLISION_DEFENDER_CACHE_1FC3,
    MARVEL_ORIGINAL_COLLISION_ENEMY_CACHE_1FC4,
    MARVEL_ORIGINAL_COLLISION_FRIENDLY_CACHE_1FC5
} MarvelOriginalCollisionActorCacheField;
typedef struct MarvelOriginalCollisionResetOps {
    void *ctx;
    bool (*owns_manager)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_active_rigid_bodies_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    /* Actual ListOfUnique<RigidBody>.Clear, same implementation for
     * active and collision-type values. Does not clear dictionary. */
    bool (*clear_rigid_body_list)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_collision_type_cache_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_values)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_actor_cache_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCollisionActorCacheField,MarvelOriginalRepresentativeRef *);
    /* Distinct original ListOfUnique<GameObject2d>.Clear receiver. */
    bool (*clear_actor_list)(void *,MarvelOriginalRepresentativeRef);
    bool (*set_collision_peak_time)(void *,MarvelOriginalRepresentativeRef,double);
    bool (*write_total_collision_time_field)(void *,MarvelOriginalRepresentativeRef,double);
    bool (*write_total_collision_count_field)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_editor_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
    /* Actual nonvirtual source bodies #13559 and #13540 remain genuine
     * provider dependencies. No physics/cache simulation here. */
    bool (*update_bodies_cache)(void *,MarvelOriginalRepresentativeRef);
    bool (*test_body_collisions)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalCollisionResetOps;
#define MCRS_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_manager(o->ctx,manager))
#define MCRS_VALID(r) marvel_original_representative_valid(r)
/* Original #13534 Reset. Source retained cache ownership only; not
 * a reallocation or clearing all mutable fields by convenience. */
static inline MarvelOriginalRepresentativeResult marvel_original_collision_manager_reset(
    MarvelOriginalRepresentativeRef manager,const MarvelOriginalCollisionResetOps *o)
{
    if(!o||!o->owns_manager||!MCRS_VALID(manager)||!o->owns_manager(o->ctx,manager))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},dictionary={0},values={0},en={0},context={0};
    if(!MCRS_CALL(get_active_rigid_bodies_field,manager,&list)||!MCRS_VALID(list)||!MCRS_CALL(clear_rigid_body_list,list)||
       !MCRS_CALL(get_collision_type_cache_field,manager,&dictionary)||!MCRS_VALID(dictionary)||
       !MCRS_CALL(get_values,dictionary,&values)||!MCRS_VALID(values)||
       !MCRS_CALL(get_enumerator,values,&en)||!MCRS_VALID(en))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool complete=false,more;
    for(;;){
        if(!MCRS_CALL(move_next,en,&more))break;
        if(!more){complete=true;break;}
        if(!MCRS_CALL(get_current,en,&list)||!MCRS_VALID(list)||!MCRS_CALL(clear_rigid_body_list,list))break;
    }
    bool disposed=MCRS_CALL(dispose,en);
    if(!complete||!disposed)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(int k=0;k<4;++k){
        if(!MCRS_CALL(get_actor_cache_field,manager,(MarvelOriginalCollisionActorCacheField)k,&list)||
           !MCRS_VALID(list)||!MCRS_CALL(clear_actor_list,list))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    bool editor;
    if(!MCRS_CALL(set_collision_peak_time,manager,0.0)||!MCRS_CALL(write_total_collision_time_field,manager,0.0)||
       !MCRS_CALL(write_total_collision_count_field,manager,0)||!MCRS_CALL(get_context_manager,&context)||
       !MCRS_VALID(context)||!MCRS_CALL(get_editor_mode,context,&editor))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!editor&&(!MCRS_CALL(update_bodies_cache,manager)||!MCRS_CALL(test_body_collisions,manager)))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MCRS_CALL
#undef MCRS_VALID
#endif
