#ifndef MARVEL_ORIGINAL_GAME_OBJECT_CONSTRUCTION_H
#define MARVEL_ORIGINAL_GAME_OBJECT_CONSTRUCTION_H
#include "marvel_original_scene_repopulate_groups.h"
#include "marvel_original_scene_screen_visibility.h"
#include "marvel_original_collection_id.h"
typedef struct MarvelOriginalGameObjectCtorRef {
    MarvelOriginalRepresentativeRef object,occurrence;
} MarvelOriginalGameObjectCtorRef;
typedef struct MarvelOriginalParisObjectCtorOps {
    void *ctx;
    bool (*owns_constructor)(void *,const MarvelOriginalGameObjectCtorRef*);
    bool (*write_saved_data_scope)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*write_has_focus)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*new_instance_properties)(void *,MarvelOriginalRepresentativeRef*);
    bool (*write_instance_properties)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*object_ctor)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalParisObjectCtorOps;
static inline bool mopoc_owned(const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalParisObjectCtorOps*o)
{return r&&o&&o->owns_constructor&&marvel_original_representative_valid(r->object)&&marvel_original_representative_valid(r->occurrence)&&o->owns_constructor(o->ctx,r);}
#define MOPOC(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mopoc_owned(r,o))
/* #9685 ParisObject constructor. SavedDataScope is own instance enum
 * field, not global ParisObject.SerializingScope. No scope operation. */
static inline MarvelOriginalRepresentativeResult marvel_original_paris_object_construct(const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalParisObjectCtorOps*o)
{
    if(!mopoc_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef props={0};
    return MOPOC(write_saved_data_scope,r->object,3)&&MOPOC(write_has_focus,r->object,true)&&
       MOPOC(new_instance_properties,&props)&&marvel_original_representative_valid(props)&&
       MOPOC(write_instance_properties,r->object,props)&&MOPOC(object_ctor,r->object)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MOPOC
typedef enum MarvelOriginalGameObjectCtorVecField {
    MARVEL_ORIGINAL_GO_CTOR_LINK_OFFSET=0x1839,
    MARVEL_ORIGINAL_GO_CTOR_LINK_PREVIOUS=0x183a,
    MARVEL_ORIGINAL_GO_CTOR_POSITION=0x183b,
    MARVEL_ORIGINAL_GO_CTOR_INITIAL_POSITION=0x183c
} MarvelOriginalGameObjectCtorVecField;
typedef struct MarvelOriginalGameObjectCtorOps {
    void *ctx;
    bool (*owns_constructor)(void *,const MarvelOriginalGameObjectCtorRef*);
    bool (*write_active_field)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*write_start_active_field)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*vector3_zero)(void *,MarvelOriginalScreenVec3*);
    bool (*write_vec3_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGameObjectCtorVecField,MarvelOriginalScreenVec3);
    bool (*new_hits_processed_dictionary)(void *,MarvelOriginalRepresentativeRef*);
    bool (*write_hits_processed)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*vector2_zero)(void *,MarvelOriginalScreenVec2*);
    bool (*write_sector_pos)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    /* Actual source GuidHelper.NewGuid #12234 result; no invented GUID.
     * Actual DateTime.Now typed value and exact struct representation. */
    bool (*source_new_guid)(void *,MarvelOriginalGroupGuid*);
    bool (*write_id_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid);
    bool (*write_empty_filename)(void *,MarvelOriginalRepresentativeRef);
    bool (*actual_datetime_now)(void *,MarvelOriginalRepresentativeRef*);
    bool (*write_disposed_time_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*new_priority_receiver)(void *,const MarvelOriginalGameObjectCtorRef*,MarvelOriginalRepresentativeRef*);
    bool (*owns_priority_receiver)(void *,const MarvelOriginalGameObjectCtorRef*,MarvelOriginalRepresentativeRef);
    const MarvelOriginalCollectionStringOps*collection;
    bool (*write_render_priority)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*write_override_priority)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    const MarvelOriginalParisObjectCtorOps*base;
    bool (*actual_horizontal_flipped)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*new_children_list)(void *,MarvelOriginalRepresentativeRef*);
    bool (*actual_set_children)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*actual_set_dirty)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*empty_string)(void *,MarvelOriginalRepresentativeRef*);
    bool (*actual_set_object_type)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*actual_set_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*actual_set_mark_for_remove)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*actual_set_initial_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec3);
    bool (*actual_set_locked)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*actual_set_editor_hidden)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*actual_set_selected)(void *,MarvelOriginalRepresentativeRef,bool);
    /* Logical source boolean backing setters only; no network action. */
    bool (*actual_set_force_network_sync)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*actual_set_send_reliable)(void *,MarvelOriginalRepresentativeRef,bool);
} MarvelOriginalGameObjectCtorOps;
typedef struct MarvelOriginalGameObjectCtorBoundary {
    MarvelOriginalGameObjectCtorRef actual;
    uint32_t method,call_il,callee;
    bool disposed;
} MarvelOriginalGameObjectCtorBoundary;
typedef enum MarvelOriginalGameObjectCtorPrefixResult {
    MARVEL_ORIGINAL_GO_CTOR_UNAVAILABLE,
    MARVEL_ORIGINAL_GO_CTOR_INCOMPLETE,
    MARVEL_ORIGINAL_GO_CTOR_AWAIT_DISPOSED
} MarvelOriginalGameObjectCtorPrefixResult;
static inline bool mogoc_owned(const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalGameObjectCtorOps*o)
{return r&&o&&o->owns_constructor&&marvel_original_representative_valid(r->object)&&marvel_original_representative_valid(r->occurrence)&&o->owns_constructor(o->ctx,r);}
#define MOGOC(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mogoc_owned(r,o))
static inline bool mogoc_vec_zero(const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalGameObjectCtorOps*o,MarvelOriginalGameObjectCtorVecField field)
{
    MarvelOriginalScreenVec3 v;
    return MOGOC(vector3_zero,&v)&&MOGOC(write_vec3_field,r->object,field,v);
}
static inline bool mogoc_new_priority(const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalGameObjectCtorOps*o,MarvelOriginalRepresentativeRef*out)
{
    if(!o->collection||o->collection->setter.collection.ctx!=o->ctx||!MOGOC(new_priority_receiver,r,out)||
       !marvel_original_representative_valid(*out)||!MOGOC(owns_priority_receiver,r,*out))
        return false;
    return marvel_original_render_priority_id_ctor(*out,o->collection,false,(MarvelOriginalCollectionValue){0})==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&
       mogoc_owned(r,o)&&MOGOC(owns_priority_receiver,r,*out);
}
/* #9330 logical ctor IL0000–00f3. Actual #9358 Dispose setter has
 * UnlinkAllMessages/Scene/Creator/DateTime operations; deliberately
 * retain next-call boundary only, no actor or scene lifecycle execution. */
static inline MarvelOriginalGameObjectCtorPrefixResult marvel_original_game_object_construct_prefix(
    const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalGameObjectCtorOps*o,MarvelOriginalGameObjectCtorBoundary*out)
{
    if(!out||!mogoc_owned(r,o))return MARVEL_ORIGINAL_GO_CTOR_UNAVAILABLE;
    MarvelOriginalRepresentativeRef v={0};MarvelOriginalScreenVec2 v2;MarvelOriginalScreenVec3 v3;MarvelOriginalGroupGuid guid;
    if(!MOGOC(write_active_field,r->object,true)||!MOGOC(write_start_active_field,r->object,true)||
       !mogoc_vec_zero(r,o,MARVEL_ORIGINAL_GO_CTOR_LINK_OFFSET)||!mogoc_vec_zero(r,o,MARVEL_ORIGINAL_GO_CTOR_LINK_PREVIOUS)||
       !mogoc_vec_zero(r,o,MARVEL_ORIGINAL_GO_CTOR_POSITION)||!mogoc_vec_zero(r,o,MARVEL_ORIGINAL_GO_CTOR_INITIAL_POSITION)||
       !MOGOC(new_hits_processed_dictionary,&v)||!marvel_original_representative_valid(v)||!MOGOC(write_hits_processed,r->object,v)||
       !MOGOC(vector2_zero,&v2)||!MOGOC(write_sector_pos,r->object,v2)||
       !MOGOC(source_new_guid,&guid)||!MOGOC(write_id_field,r->object,guid)||
       !MOGOC(write_empty_filename,r->object)||!MOGOC(actual_datetime_now,&v)||!marvel_original_representative_valid(v)||
       !MOGOC(write_disposed_time_field,r->object,v)||
       !mogoc_new_priority(r,o,&v)||!MOGOC(write_render_priority,r->object,v)||
       !mogoc_new_priority(r,o,&v)||!MOGOC(write_override_priority,r->object,v)||
       !o->base||o->base->ctx!=o->ctx||marvel_original_paris_object_construct(r,o->base)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!mogoc_owned(r,o)||
       !MOGOC(actual_horizontal_flipped,r->object,false)||!MOGOC(new_children_list,&v)||!marvel_original_representative_valid(v)||
       !MOGOC(actual_set_children,r->object,v)||!MOGOC(actual_set_dirty,r->object,false)||
       !MOGOC(empty_string,&v)||!marvel_original_representative_valid(v)||!MOGOC(actual_set_object_type,r->object,v)||
       !MOGOC(empty_string,&v)||!marvel_original_representative_valid(v)||!MOGOC(actual_set_name,r->object,v)||
       !MOGOC(actual_set_mark_for_remove,r->object,false)||!MOGOC(vector3_zero,&v3)||!MOGOC(actual_set_initial_position,r->object,v3)||
       !MOGOC(actual_set_locked,r->object,false)||!MOGOC(actual_set_editor_hidden,r->object,false)||!MOGOC(actual_set_selected,r->object,false)||
       !MOGOC(actual_set_force_network_sync,r->object,true)||!MOGOC(actual_set_send_reliable,r->object,false))
        return MARVEL_ORIGINAL_GO_CTOR_INCOMPLETE;
    *out=(MarvelOriginalGameObjectCtorBoundary){*r,9330u,0xf3u,9358u,true};
    return MARVEL_ORIGINAL_GO_CTOR_AWAIT_DISPOSED;
}
#undef MOGOC
#endif
