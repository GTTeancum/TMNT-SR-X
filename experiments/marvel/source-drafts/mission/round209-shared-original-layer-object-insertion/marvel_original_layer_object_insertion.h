#ifndef MARVEL_ORIGINAL_LAYER_OBJECT_INSERTION_H
#define MARVEL_ORIGINAL_LAYER_OBJECT_INSERTION_H
#include "marvel_original_scene_object_insertion.h"
typedef struct MarvelOriginalGameObjectDataCtorRef {
    MarvelOriginalRepresentativeRef data,actual_constructor_occurrence;
} MarvelOriginalGameObjectDataCtorRef;
typedef struct MarvelOriginalGameObjectDataCtorOps {
    void *ctx;
    bool (*owns_constructor)(void *,const MarvelOriginalGameObjectDataCtorRef *);
    bool (*write_empty_go_template_field)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_saveable_field)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*write_empty_scene_owner_field)(void *,MarvelOriginalRepresentativeRef);
    bool (*base_object_ctor)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_game_object_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalGameObjectDataCtorOps;
#define MGOD_VALID(x) marvel_original_representative_valid(x)
static inline bool mgod_owned(const MarvelOriginalGameObjectDataCtorRef*r,const MarvelOriginalGameObjectDataCtorOps*o)
{return r&&o&&o->owns_constructor&&MGOD_VALID(r->data)&&MGOD_VALID(r->actual_constructor_occurrence)&&o->owns_constructor(o->ctx,r);}
#define MGOD_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mgod_owned(r,o))
/* Exact #16385 ctor(GameObject2d,bool); original field initializers
 * before Object ctor, then actual simple backing setters #16388/#16393. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_data_construct(
    const MarvelOriginalGameObjectDataCtorRef*r,const MarvelOriginalGameObjectDataCtorOps*o,MarvelOriginalRepresentativeRef actor,bool saveable)
{
    if(!mgod_owned(r,o)||!marvel_original_representative_nullable(actor))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return MGOD_CALL(write_empty_go_template_field,r->data)&&MGOD_CALL(write_saveable_field,r->data,true)&&
       MGOD_CALL(write_empty_scene_owner_field,r->data)&&MGOD_CALL(base_object_ctor,r->data)&&MGOD_CALL(write_game_object_field,r->data,actor)&&
       MGOD_CALL(write_saveable_field,r->data,saveable)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MGOD_CALL
typedef struct MarvelOriginalGameObjectLayerInsertionOps {
    void *ctx;
    bool (*owns_layer)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_active_scene)(void *,MarvelOriginalRepresentativeRef *);
    /* Original newobj allocation occurrence only. Returns actual
     * unconstructed GameObjectData object and exact ctor authority;
     * do not construct it twice or use a recycled/synthetic actor. */
    bool (*new_game_object_data_receiver)(void *,MarvelOriginalGameObjectDataCtorRef *,const MarvelOriginalGameObjectDataCtorOps **);
    bool (*bind_scene_insertion)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalSceneInsertRef *,const MarvelOriginalSceneInsertOps **);
} MarvelOriginalGameObjectLayerInsertionOps;
static inline bool mogli_owned(MarvelOriginalRepresentativeRef layer,const MarvelOriginalGameObjectLayerInsertionOps*o)
{return o&&o->owns_layer&&MGOD_VALID(layer)&&o->owns_layer(o->ctx,layer);}
#define MOGLI_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mogli_owned(layer,o))
/* Shared exact original #16437/#16438 source ordering: capture Active
 * before newobj; constructor then same retained Active Scene method.
 * No layer-specific list mutation or alternate receiver. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_layer_add_or_insert(
    MarvelOriginalRepresentativeRef layer,const MarvelOriginalGameObjectLayerInsertionOps*o,bool insert,int32_t index,MarvelOriginalRepresentativeRef actor,bool saveable)
{
    if(!mogli_owned(layer,o)||!marvel_original_representative_nullable(actor))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef active={0};
    MarvelOriginalGameObjectDataCtorRef data={0};const MarvelOriginalGameObjectDataCtorOps *ctor=NULL;
    if(!MOGLI_CALL(get_active_scene,&active)||!marvel_original_representative_nullable(active)||
       !MOGLI_CALL(new_game_object_data_receiver,&data,&ctor)||!ctor||
       marvel_original_game_object_data_construct(&data,ctor,actor,saveable)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !mogli_owned(layer,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    /* Original receiver is on IL stack before newobj. Even if null,
     * original constructor occurred; null virtual call then fails. */
    if(!active.object)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    MarvelOriginalSceneInsertRef r={0};const MarvelOriginalSceneInsertOps *p=NULL;
    if(!MOGLI_CALL(bind_scene_insertion,active,&r,&p)||!p||r.scene.object!=active.object||r.scene.lifetime!=active.lifetime)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    MarvelOriginalRepresentativeResult result=insert?marvel_original_scene_insert_object(&r,p,index,data.data,true):
        marvel_original_scene_add_object(&r,p,data.data,true);
    return result==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&mogli_owned(layer,o)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_layer_add_game_object(
    MarvelOriginalRepresentativeRef layer,const MarvelOriginalGameObjectLayerInsertionOps*o,MarvelOriginalRepresentativeRef actor,bool saveable)
{return marvel_original_game_object_layer_add_or_insert(layer,o,false,0,actor,saveable);}
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_layer_insert_game_object(
    MarvelOriginalRepresentativeRef layer,const MarvelOriginalGameObjectLayerInsertionOps*o,int32_t index,MarvelOriginalRepresentativeRef actor,bool saveable)
{return marvel_original_game_object_layer_add_or_insert(layer,o,true,index,actor,saveable);}
#undef MOGLI_CALL
#undef MGOD_VALID
#endif
