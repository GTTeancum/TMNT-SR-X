#include "marvel_stage01_source_reset_registry.h"
#include <string.h>
static bool fail(MarvelStage01SourceRegistry*r){if(r)r->failed=true;return false;}
bool marvel_stage01_source_registry_refresh_authored(MarvelStage01SourceRegistry*r,SceneObject*b,size_t*out)
{
    const MarvelStage01SourceRegistryRow*found=NULL;
    if(!r||!out||!b||(!r->class_proof&&(!r->room||r->room->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED))||!b->initialized||b->disposed||b->pooled||b->transient||
       !marvel_stage01_source_registry_active_scene(r,r->room->scene)||
       !marvel_stage01_source_registry_find_body(r,b,&found)||!found||found->texture||found->external||found->pooled||found->pending||!found->source)return fail(r);
    const MarvelStage01TypedCatalog*c=r->room->plan->catalog;
    size_t ordinal=SIZE_MAX;for(size_t i=0;i<c->object_count;++i)if(found->source==c->objects+i){ordinal=i;break;}
    if(ordinal==SIZE_MAX||memcmp(found->id.identity,found->source->common.id.identity,16))return fail(r);
    /* Source actual setter: old Scene exists, Unregister(false) removes
     * its source dictionary ID, writes same actual Scene, Register
     * inserts same ID. The native member/room/pose ownership proved by
     * find_body is unchanged, so preserve actual physical incarnation. */
    const size_t index=(size_t)(found-r->rows);MarvelStage01SourceRegistryRow row=*found;
    if(index>=r->count)return fail(r);
    memmove(r->rows+index,r->rows+index+1,(r->count-index-1)*sizeof *r->rows);--r->count;
    for(size_t k=0;k<r->count;++k)if(!memcmp(r->rows[k].id.identity,row.id.identity,16))return fail(r);
    r->rows[r->count++]=row;
    const MarvelStage01SourceRegistryRow*again=NULL;
    if(!marvel_stage01_source_registry_find_body(r,b,&again)||!again||again->source!=row.source||again->member_id!=row.member_id||again->native_row!=row.native_row)return fail(r);
    *out=ordinal;return true;
}
bool marvel_stage01_source_registry_refresh_texture(MarvelStage01SourceRegistry*r,size_t i)
{
    if(!r||(!r->class_proof&&(!r->room||r->room->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED))||!marvel_stage01_source_registry_active_scene(r,r->room->scene)||i>=r->room->plan->catalog->object_count)return fail(r);
    const MarvelStage01TypedActor*a=r->room->plan->catalog->objects+i;
    if(!a->is_texture||!r->owns_static_texture(r->texture_ctx,r->room,i,a))return fail(r);
    size_t found=SIZE_MAX;
    for(size_t k=0;k<r->count;++k)if(r->rows[k].source==a){if(found!=SIZE_MAX)return fail(r);found=k;}
    if(found==SIZE_MAX)return fail(r);
    MarvelStage01SourceRegistryRow row=r->rows[found];
    if(!row.texture||row.body||row.member_id||row.external||row.pooled||row.pending||
       memcmp(row.id.identity,a->common.id.identity,16))return fail(r);
    memmove(r->rows+found,r->rows+found+1,(r->count-found-1)*sizeof *r->rows);--r->count;
    for(size_t k=0;k<r->count;++k)if(!memcmp(r->rows[k].id.identity,row.id.identity,16))return fail(r);
    r->rows[r->count++]=row;return true;
}
static bool product_fail(MarvelStage01ProductResetRegistryOwner*o){if(o)o->failed=true;return false;}
bool marvel_stage01_product_reset_registry_prepare(MarvelStage01ProductResetRegistryOwner*o,MarvelStage01RoomOwner*r,MarvelStage01SourceRegistry*s)
{
    if(!o||o->prepared||!r||!s||!s->prepared||s->room!=r||s->class_proof||r->failed||!r->selection_observed||
       !r->selection.original_story_handoff||!r->scene_id||r->receipt_count!=412||!r->scene||!r->room_generation||
       (r->phase!=MARVEL_STAGE01_ROOM_FACTORY_BOUND&&r->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED))return false;
    *o=(MarvelStage01ProductResetRegistryOwner){.room=r,.registry=s,.room_generation=r->room_generation,.prepared=true};return true;
}
bool marvel_stage01_product_reset_registry_visit(void*u,MarvelStage01RoomOwner*r,size_t ordinal,const MarvelStage01TypedActor*a,SceneObject*b,MarvelSceneIdentity id)
{
    MarvelStage01ProductResetRegistryOwner*o=u;
    if(!o||!o->prepared||o->failed||!r||r!=o->room||r->failed||r->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||
       r->room_generation!=o->room_generation||!r->scene_id||o->registry->room!=r||o->registry->class_proof||
       !marvel_stage01_source_registry_active_scene(o->registry,r->scene)||o->visits>=417||ordinal!=416-o->visits||
       r->plan->catalog->object_count!=417||a!=r->plan->catalog->objects+ordinal)return product_fail(o);
    if(!o->visits){if(o->registry_generation&&o->registry_generation!=o->registry->generation)return product_fail(o);
       o->registry_generation=o->registry->generation;}
    if(o->registry_generation!=o->registry->generation)return product_fail(o);
    if(a->is_texture){
       if(b||id||!marvel_stage01_source_registry_refresh_texture(o->registry,ordinal))return product_fail(o);
       ++o->textures;
    }else{
       const MarvelStage01SourceRegistryRow*v=NULL;size_t actual=SIZE_MAX;
       if(!b||!id||!marvel_stage01_source_registry_find_body(o->registry,b,&v)||!v||v->member_id!=id||v->source!=a||
          !marvel_stage01_source_registry_refresh_authored(o->registry,b,&actual)||actual!=ordinal)return product_fail(o);
       ++o->actors;
    }
    ++o->visits;if(o->visits==417)++o->reset_visits;return true;
}
bool marvel_stage01_product_reset_registry_complete(const MarvelStage01ProductResetRegistryOwner*o)
{
    return o&&o->prepared&&!o->failed&&o->room->room_generation==o->room_generation&&o->visits==417&&o->actors==412&&o->textures==5&&o->reset_visits==((o->room->repeated_reset_running||o->room->original_scene_reset_visits==2)?2u:1u)&&
       o->registry_generation==o->registry->generation&&
       marvel_stage01_source_registry_ready(o->registry);
}

bool marvel_stage01_product_reset_registry_begin_repeat(MarvelStage01ProductResetRegistryOwner*o,void*ctx,bool(*owns)(void*,const MarvelStage01RoomOwner*,unsigned))
{
    if(!o||!o->prepared||o->failed||!o->room->repeated_reset_running||o->room->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||
       o->room->original_scene_reset_visits!=1||o->reset_visits!=1||o->visits!=417||o->actors!=412||o->textures!=5||
       o->registry_generation==o->registry->generation||!marvel_stage01_source_registry_ready(o->registry)||
       !ctx||!owns||!owns(ctx,o->room,2))return false;
    o->first_visits=o->visits;o->visits=o->actors=o->textures=0;
    o->registry_generation=o->registry->generation;return true;
}
