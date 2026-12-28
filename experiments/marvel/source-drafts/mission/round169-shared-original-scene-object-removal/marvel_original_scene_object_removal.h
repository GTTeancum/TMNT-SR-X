#ifndef MARVEL_ORIGINAL_SCENE_OBJECT_REMOVAL_H
#define MARVEL_ORIGINAL_SCENE_OBJECT_REMOVAL_H
#include "marvel_original_scene_object_insertion.h"
#include "marvel_original_scene_repopulate_groups.h"
typedef struct MarvelOriginalSceneDataLookupOps {
    void *ctx;
    bool (*owns)(void *,const MarvelOriginalSceneInsertRef *);
    bool (*monitor_enter)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*monitor_exit)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_objects)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid *);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneDataLookupOps;
static inline bool marvel_original_data_lookup_owned(const MarvelOriginalSceneInsertRef *r,const MarvelOriginalSceneDataLookupOps *o)
{return r&&o&&o->owns&&marvel_original_representative_valid(r->scene)&&marvel_original_representative_valid(r->mutex)&&o->owns(o->ctx,r);}
static inline bool marvel_original_group_guid_equal(MarvelOriginalGroupGuid a,MarvelOriginalGroupGuid b)
{
    if(a.a!=b.a||a.b!=b.b||a.c!=b.c)return false;
    for(unsigned i=0;i<8;++i)if(a.d[i]!=b.d[i])return false;
    return true;
}
#define MDL_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&marvel_original_data_lookup_owned(r,o))
/* #13224 actual first matching Data in the retained scene list, original
 * Guid value equality, not actor pointer or invented unique GUID. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_get_data_by_id(
    const MarvelOriginalSceneInsertRef *r,const MarvelOriginalSceneDataLookupOps *o,
    MarvelOriginalGroupGuid id,MarvelOriginalRepresentativeRef *out)
{
    if(!out||!marvel_original_data_lookup_owned(r,o)||!o->monitor_enter||!o->monitor_exit)
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool acquired=false,complete=false;
    MarvelOriginalRepresentativeRef match={0},list={0},e={0};
    if(o->monitor_enter(o->ctx,r->mutex,&acquired)&&acquired&&marvel_original_data_lookup_owned(r,o)&&
       MDL_CALL(get_objects,r->scene,&list)&&marvel_original_representative_valid(list)&&
       MDL_CALL(get_enumerator,list,&e)&&marvel_original_representative_valid(e)){
        for(;;){
            bool more;MarvelOriginalRepresentativeRef data={0},actor={0};MarvelOriginalGroupGuid current;
            if(!MDL_CALL(move_next,e,&more))break;
            if(!more){complete=true;break;}
            if(!MDL_CALL(get_current,e,&data)||!marvel_original_representative_valid(data)||
               !MDL_CALL(get_game_object,data,&actor)||!marvel_original_representative_valid(actor)||
               !MDL_CALL(get_id,actor,&current))break;
            if(marvel_original_group_guid_equal(current,id)){match=data;complete=true;break;}
        }
        if(!marvel_original_data_lookup_owned(r,o)||!MDL_CALL(dispose,e))complete=false;
    }
    if(acquired&&(!marvel_original_data_lookup_owned(r,o)||!MDL_CALL(monitor_exit,r->mutex)))complete=false;
    if(!complete)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=match;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MDL_CALL

typedef struct MarvelOriginalSceneRemovalOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_playfield)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_go_layer)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*owns_layer)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_active)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid *);
    /* Pure source binding for #13224's actual Active scene/mutex. */
    bool (*bind_lookup)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalSceneInsertRef *,const MarvelOriginalSceneDataLookupOps **);
    bool (*get_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*set_active)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*uninit)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_object_names)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*remove_object_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_layer_objects)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*remove_data)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    /* #13174/#13204 real methods, compatible with R168 owner bindings. */
    bool (*notify_list_resized)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*editor_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*reset_cache)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneRemovalOps;
#define MLR_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_layer(o->ctx,layer))
/* Original #16439. The actual monitor belongs to source lookup only;
 * layer removal itself does not hold the Scene monitor. */
static inline MarvelOriginalRepresentativeResult marvel_original_layer_remove_game_object(
    MarvelOriginalRepresentativeRef layer,const MarvelOriginalSceneRemovalOps *o,
    MarvelOriginalRepresentativeRef actor,bool uninit)
{
    if(!o||!o->owns_layer||!marvel_original_representative_valid(layer)||!o->owns_layer(o->ctx,layer))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef active={0},data={0},actual={0},names={0},name={0},list={0};
    MarvelOriginalGroupGuid id;bool ignored;
    MarvelOriginalSceneInsertRef binding={0};const MarvelOriginalSceneDataLookupOps *provider=NULL;
    if(!MLR_CALL(get_active,&active)||!marvel_original_representative_valid(actor)||
       !MLR_CALL(get_id,actor,&id)||!marvel_original_representative_valid(active)||
       !MLR_CALL(bind_lookup,active,&binding,&provider)||
       binding.scene.object!=active.object||binding.scene.lifetime!=active.lifetime||
       marvel_original_scene_get_data_by_id(&binding,provider,id,&data)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !o->owns_layer(o->ctx,layer))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!data.object)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    if(uninit){
        if(!MLR_CALL(get_game_object,data,&actual)||!marvel_original_representative_valid(actual)||
           !MLR_CALL(set_active,actual,false)||
           !MLR_CALL(get_game_object,data,&actual)||!marvel_original_representative_valid(actual)||
           !MLR_CALL(uninit,actual))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    if(!MLR_CALL(get_object_names,layer,&names)||!marvel_original_representative_valid(names)||
       !MLR_CALL(get_game_object,data,&actual)||!marvel_original_representative_valid(actual)||
       !MLR_CALL(get_name,actual,&name)||!marvel_original_representative_nullable(name)||
       !MLR_CALL(remove_object_name,names,name,&ignored)||
       !MLR_CALL(get_layer_objects,layer,&list)||!marvel_original_representative_valid(list)||
       !MLR_CALL(remove_data,list,data,&ignored)||
       !MLR_CALL(get_active,&active)||!marvel_original_representative_valid(active)||
       !MLR_CALL(notify_list_resized,active))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MLR_CALL
#define MSR_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_scene(o->ctx,scene))
/* Original #13238 Scene.RemoveGameObject: layer nullable; then actual
 * context/editor predicate and optional ResetCache on supplied Scene. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_remove_game_object(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneRemovalOps *o,
    MarvelOriginalRepresentativeRef actor,bool uninit)
{
    if(!o||!o->owns_scene||!marvel_original_representative_valid(scene)||!o->owns_scene(o->ctx,scene))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef pf={0},layer={0},manager={0};bool editor;
    if(!MSR_CALL(get_playfield,scene,&pf)||!marvel_original_representative_valid(pf)||
       !MSR_CALL(get_go_layer,pf,&layer)||!marvel_original_representative_nullable(layer))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(layer.object&&(marvel_original_layer_remove_game_object(layer,o,actor,uninit)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !o->owns_scene(o->ctx,scene)))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!MSR_CALL(get_context_manager,&manager)||!marvel_original_representative_valid(manager)||
       !MSR_CALL(editor_mode,manager,&editor))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(editor&&!MSR_CALL(reset_cache,scene))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MSR_CALL
#endif
