#ifndef MARVEL_ORIGINAL_LAYER_INIT_H
#define MARVEL_ORIGINAL_LAYER_INIT_H
#include "marvel_original_scene_screen_visibility.h"
typedef struct MarvelOriginalLayerCtorRef {
    MarvelOriginalRepresentativeRef layer,occurrence;
} MarvelOriginalLayerCtorRef;
typedef struct MarvelOriginalLayerCtorOps {
    void *ctx;
    bool (*owns_constructor)(void *,const MarvelOriginalLayerCtorRef *);
    bool (*write_empty_description)(void *,MarvelOriginalRepresentativeRef);
    bool (*object_ctor)(void *,MarvelOriginalRepresentativeRef);
    bool (*new_object_comparer)(void *,MarvelOriginalRepresentativeRef *);
    bool (*new_name_hashset)(void *,MarvelOriginalRepresentativeRef *);
    bool (*new_tick_list)(void *,MarvelOriginalRepresentativeRef *);
    bool (*write_comparer)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*write_name_hashset)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*write_tick_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*rectangle_empty)(void *,MarvelOriginalScreenRect *);
    bool (*write_collision_bounds)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenRect);
} MarvelOriginalLayerCtorOps;
static inline bool molc_owned(const MarvelOriginalLayerCtorRef*r,const MarvelOriginalLayerCtorOps*o)
{return r&&o&&o->owns_constructor&&marvel_original_representative_valid(r->layer)&&marvel_original_representative_valid(r->occurrence)&&o->owns_constructor(o->ctx,r);}
#define MOLC(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&molc_owned(r,o))
/* Both #16466 and #16467: Description="" then Object. The copy overload does
 * not read the supplied Layer. Same original base on actual derived receiver. */
static inline MarvelOriginalRepresentativeResult marvel_original_layer_construct(const MarvelOriginalLayerCtorRef*r,const MarvelOriginalLayerCtorOps*o)
{
    if(!molc_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return MOLC(write_empty_description,r->layer)&&MOLC(object_ctor,r->layer)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #16403 original derived constructor; base direct call after fields. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_layer_construct(const MarvelOriginalLayerCtorRef*r,const MarvelOriginalLayerCtorOps*o)
{
    if(!molc_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef v={0};MarvelOriginalScreenRect rect;
    if(!MOLC(new_object_comparer,&v)||!marvel_original_representative_valid(v)||!MOLC(write_comparer,r->layer,v)||
       !MOLC(new_name_hashset,&v)||!marvel_original_representative_valid(v)||!MOLC(write_name_hashset,r->layer,v)||
       !MOLC(new_tick_list,&v)||!marvel_original_representative_valid(v)||!MOLC(write_tick_list,r->layer,v)||
       !MOLC(rectangle_empty,&rect)||!MOLC(write_collision_bounds,r->layer,rect))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return marvel_original_layer_construct(r,o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED?
        MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MOLC
typedef struct MarvelOriginalLayerInitOps {
    void *ctx;
    bool (*owns_layer)(void *,MarvelOriginalRepresentativeRef);
    bool (*active_scene)(void *,MarvelOriginalRepresentativeRef *);
    /* Actual #13109 return, including source saving branch if applicable.
     * Never repair null Active or substitute layer-owned lists. */
    bool (*scene_object_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*list_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*list_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*data_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*actual_initialized)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*actual_virtual_init)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalLayerInitOps;
static inline bool moli_owned(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerInitOps*o)
{return o&&o->owns_layer&&marvel_original_representative_valid(layer)&&o->owns_layer(o->ctx,layer);}
#define MOLI(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&moli_owned(layer,o))
/* #16480 literal ret. */
static inline MarvelOriginalRepresentativeResult marvel_original_layer_init(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerInitOps*o)
{return moli_owned(layer,o)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;}
/* #16404 actual Active null-propagation; original getter makes fresh Active
 * read on each use. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_layer_get_list(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerInitOps*o,MarvelOriginalRepresentativeRef*out)
{
    if(!out||!moli_owned(layer,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef active={0},list={0};
    if(!MOLI(active_scene,&active)||!marvel_original_representative_nullable(active))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(active.object&&(!MOLI(scene_object_list,active,&list)||!marvel_original_representative_nullable(list)))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=list;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline bool moli_actor_at(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerInitOps*o,int32_t i,MarvelOriginalRepresentativeRef*out)
{
    MarvelOriginalRepresentativeRef list={0},data={0};
    return marvel_original_game_object_layer_get_list(layer,o,&list)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&list.object&&
       MOLI(list_item,list,i,&data)&&marvel_original_representative_valid(data)&&
       MOLI(data_game_object,data,out)&&marvel_original_representative_valid(*out);
}
/* #16421 original direct base then loop. A false Initialized reads list/item
 * and actor a second time; never cache actor or list across original calls. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_layer_init(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerInitOps*o)
{
    if(marvel_original_layer_init(layer,o)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    for(int32_t i=0;;++i){
        MarvelOriginalRepresentativeRef list={0},actor={0};int32_t count=0;bool initialized=false;
        if(marvel_original_game_object_layer_get_list(layer,o,&list)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!list.object||
           !MOLI(list_count,list,&count)||count<0)
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(i>=count)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
        if(!moli_actor_at(layer,o,i,&actor)||!MOLI(actual_initialized,actor,&initialized))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(!initialized&&(!moli_actor_at(layer,o,i,&actor)||!MOLI(actual_virtual_init,actor)))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
}
#undef MOLI
#endif
