#include "marvel_stage01_class_camblocks.h"
#include "marvel_stage01_camera_group_writer.h"
#include "camera_handoff.h"
#include <string.h>
#include <math.h>
#include <float.h>
static bool fail(MarvelStage01ClassCamBlocks*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01ClassCamBlocks*o,const MarvelStage01ClassAdmissionProof*p)
{
    if(!o||!o->prepared||o->failed||!o->room||!o->header||!o->registry||!o->common||
       o->room->failed||o->room->scene==NULL||o->room->scene->nativeMembership!=&o->room->membership||
       o->room->membership.fault||o->registry->room!=o->room)return false;
    if(p)return o->proof==p&&o->room==&p->room&&p->prepared&&!p->failed&&
        p->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&o->registry->class_proof==p&&o->header==p->profile.header;
    return !o->proof&&!o->registry->class_proof&&o->room->phase>=MARVEL_STAGE01_ROOM_STAGED&&
       o->room->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&o->room->plan&&o->room->plan->admission&&
       o->room->plan->admission->admitted==o->header;
}
static const LvlObject* rows(const MarvelStage01ClassCamBlocks*o)
{return (const LvlObject*)((const uint8_t*)o->header+o->header->objectsOffset);}
static MarvelStage01ClassCamBlock*entry(const MarvelStage01ClassCamBlocks*o,const SceneObject*b)
{if(o&&b)for(size_t i=0;i<o->count;++i)if(&o->blocks[i].body.obj==b)return (MarvelStage01ClassCamBlock*)o->blocks+i;return NULL;}
static bool member(const MarvelStage01ClassCamBlocks*o,const MarvelStage01ClassCamBlock*b)
{
    const MarvelStage01SourceRegistryRow*r=NULL;
    return b&&live(o,o->proof)&&marvel_stage01_source_registry_find_body(o->registry,&b->body.obj,&r)&&
      r&&r->source==b->source&&r->native_row==b->row&&r->member_id==o->room->storage.receipts[b->emitted].actor_id&&!r->external&&!r->pooled;
}
static bool prepare(MarvelStage01ClassCamBlocks*o,MarvelStage01RoomOwner*r,const LvlHeader*h,
    MarvelStage01SourceRegistry*reg,MarvelStage01ProductCommonOwner*common,const MarvelStage01ClassCamBlockOps*ops,uint64_t*serial)
{
    if(!o||o->prepared||!r||r->failed||!r->plan||!r->plan->catalog||r->plan->join_count!=412||
       !reg||!common||!serial||!h||!ops||!ops->read_engine_geometry||!ops->read_original_difficulty_inputs||
       !ops->read_original_authority||!ops->set_original_active||!ops->send_original_message)return false;
    const MarvelStage01TypedCatalog*c=r->plan->catalog;
    if(h->camBlockCount!=16||h->groupCount!=c->group_count||h->groupMemberCount!=c->member_count||h->waveCount!=175)return false;
    const uint8_t*raw=(const uint8_t*)h;o->room=r;o->header=h;o->registry=reg;o->common=common;o->ops=ops;o->allocation_serial=serial;
    o->groups=(LevelGroups){(const LvlGroup*)(raw+h->groupsOffset),(const int32_t*)(raw+h->groupMembersOffset),(int)h->groupCount};
    for(size_t i=0;i<c->group_count;++i){const MarvelStage01TypedGroup*g=c->groups+i;const LvlGroup*v=o->groups.groups+i;
       if((size_t)v->firstMember!=g->first_member||(size_t)v->memberCount!=g->member_count)return fail(o);
       for(size_t j=0;j<g->member_count;++j){int32_t e=o->groups.members[g->first_member+j];
          if(e<0||e>=412||memcmp(r->plan->joins[e].source_guid.identity,c->members[g->first_member+j].identity,16))return fail(o);}}
    o->prepared=true;return true;
}
bool marvel_stage01_class_camblocks_prepare(MarvelStage01ClassCamBlocks*o,MarvelStage01ClassLocalScope*s,const MarvelStage01ClassCamBlockOps*ops)
{
    if(!s||!s->prepared||s->init_active||!s->proof||!o||o->prepared)return false;
    o->proof=s->proof;
    return prepare(o,&s->proof->room,s->proof->profile.header,&s->registry,s->common,ops,s->proof->generation_serial);
}
bool marvel_stage01_product_camblocks_prepare(MarvelStage01ClassCamBlocks*o,MarvelStage01RoomOwner*r,
    MarvelStage01SourceRegistry*reg,MarvelStage01ProductCommonOwner*common,const MarvelStage01ClassCamBlockOps*ops,uint64_t*serial)
{
    MarvelProductLevelView v;
    if(!o||o->proof||!r||r->phase!=MARVEL_STAGE01_ROOM_STAGED||!r->plan||!r->plan->admission||
       !reg||reg->room!=r||reg->class_proof||!common||common->class_only||
       !marvel_product_level_profile_parse(r->plan->admission->admitted,r->plan->admission->admitted_size,&v))return false;
    return prepare(o,r,v.header,reg,common,ops,serial);
}
static bool compare_waves(const MarvelStage01ClassCamBlocks*o,const MarvelStage01ClassCamBlock*b,bool end)
{
    MarvelStage01AuthoredWave source[CAMBLOCK_MAX_WAVES];size_t n=0;
    const CamBlock*a=&b->body;const LvlWave*v=end?a->endBlocks:a->waves;
    if(!marvel_stage01_wave_source(o->room->plan->catalog,(size_t)(b->source-o->room->plan->catalog->objects),end,source,CAMBLOCK_MAX_WAVES,&n)||
       n!=(size_t)(end?a->data->endBlockCount:a->data->waveCount))return false;
    for(size_t j=0;j<n;++j){
        if(source[j].group_ordinal==SIZE_MAX||source[j].group_ordinal!=(size_t)v[j].group||source[j].start_active!=!!v[j].startActive)return false;
        if(!end&&(source[j].difficulty!=v[j].availableDifficulty||source[j].delay!=v[j].delayToNextWave||source[j].enemy_threshold!=v[j].enemyThresholdToNextWave))return false;}
    return true;
}
static bool construct(MarvelStage01ClassCamBlocks*o,const MarvelStage01ClassAdmissionProof*p,size_t i,const LvlObject*row,SceneObject**out)
{
    if(!live(o,p)||i>=412||row!=rows(o)+i||!out||row->kind!=LVL_OBJ_CAMBLOCK||o->count>=16)return false;
    const MarvelStage01TypedActor*a=o->room->plan->catalog->objects+o->room->plan->joins[i].source_ordinal;
    const LvlHeader*h=o->header;const uint8_t*raw=(const uint8_t*)h;
    if(a->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK||row->data<0||(uint32_t)row->data>=h->camBlockCount)return fail(o);
    const LvlCamBlock*data=(const LvlCamBlock*)(raw+h->camBlocksOffset)+row->data;
    if(data->firstWave<0||data->waveCount<0||(size_t)data->firstWave+(size_t)data->waveCount>h->waveCount||
       data->firstEndBlock<0||data->endBlockCount<0||(size_t)data->firstEndBlock+(size_t)data->endBlockCount>h->endBlockCount||data->introWave!=-1)return fail(o);
    for(size_t n=0;n<o->count;++n)if(o->blocks[n].row==row||o->blocks[n].body.data==data)return fail(o);
    MarvelStage01ClassCamBlock*b=o->blocks+o->count;
    if(!o->allocation_serial||*o->allocation_serial==UINT64_MAX)return fail(o);
    b->source=a;b->row=row;b->emitted=i;b->current=b->previous=255;b->allocation_generation=++*o->allocation_serial;
    if(!camBlockPrepareOriginalShell(&b->body,data,(const LvlWave*)(raw+h->wavesOffset)+data->firstWave,
       (const LvlWave*)(raw+h->endBlocksOffset)+data->firstEndBlock,&o->groups,row,o->room->scene)||
       !compare_waves(o,b,false)||!compare_waves(o,b,true))return fail(o);
    ++o->count;*out=&b->body.obj;return true;
}
bool marvel_stage01_class_camblocks_construct(void*u,MarvelStage01ClassAdmissionProof*p,size_t i,const LvlObject*row,SceneObject**out)
{return p&&construct(u,p,i,row,out);}
bool marvel_stage01_class_camblocks_owns_shell(void*u,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*row,const SceneObject*body)
{
    MarvelStage01ClassCamBlocks*o=u;MarvelStage01ClassCamBlock*b=entry(o,body);
    return p&&live(o,p)&&b&&b->row==row&&b->source==a&&j==o->room->plan->joins+b->emitted&&!body->initialized;
}
bool marvel_stage01_product_camblocks_construct(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*row,SceneObject**out)
{
    MarvelStage01ClassCamBlocks*o=u;
    return live(o,NULL)&&r==o->room&&j&&j->emitted_index<412&&j==r->plan->joins+j->emitted_index&&
       j->source_ordinal<r->plan->catalog->object_count&&a==r->plan->catalog->objects+j->source_ordinal&&
       a->type==MARVEL_COOKED_STAGE_CAMERA_BLOCK&&construct(o,NULL,j->emitted_index,row,out);
}
bool marvel_stage01_product_camblocks_qualify(void*u,const MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const SceneObject*body)
{
    MarvelStage01ClassCamBlocks*o=u;const MarvelStage01ClassCamBlock*b=entry(o,body);
    return live(o,NULL)&&r==o->room&&b&&j==r->plan->joins+b->emitted&&b->row==rows(o)+b->emitted&&
       b->source==a&&body->kind==OBJ_CAMBLOCK&&body->index>=0&&body->index<r->scene->objectCount&&
       r->scene->objects[body->index]==body&&(!body->initialized||b->init_done);
}
/* Exact source GetClosestPos for actual one horizontal segment, do
 * not require its cached length before original virtual Init. */
static Vec3 source_closest(const MarvelStage01NativeSceneRole*w,float x,float y,float*out)
{
    (void)y;
    float dx=w->waypoints[1].xy[0]-w->waypoints[0].xy[0];
    float t=((x-w->waypoints[0].xy[0])*dx)/(dx*dx);
    if(t<0.f||t>1.05f||!isfinite(t)){*out=-FLT_MAX;return (Vec3){0,0,0};}
    if(t>1.f)t=1.f;
    /* Source floating-point division by constructor Length==0 is
     * +Inf (nonzero numerator) or NaN (zero numerator). Compute
     * explicitly to avoid undefined C fenv or host sanitizer behavior. */
    float along=dx*t;
    *out=w->length==0.f?(along==0.f?NAN:INFINITY):along/w->length;
    return (Vec3){w->waypoints[0].xy[0]+dx*t,w->waypoints[0].xy[1],0};
}
static float min_source(float a,float b){return isnan(a)?a:isnan(b)?b:a<b?a:b;}
static float max_source(float a,float b){return isnan(a)?a:isnan(b)?b:a>b?a:b;}
static bool source_geometry(const MarvelStage01NativeSceneRole*w,const LvlCamBlock*d,Vec3 at,int width,int height,MarvelStage01ClassCamBlock*b)
{
    if(!w||!d||!b||w->waypoint_count!=2||w->waypoints[1].xy[0]<=w->waypoints[0].xy[0]||
       w->waypoints[0].xy[1]!=w->waypoints[1].xy[1])return false;
    const float l=(int)at.x+d->zone.x,t=(int)at.y+d->zone.y,r=l+d->zone.w,bot=t+d->zone.h;
    const float cx=l+d->zone.w/2,cy=t+d->zone.h/2;
    b->source_path_position=source_closest(w,cx,cy,&b->source_mid_ratio);
    b->source_path_ratio=b->source_mid_ratio;
    if(d->triggerPoint!=1){
       float px=cx,py=cy,v=0;
       const float xx[4]={l,r,l,r},yy[4]={t,t,bot,bot};
       for(size_t i=0;i<4;++i){source_closest(w,xx[i],yy[i],&v);
          if((i==0||v>=0.f)&&v<b->source_mid_ratio){px=xx[i];py=yy[i];}}
       px+=(cx-px)*.66f;py+=(cy-py)*.66f;
       b->source_path_position=source_closest(w,px,py,&b->source_path_ratio);
    }
    const float xx[4]={l+width*.5f,r-width*.5f,l+width*.5f,r-width*.5f};
    const float yy[4]={t+height*.5f,t+height*.5f,bot-height*.5f,bot-height*.5f};
    b->source_path_min=1.f;b->source_path_max=-1.f;
    for(size_t i=0;i<4;++i){float v;source_closest(w,xx[i],yy[i],&v);
       b->source_path_min=min_source(b->source_path_min,v);b->source_path_max=max_source(b->source_path_max,v);}
    return true;
}
static bool geometry(MarvelStage01ClassCamBlocks*o,MarvelStage01ClassCamBlock*b)
{
    const MarvelStage01TypedCatalog*c=o->room->plan->catalog;const MarvelStage01TypedActor*source=NULL;
    for(size_t i=0;i<c->object_count;++i)if(c->objects[i].type==MARVEL_COOKED_STAGE_WAYPOINTS){if(source)return false;source=c->objects+i;}
    SceneObject*body=NULL;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!source||!marvel_stage01_source_registry_read(o->registry,source->common.id,&body)||!body||body->kind!=OBJ_MARVEL_WAYPOINT_CONTAINER||
       !marvel_stage01_source_registry_find_body(o->registry,body,&r)||!r||r->source!=source)return false;
    const MarvelStage01NativeSceneRole*w=(const MarvelStage01NativeSceneRole*)body;
    if(!marvel_stage01_native_scene_role_member(w,o->room->scene,&o->room->identities,r->member_id)||w->waypoint_count!=2)return false;
    int width,height;if(!o->ops->read_engine_geometry(o->ops->ctx,&width,&height)||width<=0||height<=0)return false;
    /* Original WaypointContainer.GetClosestPos consumes the authored
     * WaypointInfo.Position as world coordinates, no container addition. */
    const StageCamera*camera=o->room->scene->camera;
    if(!camera||camera->waypointCount!=2)return false;
    for(size_t i=0;i<2;++i)if(w->waypoints[i].xy[0]!=camera->waypoints[i][0]||w->waypoints[i].xy[1]!=camera->waypoints[i][1])return false;
    const LvlCamBlock*d=b->body.data;const Vec3 at=b->body.obj.pos;
    if(!source_geometry(w,d,at,width,height,b))return false;
    b->waypoints=w;
    if(!w->original_init_done){
       /* Original Init reaches actual WP shell before its source Init.
        * Its cached length is constructor zero; only source Reset
        * reaches final verified geometry. Do not reorder Init. */
       if(w->obj.initialized||w->length!=0.f||b->reset_done||b->init_done)return false;
       b->initial_path_before_waypoint_init=true;
       return true;
    }
    if(!marvel_stage01_native_waypoint_matches_camera(w,camera))return false;
    MarvelCameraPath path={w->waypoints[0].xy[0],w->waypoints[1].xy[0],w->waypoints[0].xy[1],width,height};
    if(w->waypoints[1].xy[1]!=path.path_y)return false;
    MarvelCameraBlockGeometry g;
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
    if(o&&o->progress)*o->progress=1;
    if(!marvel_stage01_class_camblocks_owns_init(o,p,body)||!marvel_stage01_plain_role_base_init(body,&b->base))return fail(o);
    if(o->progress)*o->progress=2;
    b->member=o->room->storage.receipts[b->emitted].actor_id;
    b->receiver=(MarvelProductExternalReceiver){.ctx=o,.body=body,.member=b->member,.allocation=b->allocation_generation,
       .room_generation=o->room->room_generation,.owns=external_owns,.has_focus=external_focus,.process=external_process};
    if(!marvel_stage01_product_common_link_external(o->common,&b->receiver,67))return fail(o);
    if(o->progress)*o->progress=3;
    if(!marvel_stage01_product_common_link_external(o->common,&b->receiver,68))return fail(o);
    if(o->progress)*o->progress=4;
    if(marvel_stage01_typed_scalar(o->room->plan->catalog,b->source,"CameraBlockTrigger","WavesFor1Player"))return fail(o);
    b->state_count=4;if(o->progress)*o->progress=5;if(!geometry(o,b))return fail(o);if(o->progress)*o->progress=6;b->init_done=true;return true;
}
bool marvel_stage01_class_camblocks_verify_init(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*body)
{MarvelStage01ClassCamBlocks*o=u;const MarvelStage01ClassCamBlock*b=entry(o,body);return live(o,p)&&member(o,b)&&body->initialized&&b->init_done&&b->state_count==4&&b->base.has_focus;}
bool marvel_stage01_class_camblocks_reset(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*body)
{
    MarvelStage01ClassCamBlocks*o=u;MarvelStage01ClassCamBlock*b=entry(o,body);
    if(!live(o,p)||!member(o,b)||!body->initialized||!b->init_done||b->state_count!=4||!o->registry->generation||
       b->reset_generation==o->registry->generation||b->reset_visits==UINT64_MAX||
       (b->reset_visits&&b->post_reset_generation!=b->reset_generation)||
       !marvel_stage01_plain_role_base_reset(body,&b->base,o->room->scene)||!geometry(o,b))return fail(o);
    const CamBlock*a=&b->body;
    /* Original repeated overlapping groups require real clone pools;
     * genuine Stage01 source has zero, otherwise refuse. */
    for(int i=0;i<a->data->waveCount;++i)for(int j=i+1;j<a->data->waveCount;++j)
        if(a->waves[i].group==a->waves[j].group&&(a->waves[i].availableDifficulty&a->waves[j].availableDifficulty))return fail(o);
    b->body.hasPlayedIntroWave=false;b->body.state=CAMBLOCK_IDLE;b->current=CAMBLOCK_IDLE;b->previous=255;b->changed=true;b->reset_done=true;b->post_reset_done=false;b->reset_generation=o->registry->generation;++b->reset_visits;
    return true;
}
bool marvel_stage01_class_camblocks_verify_reset(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*body)
{MarvelStage01ClassCamBlocks*o=u;const MarvelStage01ClassCamBlock*b=entry(o,body);return marvel_stage01_class_camblocks_verify_init(o,p,body)&&b->reset_done&&b->reset_generation==o->registry->generation&&b->current==CAMBLOCK_IDLE&&b->body.state==CAMBLOCK_IDLE&&b->previous==255&&b->changed&&body->active==body->startActive;}
static bool group_visit(MarvelStage01ClassCamBlocks*o,MarvelStage01ClassCamBlock*b,int32_t group,bool active,bool end)
{
    const MarvelStage01TypedCatalog*c=o->room->plan->catalog;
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
      else if(!state){if(!o->ops->set_original_active(o->ops->ctx,body,false)||!marvel_stage01_source_registry_set_start_active(o->registry,body,false))return false;}
      if((!end||body->active)&&!o->ops->send_original_message(o->ops->ctx,&b->body.obj,body,35))return false;
    }
    return true;
}
bool marvel_stage01_class_camblock_post_reset_closure(const MarvelStage01ClassCamBlocks*o,const SceneObject*body,MarvelStage01ClassCamBlockClosure*out)
{
    if(!out||!live(o,o?o->proof:NULL))return false;
    const MarvelStage01ClassCamBlock*b=entry(o,body);
    if(!member(o,b)||!b->reset_done)return false;
    const MarvelStage01TypedCatalog*c=o->room->plan->catalog;
    bool seen[417]={0};MarvelStage01ClassCamBlockClosure v={.first_missing_source=SIZE_MAX};
    const LvlWave*table[2]={b->body.waves,b->body.endBlocks};
    const int counts[2]={b->body.data->waveCount,b->body.data->endBlockCount};
    for(int end=0;end<2;++end){
        if(counts[end]<0||counts[end]>CAMBLOCK_MAX_WAVES)return false;
        for(int i=0;i<counts[end];++i){
          const int group=table[end][i].group;
          if(group<0||(size_t)group>=c->group_count)return false;
          if(end)++v.end_blocks;else ++v.waves;
          const MarvelStage01TypedGroup*g=c->groups+group;
          if(g->first_member>c->member_count||g->member_count>c->member_count-g->first_member)return false;
          for(size_t j=0;j<g->member_count;++j){
             MarvelCookedGuid id=c->members[g->first_member+j];
             const MarvelStage01TypedActor*a=marvel_stage01_typed_actor(c,id);
             if(!a||a<c->objects||a>=c->objects+c->object_count)return false;
             size_t ordinal=(size_t)(a-c->objects);
             if(ordinal>=417)return false;
             ++v.member_occurrences;
             if(seen[ordinal])continue;
             seen[ordinal]=true;++v.unique_members;
             SceneObject*actor=NULL;const MarvelStage01SourceRegistryRow*r=NULL;
             if(!marvel_stage01_source_registry_read(o->registry,id,&actor)||!actor||
                !marvel_stage01_source_registry_find_body(o->registry,actor,&r)||!r||r->source!=a||r->external||r->pooled||
                !actor->initialized||actor->disposed){
                 ++v.missing_members;if(v.first_missing_source==SIZE_MAX)v.first_missing_source=ordinal;continue;
             }
             ++v.live_members;
          }
        }
    }
    v.complete=v.live_members==v.unique_members&&!v.missing_members;
    *out=v;return true;
}
bool marvel_stage01_class_camblock_post_reset(MarvelStage01ClassCamBlocks*o,SceneObject*body)
{
    MarvelStage01ClassCamBlock*b=entry(o,body);
    if(!b||!marvel_stage01_class_camblocks_verify_reset(o,o->proof,body)||b->post_reset_done)return fail(o);
    MarvelStage01ClassCamBlockClosure closure;
    if(!marvel_stage01_class_camblock_post_reset_closure(o,body,&closure)||!closure.complete)return false;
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
    b->post_reset_generation=b->reset_generation;b->post_reset_done=true;return true;
}

bool marvel_stage01_product_camblocks_init(MarvelStage01ClassCamBlocks*o,SceneObject*b)
{return live(o,NULL)&&o->room->phase==MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&marvel_stage01_class_camblocks_init(o,NULL,b);}
bool marvel_stage01_product_camblocks_reset(MarvelStage01ClassCamBlocks*o,SceneObject*b)
{return live(o,NULL)&&o->room->phase==MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&marvel_stage01_class_camblocks_reset(o,NULL,b);}
bool marvel_stage01_product_camblocks_verify(const MarvelStage01ClassCamBlocks*o,bool post_reset)
{
    if(!live(o,NULL)||o->count!=16)return false;
    for(size_t i=0;i<o->count;++i){const MarvelStage01ClassCamBlock*b=o->blocks+i;
       if(!marvel_stage01_class_camblocks_verify_reset((void*)o,NULL,&b->body.obj)||(post_reset&&!b->post_reset_done))return false;}
    return true;
}
