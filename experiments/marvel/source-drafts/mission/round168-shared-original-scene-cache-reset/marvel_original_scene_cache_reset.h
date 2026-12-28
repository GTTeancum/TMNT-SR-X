#ifndef MARVEL_ORIGINAL_SCENE_CACHE_RESET_H
#define MARVEL_ORIGINAL_SCENE_CACHE_RESET_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalSceneCacheRef {
    MarvelOriginalRepresentativeRef scene,dictionary;
} MarvelOriginalSceneCacheRef;
typedef struct MarvelOriginalSceneCacheOps {
    void *ctx;
    bool (*owns)(void *,const MarvelOriginalSceneCacheRef *);
    bool (*get_values)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    /* Real cache incarnation, not a game object or dictionary entry key.
     * Callbacks implement original retained field access. */
    bool (*set_updated)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_objects)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*clear_objects)(void *,MarvelOriginalRepresentativeRef);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneCacheOps;
static inline bool marvel_original_scene_cache_owned(const MarvelOriginalSceneCacheRef *r,const MarvelOriginalSceneCacheOps *o)
{return r&&o&&o->owns&&marvel_original_representative_valid(r->scene)&&marvel_original_representative_valid(r->dictionary)&&o->owns(o->ctx,r);}
#define MSC_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&marvel_original_scene_cache_owned(r,o))
/* Original GameObjectCache.Reset #13257. Do not clear the original
 * Scene dictionary or remove any actual scene object. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_cache_reset(
    const MarvelOriginalSceneCacheRef *r,const MarvelOriginalSceneCacheOps *o,
    MarvelOriginalRepresentativeRef cache)
{
    if(!marvel_original_scene_cache_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef objects={0};
    if(!marvel_original_representative_valid(cache)||!MSC_CALL(set_updated,cache,false)||
       !MSC_CALL(get_objects,cache,&objects)||!marvel_original_representative_valid(objects)||
       !MSC_CALL(clear_objects,objects))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* Original Scene2d.ResetCache #13204. Actual dictionary.Values
 * enumerator; reset every existing value in source enumeration order. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_reset_cache(
    const MarvelOriginalSceneCacheRef *r,const MarvelOriginalSceneCacheOps *o)
{
    if(!marvel_original_scene_cache_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef values={0},e={0};
    if(!MSC_CALL(get_values,r->dictionary,&values)||!marvel_original_representative_valid(values)||
       !MSC_CALL(get_enumerator,values,&e)||!marvel_original_representative_valid(e))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool complete=false;
    for(;;){
        bool more;MarvelOriginalRepresentativeRef cache={0};
        if(!MSC_CALL(move_next,e,&more))break;
        if(!more){complete=true;break;}
        if(!MSC_CALL(get_current,e,&cache)||
           marvel_original_game_object_cache_reset(r,o,cache)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)break;
    }
    if(!marvel_original_scene_cache_owned(r,o)||!MSC_CALL(dispose,e)||!complete)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MSC_CALL

typedef struct MarvelOriginalSceneResizeEventRef {
    MarvelOriginalRepresentativeRef scene;
    const void *event_backing;
} MarvelOriginalSceneResizeEventRef;
typedef struct MarvelOriginalSceneResizeEventOps {
    void *ctx;
    bool (*owns)(void *,const MarvelOriginalSceneResizeEventRef *);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_editor_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
    /* Actual nullable event delegate field, retained snapshot for Invoke. */
    bool (*get_event)(void *,const MarvelOriginalSceneResizeEventRef *,MarvelOriginalRepresentativeRef *);
    bool (*new_event_args)(void *,MarvelOriginalRepresentativeRef *);
    bool (*invoke)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneResizeEventOps;
static inline bool marvel_original_scene_resize_event_owned(const MarvelOriginalSceneResizeEventRef *r,const MarvelOriginalSceneResizeEventOps *o)
{return r&&o&&o->owns&&marvel_original_representative_valid(r->scene)&&r->event_backing&&o->owns(o->ctx,r);}
#define MSE_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&marvel_original_scene_resize_event_owned(r,o))
/* Original #13174 checks EditorMode again; noneditor/null delegate
 * are ordinary returns. No event registration or editor activation. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_notify_object_list_resized(
    const MarvelOriginalSceneResizeEventRef *r,const MarvelOriginalSceneResizeEventOps *o)
{
    if(!marvel_original_scene_resize_event_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef manager={0},event={0},args={0};bool editor;
    if(!MSE_CALL(get_context_manager,&manager)||!marvel_original_representative_valid(manager)||
       !MSE_CALL(get_editor_mode,manager,&editor))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!editor)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    if(!MSE_CALL(get_event,r,&event)||!marvel_original_representative_nullable(event))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!event.object)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    if(!MSE_CALL(new_event_args,&args)||!marvel_original_representative_valid(args)||
       !MSE_CALL(invoke,event,r->scene,args))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MSE_CALL
#endif
