#ifndef MARVEL_ORIGINAL_SCENE_INIT_COMPOSITION_H
#define MARVEL_ORIGINAL_SCENE_INIT_COMPOSITION_H
#include "marvel_original_scene_init_view_resources.h"
#include "marvel_original_scene_init_before_reset.h"
#include "marvel_original_scene_update_cameras.h"
#include "marvel_original_scene_object_removal.h"
typedef struct MarvelOriginalSceneInitFilterOps {
    void *ctx;
    bool (*owns_init_tail)(void *,const MarvelOriginalSceneInitPrefixRef *);
    bool (*new_temp_data_list)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_scene_objects)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*data_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*data_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*data_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*data_dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_difficulty_groups)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_game_mode_groups)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*group_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*group_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*group_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*group_dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_group_type)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_group_difficulty)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_game_info)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_difficulty_setting)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_group_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_game_mode_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*string_contains)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*temp_add)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*temp_remove)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
} MarvelOriginalSceneInitFilterOps;
#define MIF_VALID(x) marvel_original_representative_valid(x)
static inline bool mif_owned(const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitFilterOps *o)
{return r&&o&&o->owns_init_tail&&MIF_VALID(r->scene)&&MIF_VALID(r->actual_init_occurrence)&&o->owns_init_tail(o->ctx,r);}
#define MIF_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mif_owned(r,o))
/* Original #13169 exact two inner enumerator passes. No set/dedup:
 * original List.Add can repeat; a later match removes only one. */
static inline bool mif_group_pass(const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitFilterOps *o,
    MarvelOriginalRepresentativeRef temp,MarvelOriginalRepresentativeRef data,bool difficulty)
{
    MarvelOriginalRepresentativeRef actor={0},groups={0},en={0},group={0},game={0},name={0},mode={0};
    if(!MIF_CALL(get_game_object,data,&actor)||!MIF_VALID(actor)||
       !(difficulty?MIF_CALL(get_difficulty_groups,actor,&groups):MIF_CALL(get_game_mode_groups,actor,&groups))||
       !MIF_VALID(groups)||!MIF_CALL(group_enumerator,groups,&en)||!MIF_VALID(en))return false;
    bool done=false,more;
    for(;;){
        int32_t type;
        if(!MIF_CALL(group_next,en,&more))break;
        if(!more){done=true;break;}
        if(!MIF_CALL(group_current,en,&group)||!MIF_VALID(group)||!MIF_CALL(get_group_type,group,&type))break;
        if(difficulty){
            if(type!=2)continue;
            int32_t group_difficulty,setting;bool ignored;
            if(!MIF_CALL(get_group_difficulty,group,&group_difficulty)||!MIF_CALL(get_game_info,&game)||!MIF_VALID(game)||
               !MIF_CALL(get_difficulty_setting,game,&setting))break;
            if(group_difficulty==setting){if(MIF_CALL(temp_remove,temp,data,&ignored))done=true;break;}
            if(!MIF_CALL(temp_add,temp,data))break;
        }else{
            if(type!=4)continue;
            bool contains;
            if(!MIF_CALL(get_group_name,group,&name)||!MIF_VALID(name)||!MIF_CALL(get_game_info,&game)||!MIF_VALID(game)||
               !MIF_CALL(get_game_mode_name,game,&mode)||!MIF_VALID(mode)||!MIF_CALL(string_contains,name,mode,&contains))break;
            if(!contains&&!MIF_CALL(temp_add,temp,data))break;
        }
    }
    bool disposed=MIF_CALL(group_dispose,en);return done&&disposed;
}
/* Original noneditor filter IL02b4–03f4. Existing R169 source Remove
 * called only on actual temp list entries, after original outer pass.
 * No fabricated actor/group, no actual game removal in fixture. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_init_filter_groups(
    const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitFilterOps *o,const MarvelOriginalSceneRemovalOps *removal)
{
    if(!mif_owned(r,o)||!removal||removal->ctx!=o->ctx||!removal->owns_scene||!removal->owns_scene(removal->ctx,r->scene))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef temp={0},objects={0},en={0},data={0},actor={0};
    if(!MIF_CALL(new_temp_data_list,&temp)||!MIF_VALID(temp)||!MIF_CALL(get_scene_objects,r->scene,&objects)||!MIF_VALID(objects)||
       !MIF_CALL(data_enumerator,objects,&en)||!MIF_VALID(en))goto incomplete;
    bool done=false,more;
    for(;;){
        if(!MIF_CALL(data_next,en,&more))break;
        if(!more){done=true;break;}
        if(!MIF_CALL(data_current,en,&data)||!MIF_VALID(data)||!mif_group_pass(r,o,temp,data,true)||!mif_group_pass(r,o,temp,data,false))break;
    }
    bool disposed=MIF_CALL(data_dispose,en);if(!done||!disposed)goto incomplete;
    if(!MIF_CALL(data_enumerator,temp,&en)||!MIF_VALID(en))goto incomplete;
    done=false;
    for(;;){
        if(!MIF_CALL(data_next,en,&more))break;
        if(!more){done=true;break;}
        if(!MIF_CALL(data_current,en,&data)||!MIF_VALID(data)||!MIF_CALL(get_game_object,data,&actor)||!MIF_VALID(actor)||
           marvel_original_scene_remove_game_object(r->scene,removal,actor,true)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mif_owned(r,o))break;
    }
    disposed=MIF_CALL(data_dispose,en);
    return done&&disposed?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MIF_CALL
typedef struct MarvelOriginalSceneInitResetReceipt {
    MarvelOriginalRepresentativeRef scene,actual_init_occurrence,actual_reset_occurrence,actual_players_map,actual_spawn_occurrence;
    const void *actual_attempted_spawn_backing;
    uint32_t original_caller_method,original_callee_body,original_call_il;
    bool original_spawn_returned,original_spawn_cleanup_returned,original_reset_tail_returned,original_reset_returned;
} MarvelOriginalSceneInitResetReceipt;
typedef struct MarvelOriginalSceneInitTailOps {
    void *ctx;
    bool (*owns_init_tail)(void *,const MarvelOriginalSceneInitPrefixRef *);
    /* Actual R198 source Reset return and genuine prior SpawnPlayers,
     * retained map/latch and source tail authority, not a bool receipt. */
    bool (*owns_actual_reset_return)(void *,const MarvelOriginalSceneInitPrefixRef *,const MarvelOriginalSceneInitResetReceipt *);
    bool (*write_initialized_field)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_scene_info)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_scene_info_type)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*activator_create_instance)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*cast_scene_info)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*set_scene_info)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*virtual_scene_info_init)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_editor_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
} MarvelOriginalSceneInitTailOps;
static inline bool mit_owned(const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitTailOps *o)
{return r&&o&&o->owns_init_tail&&MIF_VALID(r->scene)&&MIF_VALID(r->actual_init_occurrence)&&o->owns_init_tail(o->ctx,r);}
static inline bool marvel_original_scene_init_reset_receipt_qualifies(const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitTailOps *o,const MarvelOriginalSceneInitResetReceipt *s)
{
    return r&&o&&o->owns_actual_reset_return&&s&&msibr_same(s->scene,r->scene)&&msibr_same(s->actual_init_occurrence,r->actual_init_occurrence)&&
      MIF_VALID(s->actual_reset_occurrence)&&!msibr_same(s->actual_reset_occurrence,r->actual_init_occurrence)&&MIF_VALID(s->actual_players_map)&&
      MIF_VALID(s->actual_spawn_occurrence)&&!msibr_same(s->actual_spawn_occurrence,s->actual_reset_occurrence)&&!msibr_same(s->actual_spawn_occurrence,r->actual_init_occurrence)&&
      s->actual_attempted_spawn_backing&&s->original_caller_method==13169u&&s->original_callee_body==13172u&&s->original_call_il==0x0265u&&
      s->original_spawn_returned&&s->original_spawn_cleanup_returned&&s->original_reset_tail_returned&&s->original_reset_returned&&
      mit_owned(r,o)&&o->owns_actual_reset_return(o->ctx,r,s);
}
#define MIT_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mit_owned(r,o))
/* Exact original post-Reset #13169 IL026a–03f5. Never call with a
 * manufactured Reset receipt; original genuine source owner required. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_init_after_actual_reset(
    const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitTailOps *o,const MarvelOriginalSceneInitResetReceipt *s,
    const MarvelOriginalSceneUpdateCameraOps *layout,const MarvelOriginalSceneInitFilterOps *filter,const MarvelOriginalSceneRemovalOps *removal)
{
    if(!marvel_original_scene_init_reset_receipt_qualifies(r,o,s)||!layout||layout->ctx!=o->ctx||!filter||filter->ctx!=o->ctx||
       !removal||removal->ctx!=o->ctx)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef info={0},type={0},made={0},cast={0},manager={0};bool editor;
    if(!MIT_CALL(write_initialized_field,r->scene,true)||marvel_original_scene_update_cameras(r->scene,layout)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !mit_owned(r,o)||!MIT_CALL(get_scene_info,r->scene,&info)||!marvel_original_representative_nullable(info))goto incomplete;
    if(!info.object){
        if(!MIT_CALL(get_scene_info_type,r->scene,&type)||!MIF_VALID(type)||!MIT_CALL(activator_create_instance,type,&made)||
           !marvel_original_representative_nullable(made)||!MIT_CALL(cast_scene_info,made,&cast)||!marvel_original_representative_nullable(cast)||
           !msibr_same(made,cast)||!MIT_CALL(set_scene_info,r->scene,cast))goto incomplete;
    }
    if(!MIT_CALL(get_scene_info,r->scene,&info)||!marvel_original_representative_nullable(info)||
       (info.object&&!MIT_CALL(virtual_scene_info_init,info))||!MIT_CALL(get_context_manager,&manager)||!MIF_VALID(manager)||
       !MIT_CALL(get_editor_mode,manager,&editor))goto incomplete;
    if(!editor&&(marvel_original_scene_init_filter_groups(r,filter,removal)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mit_owned(r,o)))goto incomplete;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MIT_CALL
#undef MIF_VALID
typedef enum MarvelOriginalSceneInitCompositionPhase {
    MARVEL_ORIGINAL_INIT_COMPOSE_PREFIX,
    MARVEL_ORIGINAL_INIT_COMPOSE_VIEWS,
    MARVEL_ORIGINAL_INIT_COMPOSE_AWAIT_VIEW_RECEIPT,
    MARVEL_ORIGINAL_INIT_COMPOSE_BEFORE_RESET,
    MARVEL_ORIGINAL_INIT_COMPOSE_AWAIT_RESET_RECEIPT,
    MARVEL_ORIGINAL_INIT_COMPOSE_AFTER_RESET,
    MARVEL_ORIGINAL_INIT_COMPOSE_SOURCE_RETURNED,
    MARVEL_ORIGINAL_INIT_COMPOSE_INCOMPLETE
} MarvelOriginalSceneInitCompositionPhase;
typedef struct MarvelOriginalSceneInitCompositionOps {
    void *ctx;
    bool (*owns_phase)(void *,const MarvelOriginalSceneInitPrefixRef *,MarvelOriginalSceneInitCompositionPhase);
    const MarvelOriginalSceneInitPrefixOps *prefix;
    const MarvelOriginalSpawnLockRef *spawn_lock;
    const MarvelOriginalSpawnLockOps *spawn_lock_ops;
    const MarvelOriginalFlattenBaseScenesOps *flatten;
    const MarvelOriginalSceneInitViewOps *views;
    const MarvelOriginalSceneInitBeforeResetOps *before_reset;
    const MarvelOriginalSceneInitTailOps *tail;
    const MarvelOriginalSceneUpdateCameraOps *layout;
    const MarvelOriginalSceneInitFilterOps *filter;
    const MarvelOriginalSceneRemovalOps *removal;
} MarvelOriginalSceneInitCompositionOps;
typedef struct MarvelOriginalSceneInitComposition {
    MarvelOriginalSceneInitPrefixRef same;
    const MarvelOriginalSceneInitCompositionOps *ops;
    MarvelOriginalSceneInitCompositionPhase phase;
    bool begun;
} MarvelOriginalSceneInitComposition;
static inline bool mic_contexts(const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitCompositionOps *o)
{
    return r&&o&&o->owns_phase&&marvel_original_representative_valid(r->scene)&&marvel_original_representative_valid(r->actual_init_occurrence)&&
       o->prefix&&o->prefix->ctx==o->ctx&&o->spawn_lock&&o->spawn_lock->scene==r->scene.object&&o->spawn_lock->scene_lifetime==r->scene.lifetime&&
       o->spawn_lock_ops&&o->spawn_lock_ops->ctx==o->ctx&&o->flatten&&o->flatten->ctx==o->ctx&&o->views&&o->views->ctx==o->ctx&&
       o->before_reset&&o->before_reset->ctx==o->ctx&&o->tail&&o->tail->ctx==o->ctx&&o->layout&&o->layout->ctx==o->ctx&&
       o->filter&&o->filter->ctx==o->ctx&&o->removal&&o->removal->ctx==o->ctx;
}
static inline bool mic_advance(MarvelOriginalSceneInitComposition *c,MarvelOriginalSceneInitCompositionPhase next)
{
    if(!c->ops->owns_phase(c->ops->ctx,&c->same,next)){c->phase=MARVEL_ORIGINAL_INIT_COMPOSE_INCOMPLETE;return false;}
    c->phase=next;return true;
}
/* Compose exact original opening and views. Even scoped callback
 * completion does not fabricate actual resource receipt. */
static inline MarvelOriginalSceneInitCompositionPhase marvel_original_scene_init_composition_begin(
    MarvelOriginalSceneInitComposition *c,const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitCompositionOps *o)
{
    if(!c||c->begun||!mic_contexts(r,o)||!o->owns_phase(o->ctx,r,MARVEL_ORIGINAL_INIT_COMPOSE_PREFIX))return MARVEL_ORIGINAL_INIT_COMPOSE_INCOMPLETE;
    c->same=*r;c->ops=o;c->begun=true;c->phase=MARVEL_ORIGINAL_INIT_COMPOSE_PREFIX;
    if(marvel_original_scene_init_prefix(&c->same,o->prefix,o->spawn_lock,o->spawn_lock_ops,o->flatten)!=MARVEL_ORIGINAL_SCENE_INIT_PREFIX_AWAITING_VIEW_RESOURCES||
       !mic_advance(c,MARVEL_ORIGINAL_INIT_COMPOSE_VIEWS)||
       marvel_original_scene_init_view_range(&c->same,o->views)!=MARVEL_ORIGINAL_SCENE_VIEW_RANGE_CALLBACK_SEQUENCE_COMPLETE||
       !mic_advance(c,MARVEL_ORIGINAL_INIT_COMPOSE_AWAIT_VIEW_RECEIPT))goto incomplete;
    return c->phase;
incomplete:c->phase=MARVEL_ORIGINAL_INIT_COMPOSE_INCOMPLETE;return c->phase;
}
static inline MarvelOriginalSceneInitCompositionPhase marvel_original_scene_init_composition_after_view(
    MarvelOriginalSceneInitComposition *c,const MarvelOriginalSceneInitViewReceipt *view)
{
    if(!c||!c->begun||c->phase!=MARVEL_ORIGINAL_INIT_COMPOSE_AWAIT_VIEW_RECEIPT||!mic_contexts(&c->same,c->ops)||
       !marvel_original_scene_init_view_receipt_qualifies(&c->same,c->ops->before_reset,view))return MARVEL_ORIGINAL_INIT_COMPOSE_INCOMPLETE;
    if(!mic_advance(c,MARVEL_ORIGINAL_INIT_COMPOSE_BEFORE_RESET)||
       marvel_original_scene_init_before_reset(&c->same,c->ops->before_reset,view)!=MARVEL_ORIGINAL_SCENE_INIT_AWAITING_SOURCE_RESET||
       !mic_advance(c,MARVEL_ORIGINAL_INIT_COMPOSE_AWAIT_RESET_RECEIPT)){
        c->phase=MARVEL_ORIGINAL_INIT_COMPOSE_INCOMPLETE;return c->phase;
    }
    return c->phase;
}
static inline MarvelOriginalSceneInitCompositionPhase marvel_original_scene_init_composition_after_reset(
    MarvelOriginalSceneInitComposition *c,const MarvelOriginalSceneInitResetReceipt *receipt)
{
    if(!c||!c->begun||c->phase!=MARVEL_ORIGINAL_INIT_COMPOSE_AWAIT_RESET_RECEIPT||!mic_contexts(&c->same,c->ops)||
       !marvel_original_scene_init_reset_receipt_qualifies(&c->same,c->ops->tail,receipt))return MARVEL_ORIGINAL_INIT_COMPOSE_INCOMPLETE;
    if(!mic_advance(c,MARVEL_ORIGINAL_INIT_COMPOSE_AFTER_RESET)||
       marvel_original_scene_init_after_actual_reset(&c->same,c->ops->tail,receipt,c->ops->layout,c->ops->filter,c->ops->removal)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !mic_advance(c,MARVEL_ORIGINAL_INIT_COMPOSE_SOURCE_RETURNED)){
        c->phase=MARVEL_ORIGINAL_INIT_COMPOSE_INCOMPLETE;return c->phase;
    }
    return c->phase;
}
#endif
