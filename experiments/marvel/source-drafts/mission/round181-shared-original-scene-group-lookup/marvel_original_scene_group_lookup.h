#ifndef MARVEL_ORIGINAL_SCENE_GROUP_LOOKUP_H
#define MARVEL_ORIGINAL_SCENE_GROUP_LOOKUP_H
#include "marvel_original_scene_object_lookup.h"
#include "marvel_original_collection_id.h"
typedef struct MarvelOriginalSceneGroupLookupOps {
    MarvelOriginalSceneObjectLookupOps shared;
    bool (*get_groups)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_group_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
} MarvelOriginalSceneGroupLookupOps;
static inline MarvelOriginalRepresentativeResult marvel_original_scene_get_group_by_name(MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneGroupLookupOps *o,MarvelOriginalRepresentativeRef name,MarvelOriginalRepresentativeRef *out)
{
    if(!o||!out||!marvel_original_scene_object_lookup_owned(scene,&o->shared)||!marvel_original_representative_nullable(name))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalSceneObjectLookupOps *s=&o->shared;void *ctx=s->ctx;
    MarvelOriginalRepresentativeRef groups={0},e={0},match={0};bool complete=false;
    if(!o->get_groups||!o->get_groups(ctx,scene,&groups)||!s->owns_scene(ctx,scene)||!marvel_original_representative_valid(groups)||!s->get_enumerator||!s->dispose||!s->get_enumerator(ctx,groups,&e)||!s->owns_scene(ctx,scene)||!marvel_original_representative_valid(e))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(;;){
        bool more,equal;MarvelOriginalRepresentativeRef group={0},actual_name={0};
        if(!s->move_next||!s->move_next(ctx,e,&more)||!s->owns_scene(ctx,scene))break;
        if(!more){complete=true;break;}
        if(!s->get_current||!s->get_current(ctx,e,&group)||!s->owns_scene(ctx,scene)||!marvel_original_representative_valid(group)||!o->get_group_name||!o->get_group_name(ctx,group,&actual_name)||!s->owns_scene(ctx,scene)||!marvel_original_representative_nullable(actual_name)||!s->string_equal||!s->string_equal(ctx,actual_name,name,&equal)||!s->owns_scene(ctx,scene))break;
        if(equal){match=group;complete=true;break;}
    }
    if(!s->owns_scene(ctx,scene)||!s->dispose(ctx,e)||!s->owns_scene(ctx,scene)||!complete)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=match;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
typedef struct MarvelOriginalGroupIdLookupOps {
    MarvelOriginalSceneGroupLookupOps scene;
    bool (*owns_group_id)(void *,MarvelOriginalRepresentativeRef);
    bool (*source_is_empty)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*read_cached_group)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_active_scene)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*write_cached_group)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalGroupIdLookupOps;
static inline MarvelOriginalRepresentativeResult marvel_original_group_id_get_group_source(MarvelOriginalRepresentativeRef id,const MarvelOriginalGroupIdLookupOps *o,const MarvelOriginalCollectionIdEmptyOps *empty_ops,MarvelOriginalRepresentativeRef *out)
{
    if(!o||!out||!o->owns_group_id||!marvel_original_representative_valid(id)||!o->owns_group_id(o->scene.shared.ctx,id))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    void *ctx=o->scene.shared.ctx;bool empty;MarvelOriginalRepresentativeRef group={0};
    if(empty_ops){
        MarvelOriginalRepresentativeResult status=marvel_original_collection_id_is_empty(id,empty_ops,&empty);
        if(status!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)return status;
        if(!o->owns_group_id(ctx,id))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }else if(!o->source_is_empty||!o->source_is_empty(ctx,id,&empty)||!o->owns_group_id(ctx,id))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(empty){*out=group;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!o->read_cached_group||!o->read_cached_group(ctx,id,&group)||!o->owns_group_id(ctx,id)||!marvel_original_representative_nullable(group))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!group.object){
        MarvelOriginalRepresentativeRef scene={0},name={0};
        if(!o->get_active_scene||!o->get_active_scene(ctx,&scene)||!o->owns_group_id(ctx,id)||!marvel_original_representative_nullable(scene)||!o->get_id||!o->get_id(ctx,id,&name)||!o->owns_group_id(ctx,id)||!marvel_original_representative_nullable(name))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(marvel_original_scene_get_group_by_name(scene,&o->scene,name,&group)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!o->owns_group_id(ctx,id)||!o->write_cached_group||!o->write_cached_group(ctx,id,group)||!o->owns_group_id(ctx,id))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    if(!o->read_cached_group(ctx,id,&group)||!o->owns_group_id(ctx,id)||!marvel_original_representative_nullable(group))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=group;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_group_id_get_group(MarvelOriginalRepresentativeRef id,const MarvelOriginalGroupIdLookupOps *o,MarvelOriginalRepresentativeRef *out)
{
    return marvel_original_group_id_get_group_source(id,o,NULL,out);
}
static inline MarvelOriginalRepresentativeResult marvel_original_group_id_get_group_composed(MarvelOriginalRepresentativeRef id,const MarvelOriginalGroupIdLookupOps *o,const MarvelOriginalCollectionIdEmptyOps *empty_ops,MarvelOriginalRepresentativeRef *out)
{
    if(!o||!empty_ops||!out||!marvel_original_representative_valid(id)||empty_ops->ctx!=o->scene.shared.ctx||!o->owns_group_id||!empty_ops->owns_collection_id||!o->owns_group_id(o->scene.shared.ctx,id)||!empty_ops->owns_collection_id(empty_ops->ctx,id))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return marvel_original_group_id_get_group_source(id,o,empty_ops,out);
}
#endif
