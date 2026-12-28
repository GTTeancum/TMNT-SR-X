#ifndef MARVEL_ORIGINAL_SCENE_OBJECT_INSERTION_H
#define MARVEL_ORIGINAL_SCENE_OBJECT_INSERTION_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalSceneInsertRef {
    MarvelOriginalRepresentativeRef scene,mutex;
} MarvelOriginalSceneInsertRef;
typedef struct MarvelOriginalSceneInsertOps {
    void *ctx;
    bool (*owns)(void *,const MarvelOriginalSceneInsertRef *);
    /* Exact Monitor.Enter(ref lockTaken): even if the call faults,
     * acquired=true records a real entered monitor for finally Exit. */
    bool (*monitor_enter)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*monitor_exit)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_objects)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*list_add)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*list_insert)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef);
    bool (*get_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*set_scene)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*get_loading_base_scenes)(void *,bool *);
    bool (*set_is_base_scene_object)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_editor_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
    /* Actual original #13204 method, not a wholesale map/list reset. */
    bool (*reset_cache)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_playfield)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_go_layer)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*generate_object_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*set_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    /* Actual original #13174 method, including its own EditorMode
     * recheck and nullable event dispatch. */
    bool (*notify_list_resized)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneInsertOps;
static inline bool marvel_original_scene_insert_owned(const MarvelOriginalSceneInsertRef *r,const MarvelOriginalSceneInsertOps *o)
{return r&&o&&o->owns&&marvel_original_representative_valid(r->scene)&&marvel_original_representative_valid(r->mutex)&&o->owns(o->ctx,r);}
#define MIO_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&marvel_original_scene_insert_owned(r,o))
/* #13192 actual shared OnObjectAdded call. Real GameObjectData getter
 * is invoked separately at each source occurrence. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_on_object_added(
    const MarvelOriginalSceneInsertRef *r,const MarvelOriginalSceneInsertOps *o,
    MarvelOriginalRepresentativeRef data,bool generate_name)
{
    if(!marvel_original_scene_insert_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(!marvel_original_representative_valid(data))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    MarvelOriginalRepresentativeRef actor={0},manager={0};bool loading,editor;
    if(!MIO_CALL(get_game_object,data,&actor)||!marvel_original_representative_valid(actor)||
       !MIO_CALL(set_scene,actor,r->scene)||
       !MIO_CALL(get_game_object,data,&actor)||!marvel_original_representative_valid(actor)||
       !MIO_CALL(get_loading_base_scenes,&loading)||!MIO_CALL(set_is_base_scene_object,actor,loading)||
       !MIO_CALL(get_context_manager,&manager)||!marvel_original_representative_valid(manager)||
       !MIO_CALL(get_editor_mode,manager,&editor))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!editor)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    if(!MIO_CALL(get_loading_base_scenes,&loading))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(loading)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    if(!MIO_CALL(reset_cache,r->scene))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(generate_name){
        MarvelOriginalRepresentativeRef target={0},playfield={0},layer={0},argument={0},name={0};
        /* IL0039 first retains target for set_Name. IL004a does
         * another actual data.GameObject lookup for GenerateObjectName. */
        if(!MIO_CALL(get_game_object,data,&target)||!marvel_original_representative_valid(target)||
           !MIO_CALL(get_playfield,r->scene,&playfield)||!marvel_original_representative_valid(playfield)||
           !MIO_CALL(get_go_layer,playfield,&layer)||!marvel_original_representative_valid(layer)||
           !MIO_CALL(get_game_object,data,&argument)||!marvel_original_representative_nullable(argument)||
           !MIO_CALL(generate_object_name,layer,argument,&name)||!marvel_original_representative_nullable(name)||
           !MIO_CALL(set_name,target,name))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    if(!MIO_CALL(notify_list_resized,r->scene))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #13190/#13191: original list operations differ only at Add/Insert;
 * both hold the same actual monitor through the shared source callback. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_add_or_insert_object(
    const MarvelOriginalSceneInsertRef *r,const MarvelOriginalSceneInsertOps *o,
    bool insert,int32_t index,MarvelOriginalRepresentativeRef data,bool generate_name)
{
    if(!marvel_original_scene_insert_owned(r,o)||!o->monitor_enter||!o->monitor_exit||
       !marvel_original_representative_nullable(data))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool acquired=false;
    bool complete=o->monitor_enter(o->ctx,r->mutex,&acquired)&&acquired&&marvel_original_scene_insert_owned(r,o);
    if(complete){
        MarvelOriginalRepresentativeRef list={0};
        complete=MIO_CALL(get_objects,r->scene,&list)&&marvel_original_representative_valid(list)&&
            (insert?MIO_CALL(list_insert,list,index,data):MIO_CALL(list_add,list,data))&&
            marvel_original_scene_on_object_added(r,o,data,generate_name)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    }
    if(acquired){
        if(!marvel_original_scene_insert_owned(r,o)||!MIO_CALL(monitor_exit,r->mutex))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    return complete?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MIO_CALL
static inline MarvelOriginalRepresentativeResult marvel_original_scene_add_object(
    const MarvelOriginalSceneInsertRef *r,const MarvelOriginalSceneInsertOps *o,
    MarvelOriginalRepresentativeRef data,bool generate_name)
{return marvel_original_scene_add_or_insert_object(r,o,false,0,data,generate_name);}
static inline MarvelOriginalRepresentativeResult marvel_original_scene_insert_object(
    const MarvelOriginalSceneInsertRef *r,const MarvelOriginalSceneInsertOps *o,
    int32_t index,MarvelOriginalRepresentativeRef data,bool generate_name)
{return marvel_original_scene_add_or_insert_object(r,o,true,index,data,generate_name);}
#endif
