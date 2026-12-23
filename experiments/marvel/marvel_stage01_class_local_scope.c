#include "marvel_stage01_class_local_scope.h"
#include <string.h>
static bool fail(MarvelStage01ClassLocalScope*s){if(s)s->failed=true;return false;}
static bool camera_origin(const MarvelStage01ClassLocalScope*s)
{
    if(!s||!s->proof||!s->proof->prepared||!s->proof->stage||!s->proof->stage->hdr||
       !s->proof->stage->path||!s->proof->room.scene||!s->camera||s->proof->room.scene->camera!=s->camera||
       !s->camera_source||!s->camera->forceReset||s->camera->blocked||s->camera->takenOver||
       s->camera_source!=s->proof->plan.catalog->objects+15||s->camera_source->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA||
       s->camera_source->common.x!=0||s->camera_source->common.y!=0||s->camera_source->common.z!=0||
       !s->camera_source->common.starts_active||!marvel_cooked_string_equals(s->camera_source->common.name,"BeatEmUpCamera")||
       s->camera->x!=s->camera_source->common.x||s->camera->y!=s->camera_source->common.y)return false;
    const Stage*stage=s->proof->stage;const StageCamera*c=s->camera;
    if(c->waypointCount!=stage->hdr->pathCount||c->waypointCount!=2||
       c->mapW!=(float)(stage->hdr->hmWidth*stage->hdr->hmTileSize)||
       c->mapH!=(float)(stage->hdr->hmHeight*stage->hdr->hmTileSize))return false;
    for(int i=0;i<c->waypointCount;++i)
        if(c->waypoints[i][0]!=stage->path[i*2]||c->waypoints[i][1]!=stage->path[i*2+1])return false;
    return true;
}
static bool owns_scope(const void*ctx,const MarvelStage01RoomOwner*r,uint64_t token,bool entering)
{
    const MarvelStage01ClassLocalScope*s=ctx;
    if(!s||!s->prepared||s->failed||!s->proof||!s->proof->prepared||s->proof->failed||r!=&s->proof->room||
       r->phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF||r->scene_id||r->failed||r->scene->started||
       !token||token!=s->token||r->scene->nativeMembership!=&r->membership||r->membership.fault||
       r->scene->attacks!=&s->proof->attacks->list||!marvel_native_attack_owner_still_live(s->proof->attacks)||
       !camera_origin(s))return false;
    if(entering){
        if(s->proof->constructed!=s->expected_class_count||r->scene->objectCount!=(int)s->expected_class_count)return false;
        size_t actual=0;
        for(size_t i=0;i<412;++i)if(s->proof->receipts[i].actor_id){
            SceneObject*body=NULL;
            if(!marvel_scene_identity_resolve(&r->identities,s->proof->receipts[i].actor_id,&body)||!body)return false;
            ++actual;
        }
        if(actual!=s->expected_class_count)return false;
    }
    return true;
}
static bool read_active(void*ctx,const MarvelStage01ClassAdmissionProof*p,const Scene**scene,uint64_t*generation)
{
    MarvelStage01ClassLocalScope*s=ctx;MarvelCommonContext actual;
    if(!s||p!=s->proof||!scene||!generation||!s->common||
       !marvel_stage01_product_common_read_context(s->common,&actual)||actual.active_scene!=p->room.scene||
       actual.room_generation!=p->room.room_generation)return false;
    *scene=actual.active_scene;*generation=actual.room_generation;return true;
}
bool marvel_stage01_class_local_scope_prepare(MarvelStage01ClassLocalScope*s,MarvelStage01ClassAdmissionProof*p,
    MarvelStage01ProductCommonOwner*common,MarvelStage01SourceRegistryRow*rows,size_t cap,size_t count,uint64_t*serial,
    void*texture_ctx,bool(*owns_texture)(void*,const MarvelStage01RoomOwner*,size_t,const MarvelStage01TypedActor*))
{
    if(!s||s->prepared||!p||!p->prepared||p->failed||p->constructed||!p->room.scene||!common||!count||
       count>412||!serial||*serial==UINT64_MAX||gContextLoading||!texture_ctx||!owns_texture)return false;
    s->proof=p;s->common=common;s->camera=p->room.scene->camera;s->camera_source=p->plan.catalog->objects+15;
    s->token=++*serial;s->expected_class_count=count;s->prepared=true;s->old_loading=gContextLoading;
    if(!camera_origin(s)||!marvel_stage01_product_common_bind_class_scene(common,&p->room,s->token,s,owns_scope)||
       !marvel_stage01_source_registry_prepare_class(&s->registry,p,rows,cap,serial,texture_ctx,owns_texture,s,read_active))return fail(s);
    return true;
}
bool marvel_stage01_class_local_scope_verify_actor_join(void*ctx,const Scene*scene,size_t index,const LvlObject*row,const SceneObject*actor)
{
    MarvelStage01ClassLocalScope*s=ctx;
    if(!s||!actor||!row||index>=412||!marvel_stage01_source_registry_active_scene(&s->registry,scene))return false;
    const MarvelStage01ClassAdmissionProof*p=s->proof;
    const MarvelStage01ActorReceipt*actual=p->receipts+index;
    const MarvelStage01ActorJoin*j=p->joins+index;
    const MarvelStage01SourceRegistryRow*reg=NULL;
    SceneObject*live=NULL;
    return actual->actor_id&&actual->admitted_row==row&&
       marvel_scene_identity_resolve(&p->room.identities,actual->actor_id,&live)&&live==actor&&
       marvel_stage01_source_registry_find_body(&s->registry,actor,&reg)&&reg->member_id==actual->actor_id&&
       reg->native_row==row&&reg->source==p->plan.catalog->objects+j->source_ordinal&&
       !memcmp(reg->id.identity,j->source_guid.identity,16);
}
bool marvel_stage01_class_local_scope_begin_init(void*ctx,MarvelStage01ClassAdmissionProof*p)
{
    MarvelStage01ClassLocalScope*s=ctx;
    if(!s||p!=s->proof||s->init_active||s->failed||gContextLoading!=s->old_loading||
       !owns_scope(s,&p->room,s->token,true))return fail(s);
    /* Original local source loading scope: no acceptance/selection.
     * Actual native audio gate observes this same global state. */
    gContextLoading=true;s->entered_loading=true;
    if(!marvel_stage01_product_common_class_scene_loading(s->common,true)||
       !marvel_stage01_product_common_class_scene_active(s->common,false)||
       !marvel_stage01_source_registry_rebuild_authored(&s->registry))return fail(s);
    s->init_active=true;return true;
}
bool marvel_stage01_class_local_scope_begin_reset(void*ctx,MarvelStage01ClassAdmissionProof*p)
{
    MarvelStage01ClassLocalScope*s=ctx;
    if(!s||p!=s->proof||!s->init_active||s->reset_active||s->failed||!gContextLoading||
       p->initialized!=s->expected_class_count||!owns_scope(s,&p->room,s->token,true)||
       !marvel_stage01_product_common_class_scene_active(s->common,true)||
       !marvel_stage01_source_registry_rebuild_authored(&s->registry))return fail(s);
    s->reset_active=true;return true;
}
bool marvel_stage01_class_local_scope_visible_rect(void*ctx,const Scene*scene,Rect zone,bool*visible)
{
    (void)zone; /* actual source camera skipped while source ForceReset=true */
    MarvelStage01ClassLocalScope*s=ctx;
    if(!s||!visible||!s->reset_active||!s->init_active||!camera_origin(s)||
       !marvel_stage01_source_registry_active_scene(&s->registry,scene))return false;
    /* Exact original GameCameras has one authored camera. Native scoped
     * camera state was initialized from source and no frame or source camera
     * Reset entered; original IsVisibleOnScreen skips ForceReset camera.
     * This is not proof of later native camera actor Init/Reset/queue. */
    *visible=false;return true;
}
bool marvel_stage01_class_local_scope_verify_dynamic(void*ctx,const MarvelStage01ClassAdmissionProof*p,size_t*out)
{
    MarvelStage01ClassLocalScope*s=ctx;
    if(!s||p!=s->proof||!out||!s->reset_active||!marvel_stage01_source_registry_class_ready(&s->registry))return false;
    size_t n=0;
    for(size_t i=0;i<s->registry.count;++i)if(s->registry.rows[i].external||s->registry.rows[i].pooled)++n;
    *out=n;return true;
}
bool marvel_stage01_class_local_scope_restore_loading(MarvelStage01ClassLocalScope*s)
{
    if(!s||!s->entered_loading)return false;
    gContextLoading=s->old_loading;
    bool ok=marvel_stage01_product_common_class_scene_loading(s->common,s->old_loading);
    s->entered_loading=false;return ok;
}
