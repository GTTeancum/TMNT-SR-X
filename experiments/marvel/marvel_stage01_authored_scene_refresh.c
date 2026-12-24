#include "marvel_stage01_authored_scene_refresh.h"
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
bool marvel_stage01_class_local_scope_refresh_before_reset(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    MarvelStage01ClassLocalScope*s=u;size_t ordinal;
    if(!s||s->proof!=p||s->failed||!s->reset_active||!s->entered_loading||!gContextLoading||
       s->authored_scene_refreshes>=s->expected_class_count||
       !marvel_stage01_source_registry_refresh_authored(&s->registry,b,&ordinal)||
       (s->authored_scene_refreshes&&ordinal>=s->last_scene_refresh_ordinal)){if(s)s->failed=true;return false;}
    ++s->authored_scene_refreshes;s->last_scene_refresh_ordinal=ordinal;return true;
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
bool marvel_stage01_class_local_scope_refresh_texture(MarvelStage01ClassLocalScope*s,size_t ordinal)
{
    if(!s||s->failed||!s->reset_active||!s->entered_loading||!gContextLoading||s->texture_scene_refreshes>=5||
       !marvel_stage01_source_registry_refresh_texture(&s->registry,ordinal)||
       (s->texture_scene_refreshes&&ordinal>=s->last_texture_refresh_ordinal)){if(s)s->failed=true;return false;}
    ++s->texture_scene_refreshes;s->last_texture_refresh_ordinal=ordinal;return true;
}
