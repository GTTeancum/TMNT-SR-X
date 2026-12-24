#include "marvel_stage01_class_camblocks.h"
#include "marvel_stage01_camera_group_writer.h"
#include "camera_handoff.h"
#include <string.h>
#include <math.h>
static bool fail(MarvelStage01ClassCamBlocks*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01ClassCamBlocks*o,const MarvelStage01ClassAdmissionProof*p)
{return o&&o->prepared&&!o->failed&&p&&o->proof==p&&p->prepared&&!p->failed&&p->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&o->registry->class_proof==p;}
static const LvlObject* rows(const MarvelStage01ClassAdmissionProof*p)
{return (const LvlObject*)((const uint8_t*)p->profile.header+p->profile.header->objectsOffset);}
static MarvelStage01ClassCamBlock*entry(const MarvelStage01ClassCamBlocks*o,const SceneObject*b)
{if(o&&b)for(size_t i=0;i<o->count;++i)if(&o->blocks[i].body.obj==b)return (MarvelStage01ClassCamBlock*)o->blocks+i;return NULL;}
static bool member(const MarvelStage01ClassCamBlocks*o,const MarvelStage01ClassCamBlock*b)
{
    const MarvelStage01SourceRegistryRow*r=NULL;
    return b&&live(o,o->proof)&&marvel_stage01_source_registry_find_body(o->registry,&b->body.obj,&r)&&
      r&&r->source==b->source&&r->native_row==b->row&&r->member_id==o->proof->receipts[b->emitted].actor_id&&!r->external&&!r->pooled;
}
bool marvel_stage01_class_camblocks_prepare(MarvelStage01ClassCamBlocks*o,MarvelStage01ClassLocalScope*s,const MarvelStage01ClassCamBlockOps*ops)
{
    if(!o||o->prepared||!s||!s->prepared||s->init_active||!ops||!ops->read_engine_geometry||!ops->read_original_difficulty_inputs||
       !ops->read_original_authority||!ops->set_original_active||!ops->send_original_message)return false;
    const MarvelStage01ClassAdmissionProof*p=s->proof;const LvlHeader*h=p->profile.header;const MarvelStage01TypedCatalog*c=p->plan.catalog;
    if(h->camBlockCount!=16||h->groupCount!=c->group_count||h->groupMemberCount!=c->member_count||h->waveCount!=175)return false;
    const uint8_t*raw=(const uint8_t*)h;o->proof=s->proof;o->registry=&s->registry;o->common=s->common;o->ops=ops;
    o->groups=(LevelGroups){(const LvlGroup*)(raw+h->groupsOffset),(const int32_t*)(raw+h->groupMembersOffset),(int)h->groupCount};
    for(size_t i=0;i<c->group_count;++i){const MarvelStage01TypedGroup*g=c->groups+i;const LvlGroup*v=o->groups.groups+i;
       if((size_t)v->firstMember!=g->first_member||(size_t)v->memberCount!=g->member_count)return fail(o);
       for(size_t j=0;j<g->member_count;++j){int32_t e=o->groups.members[g->first_member+j];
          if(e<0||e>=412||memcmp(p->joins[e].source_guid.identity,c->members[g->first_member+j].identity,16))return fail(o);}}
    o->prepared=true;return true;
}
static bool compare_waves(const MarvelStage01ClassCamBlocks*o,const MarvelStage01ClassCamBlock*b,bool end)
{
    MarvelStage01AuthoredWave source[CAMBLOCK_MAX_WAVES];size_t n=0;
    const CamBlock*a=&b->body;const LvlWave*v=end?a->endBlocks:a->waves;
    if(!marvel_stage01_wave_source(o->proof->plan.catalog,(size_t)(b->source-o->proof->plan.catalog->objects),end,source,CAMBLOCK_MAX_WAVES,&n)||
       n!=(size_t)(end?a->data->endBlockCount:a->data->waveCount))return false;
    for(size_t j=0;j<n;++j){
        if(source[j].group_ordinal==SIZE_MAX||source[j].group_ordinal!=(size_t)v[j].group||source[j].start_active!=!!v[j].startActive)return false;
        if(!end&&(source[j].difficulty!=v[j].availableDifficulty||source[j].delay!=v[j].delayToNextWave||source[j].enemy_threshold!=v[j].enemyThresholdToNextWave))return false;}
    return true;
}
bool marvel_stage01_class_camblocks_construct(void*u,MarvelStage01ClassAdmissionProof*p,size_t i,const LvlObject*row,SceneObject**out)
{
    MarvelStage01ClassCamBlocks*o=u;if(!live(o,p)||i>=412||row!=rows(p)+i||!out||row->kind!=LVL_OBJ_CAMBLOCK||o->count>=16)return false;
    const MarvelStage01TypedActor*a=p->plan.catalog->objects+p->joins[i].source_ordinal;
    const LvlHeader*h=p->profile.header;const uint8_t*raw=(const uint8_t*)h;
    if(a->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK||row->data<0||(uint32_t)row->data>=h->camBlockCount)return fail(o);
    const LvlCamBlock*data=(const LvlCamBlock*)(raw+h->camBlocksOffset)+row->data;
    if(data->firstWave<0||data->waveCount<0||(size_t)data->firstWave+(size_t)data->waveCount>h->waveCount||
       data->firstEndBlock<0||data->endBlockCount<0||(size_t)data->firstEndBlock+(size_t)data->endBlockCount>h->endBlockCount||data->introWave!=-1)return fail(o);
    MarvelStage01ClassCamBlock*b=o->blocks+o->count;
    if(!p->generation_serial||*p->generation_serial==UINT64_MAX)return fail(o);
    b->source=a;b->row=row;b->emitted=i;b->current=b->previous=255;b->allocation_generation=++*p->generation_serial;
    if(!camBlockPrepareOriginalShell(&b->body,data,(const LvlWave*)(raw+h->wavesOffset)+data->firstWave,
       (const LvlWave*)(raw+h->endBlocksOffset)+data->firstEndBlock,&o->groups,row,p->room.scene)||
       !compare_waves(o,b,false)||!compare_waves(o,b,true))return fail(o);
    ++o->count;*out=&b->body.obj;return true;
}
bool marvel_stage01_class_camblocks_owns_shell(void*u,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*row,const SceneObject*body)
{
    MarvelStage01ClassCamBlocks*o=u;MarvelStage01ClassCamBlock*b=entry(o,body);
    return live(o,p)&&b&&b->row==row&&b->source==a&&j==p->joins+b->emitted&&!body->initialized;
}
static bool geometry(MarvelStage01ClassCamBlocks*o,MarvelStage01ClassCamBlock*b)
{
    const MarvelStage01TypedCatalog*c=o->proof->plan.catalog;const MarvelStage01TypedActor*source=NULL;
    for(size_t i=0;i<c->object_count;++i)if(c->objects[i].type==MARVEL_COOKED_STAGE_WAYPOINTS){if(source)return false;source=c->objects+i;}
    SceneObject*body=NULL;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!source||!marvel_stage01_source_registry_read(o->registry,source->common.id,&body)||!body||body->kind!=OBJ_MARVEL_WAYPOINT_CONTAINER||
       !marvel_stage01_source_registry_find_body(o->registry,body,&r)||!r||r->source!=source)return false;
    const MarvelStage01NativeSceneRole*w=(const MarvelStage01NativeSceneRole*)body;
    if(!marvel_stage01_native_scene_role_member(w,o->proof->room.scene,&o->proof->room.identities,r->member_id)||w->waypoint_count!=2)return false;
    int width,height;if(!o->ops->read_engine_geometry(o->ops->ctx,&width,&height)||width<=0||height<=0)return false;
    /* Original WaypointContainer.GetClosestPos consumes the authored
     * WaypointInfo.Position as world coordinates, no container addition. */
    if(!marvel_stage01_native_waypoint_matches_camera(w,o->proof->room.scene->camera))return false;
    MarvelCameraPath path={w->waypoints[0].xy[0],w->waypoints[1].xy[0],w->waypoints[0].xy[1],width,height};
    if(w->waypoints[1].xy[1]!=path.path_y)return false;
    const LvlCamBlock*d=b->body.data;MarvelCameraBlockGeometry g;const Vec3 at=b->body.obj.pos;
    if(!marvel_camera_geometry(path,(int)at.x,(int)at.y,d->zone.x,d->zone.y,d->zone.w,d->zone.h,d->triggerPoint,&g)||
       g.trigger_ratio!=d->pathPosRatio||g.path_min!=d->pathMin||g.path_max!=d->pathMax)return false;
    b->waypoints=w;return true;
}
bool marvel_stage01_class_camblocks_owns_init(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*body)
{MarvelStage01ClassCamBlocks*o=u;return live(o,p)&&member(o,entry(o,body))&&!body->initialized;}
static bool external_owns(void*u,const SceneObject*body,MarvelSceneIdentity id,uint64_t allocation)
{MarvelStage01ClassCamBlocks*o=u;const MarvelStage01ClassCamBlock*b=entry(o,body);return member(o,b)&&b->member==id&&b->allocation_generation==allocation&&body->initialized;}
static bool external_focus(void*u,const SceneObject*body,bool*out)
{MarvelStage01ClassCamBlocks*o=u;const MarvelStage01ClassCamBlock*b=entry(o,body);if(!member(o,b)||!out)return false;*out=b->base.has_focus;return true;}
static bool external_process(void*u,SceneObject*body,SceneObject*sender,int32_t id,const void*payload)
{
    (void)sender;(void)payload;MarvelStage01ClassCamBlocks*o=u;const MarvelStage01ClassCamBlock*b=entry(o,body);MarvelCommonContext c;
    /* Source CamBlock inherits RemoteRole literal0; source #67/#68 gate RemoteRole==1. */
    return member(o,b)&&marvel_stage01_product_common_read_context(o->common,&c)&&!c.network_connected&&(id==67||id==68);
}
bool marvel_stage01_class_camblocks_init(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*body)
{
    MarvelStage01ClassCamBlocks*o=u;MarvelStage01ClassCamBlock*b=entry(o,body);
    if(!marvel_stage01_class_camblocks_owns_init(o,p,body)||!marvel_stage01_plain_role_base_init(body,&b->base))return fail(o);
    b->member=p->receipts[b->emitted].actor_id;
    b->receiver=(MarvelProductExternalReceiver){.ctx=o,.body=body,.member=b->member,.allocation=b->allocation_generation,
       .room_generation=p->room.room_generation,.owns=external_owns,.has_focus=external_focus,.process=external_process};
    if(!marvel_stage01_product_common_link_external(o->common,&b->receiver,67)||!marvel_stage01_product_common_link_external(o->common,&b->receiver,68))return fail(o);
    if(marvel_stage01_typed_scalar(p->plan.catalog,b->source,"CameraBlockTrigger","WavesFor1Player"))return fail(o);
    b->state_count=4;if(!geometry(o,b))return fail(o);b->init_done=true;return true;
}
bool marvel_stage01_class_camblocks_verify_init(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*body)
{MarvelStage01ClassCamBlocks*o=u;const MarvelStage01ClassCamBlock*b=entry(o,body);return live(o,p)&&member(o,b)&&body->initialized&&b->init_done&&b->state_count==4&&b->base.has_focus;}
bool marvel_stage01_class_camblocks_reset(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*body)
{
    MarvelStage01ClassCamBlocks*o=u;MarvelStage01ClassCamBlock*b=entry(o,body);
    if(!marvel_stage01_class_camblocks_verify_init(o,p,body)||b->reset_done||!marvel_stage01_plain_role_base_reset(body,&b->base,p->room.scene)||!geometry(o,b))return fail(o);
    const CamBlock*a=&b->body;
    /* Original repeated overlapping groups require real clone pools;
     * genuine Stage01 source has zero, otherwise refuse. */
    for(int i=0;i<a->data->waveCount;++i)for(int j=i+1;j<a->data->waveCount;++j)
        if(a->waves[i].group==a->waves[j].group&&(a->waves[i].availableDifficulty&a->waves[j].availableDifficulty))return fail(o);
    b->body.hasPlayedIntroWave=false;b->body.state=CAMBLOCK_IDLE;b->current=CAMBLOCK_IDLE;b->previous=255;b->changed=true;b->reset_done=true;
    return true;
}
bool marvel_stage01_class_camblocks_verify_reset(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*body)
{MarvelStage01ClassCamBlocks*o=u;const MarvelStage01ClassCamBlock*b=entry(o,body);return marvel_stage01_class_camblocks_verify_init(o,p,body)&&b->reset_done&&b->current==CAMBLOCK_IDLE&&b->body.state==CAMBLOCK_IDLE&&b->previous==255&&b->changed&&body->active==body->startActive;}
static bool group_visit(MarvelStage01ClassCamBlocks*o,MarvelStage01ClassCamBlock*b,int32_t group,bool active,bool end)
{
    const MarvelStage01TypedCatalog*c=o->proof->plan.catalog;
    if(group<0||(size_t)group>=c->group_count)return false;
    const MarvelStage01TypedGroup*g=c->groups+group;
    for(size_t i=0;i<g->member_count;++i){SceneObject*body=NULL;const MarvelStage01SourceRegistryRow*r=NULL;
      if(!marvel_stage01_source_registry_read(o->registry,c->members[g->first_member+i],&body))return false;
      if(!body)continue;
      if(!marvel_stage01_source_registry_find_body(o->registry,body,&r)||!r||!r->source)return false;
      bool state=!end&&body->kind==OBJ_BREAKABLE?body->startActive:active;
      /* Exact ResetWave only writes Active and StartActive when the
       * effective flag is false. A true wave does not reactivate an
       * already disabled source actor. EndOfBlock always writes Active,
       * does not change StartActive, and sends only when now active. */
      if(end){if(!o->ops->set_original_active(o->ops->ctx,body,state))return false;}
      else if(!state){if(!o->ops->set_original_active(o->ops->ctx,body,false))return false;body->startActive=false;}
      if((!end||body->active)&&!o->ops->send_original_message(o->ops->ctx,&b->body.obj,body,35))return false;
    }
    return true;
}
bool marvel_stage01_class_camblock_post_reset(MarvelStage01ClassCamBlocks*o,SceneObject*body)
{
    MarvelStage01ClassCamBlock*b=entry(o,body);
    if(!b||!marvel_stage01_class_camblocks_verify_reset(o,o->proof,body)||b->post_reset_done)return fail(o);
    bool authority=false,custom=false;size_t n=0;int max=0;int32_t value=0;
    if(!o->ops->read_original_authority(o->ops->ctx,body,&authority)||!authority||
       !o->ops->read_original_difficulty_inputs(o->ops->ctx,&n,&max,&custom,&value)||max<0||n>INT32_MAX)return fail(o);
    int count=(int)n>max?max:(int)n;int difficulty=count<=1?1:count<=3?2:4;
    if(custom&&value>=1&&value<=3)difficulty=1<<(value-1);
    CamBlock*a=&b->body;a->contentCount=0;a->currentWaveIndex=0;a->difficulty=difficulty;
    for(int i=0;i<a->data->waveCount;++i){const LvlWave*v=a->waves+i;a->disabled[i]=false;
      if(v->startActive&&!(v->availableDifficulty&difficulty)){a->disabled[i]=true;bool duplicate=false;
        for(int j=0;j<a->data->waveCount;++j)if(i!=j&&a->waves[j].group==v->group)duplicate=true;
        if(duplicate)continue;}
      if(!group_visit(o,b,v->group,v->startActive&&!a->disabled[i]&&!a->debugDisabled,false))return fail(o);}
    for(int i=0;i<a->data->endBlockCount;++i)if(!group_visit(o,b,a->endBlocks[i].group,a->endBlocks[i].startActive,true))return fail(o);
    b->post_reset_done=true;return true;
}
