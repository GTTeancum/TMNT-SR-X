#ifndef MARVEL_ORIGINAL_SCENE_INIT_PREFIX_H
#define MARVEL_ORIGINAL_SCENE_INIT_PREFIX_H
#include "marvel_original_scene_spawn_lock.h"
#include "marvel_original_scene_repopulate_groups.h"
typedef struct MarvelOriginalFlattenBaseScenesOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_game_object_data_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*get_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid *);
    bool (*guid_equal)(void *,MarvelOriginalGroupGuid,MarvelOriginalGroupGuid,bool *);
    bool (*get_is_base_scene_object)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_properties)(void *,MarvelOriginalRepresentativeRef,bool,bool,MarvelOriginalRepresentativeRef *);
    bool (*init_properties)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool);
    bool (*virtual_init)(void *,MarvelOriginalRepresentativeRef);
    bool (*remove_at)(void *,MarvelOriginalRepresentativeRef,int32_t);
} MarvelOriginalFlattenBaseScenesOps;
#define MFB_VALID(r) marvel_original_representative_valid(r)
#define MFB_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_scene(o->ctx,scene))
static inline bool mfb_actor(MarvelOriginalRepresentativeRef scene,const MarvelOriginalFlattenBaseScenesOps *o,int32_t index,MarvelOriginalRepresentativeRef *out)
{
    MarvelOriginalRepresentativeRef list={0},data={0};
    return MFB_CALL(get_game_object_data_list,scene,&list)&&MFB_VALID(list)&&MFB_CALL(get_item,list,index,&data)&&MFB_VALID(data)&&
        MFB_CALL(get_game_object,data,out)&&MFB_VALID(*out);
}
/* Original #13221, exact reverse indexed duplicate GUID merge, not
 * generalized dedup or a replacement ID; actual InitProperties/Init
 * original provider required. No real actor operations in fixture. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_flatten_base_scenes(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalFlattenBaseScenesOps *o)
{
    if(!o||!o->owns_scene||!MFB_VALID(scene)||!o->owns_scene(o->ctx,scene))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},actor={0},properties={0};int32_t count;
    if(!MFB_CALL(get_game_object_data_list,scene,&list)||!MFB_VALID(list)||!MFB_CALL(get_count,list,&count)||count<0)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(int32_t i=count-1;i>0;--i){
        for(int32_t j=i-1;j>=0;--j){
            MarvelOriginalGroupGuid a,b;bool equal,base;
            if(!mfb_actor(scene,o,i,&actor)||!MFB_CALL(get_id,actor,&a)||!mfb_actor(scene,o,j,&actor)||
               !MFB_CALL(get_id,actor,&b)||!MFB_CALL(guid_equal,a,b,&equal))goto incomplete;
            if(!equal)continue;
            int32_t keep=i,remove=j;
            if(!mfb_actor(scene,o,j,&actor)||!MFB_CALL(get_is_base_scene_object,actor,&base))goto incomplete;
            if(base){keep=j;remove=i;}
            if(!mfb_actor(scene,o,remove,&actor)||!MFB_CALL(get_properties,actor,true,true,&properties)||
               !marvel_original_representative_nullable(properties)||!mfb_actor(scene,o,keep,&actor)||
               !MFB_CALL(init_properties,actor,properties,false)||!mfb_actor(scene,o,keep,&actor)||
               !MFB_CALL(virtual_init,actor)||!MFB_CALL(get_game_object_data_list,scene,&list)||!MFB_VALID(list)||
               !MFB_CALL(remove_at,list,remove))goto incomplete;
            /* Original loops decrement their own i/j regardless of
             * removal index. Do not adapt/reindex or skip next pair. */
        }
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MFB_CALL
typedef struct MarvelOriginalSceneInitPrefixRef {
    MarvelOriginalRepresentativeRef scene,actual_init_occurrence;
} MarvelOriginalSceneInitPrefixRef;
typedef struct MarvelOriginalSceneInitPrefixOps {
    void *ctx;
    bool (*owns_init_occurrence)(void *,const MarvelOriginalSceneInitPrefixRef *);
    bool (*write_started)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*write_spawner_enabled_on_start)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_open_scenes_static_field)(void *,MarvelOriginalRepresentativeRef *);
    bool (*monitor_enter)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*monitor_exit)(void *,MarvelOriginalRepresentativeRef);
    bool (*open_scenes_contains)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*open_scenes_add)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    /* Original volatile static Active field at IL004a. Source-only
     * callback, no actual live root/Scene activation in this draft. */
    bool (*write_active_scene_volatile)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneInitPrefixOps;
typedef enum MarvelOriginalSceneInitPrefixResult {
    MARVEL_ORIGINAL_SCENE_INIT_PREFIX_UNAVAILABLE,
    MARVEL_ORIGINAL_SCENE_INIT_PREFIX_INCOMPLETE,
    MARVEL_ORIGINAL_SCENE_INIT_PREFIX_AWAITING_VIEW_RESOURCES
} MarvelOriginalSceneInitPrefixResult;
static inline bool msip_owned(const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitPrefixOps *o)
{return r&&o&&o->owns_init_occurrence&&MFB_VALID(r->scene)&&MFB_VALID(r->actual_init_occurrence)&&o->owns_init_occurrence(o->ctx,r);}
#define MSIP_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&msip_owned(r,o))
/* Original #13169 IL0000–0055 only. Stop at original static HUD/wipe
 * RenderTarget arrays and graphics-device resource constructors.
 * This result NEVER denotes a Scene2d.Init original return. */
static inline MarvelOriginalSceneInitPrefixResult marvel_original_scene_init_prefix(
    const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitPrefixOps *o,
    const MarvelOriginalSpawnLockRef *spawn,const MarvelOriginalSpawnLockOps *spawn_ops,
    const MarvelOriginalFlattenBaseScenesOps *flatten)
{
    if(!msip_owned(r,o)||!spawn||spawn->scene!=r->scene.object||spawn->scene_lifetime!=r->scene.lifetime||
       !spawn_ops||spawn_ops->ctx!=o->ctx||!flatten||flatten->ctx!=o->ctx)
        return MARVEL_ORIGINAL_SCENE_INIT_PREFIX_UNAVAILABLE;
    bool enabled,contains,acquired=false;
    MarvelOriginalRepresentativeRef lock={0},list={0};
    if(!MSIP_CALL(write_started,r->scene,false)||
       marvel_original_scene_get_spawner_enabled(spawn,spawn_ops,&enabled)!=MARVEL_ORIGINAL_SPAWN_LOCK_RETURNED||
       !msip_owned(r,o)||!MSIP_CALL(write_spawner_enabled_on_start,r->scene,enabled)||
       !MSIP_CALL(get_open_scenes_static_field,&lock)||!MFB_VALID(lock)||!o->monitor_enter||!o->monitor_exit)
        return MARVEL_ORIGINAL_SCENE_INIT_PREFIX_INCOMPLETE;
    bool complete=o->monitor_enter(o->ctx,lock,&acquired)&&acquired&&msip_owned(r,o);
    if(complete){
        complete=MSIP_CALL(get_open_scenes_static_field,&list)&&MFB_VALID(list)&&
            MSIP_CALL(open_scenes_contains,list,r->scene,&contains);
        if(complete&&!contains)complete=MSIP_CALL(get_open_scenes_static_field,&list)&&MFB_VALID(list)&&
            MSIP_CALL(open_scenes_add,list,r->scene);
    }
    if(acquired){bool exited=o->monitor_exit(o->ctx,lock);complete=complete&&exited&&msip_owned(r,o);}
    if(!complete||!MSIP_CALL(write_active_scene_volatile,r->scene)||
       marvel_original_scene_flatten_base_scenes(r->scene,flatten)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!msip_owned(r,o))
        return MARVEL_ORIGINAL_SCENE_INIT_PREFIX_INCOMPLETE;
    return MARVEL_ORIGINAL_SCENE_INIT_PREFIX_AWAITING_VIEW_RESOURCES;
}
#undef MSIP_CALL
#undef MFB_VALID
#endif
