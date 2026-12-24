#include "marvel_stage01_class_camera.h"
#include <math.h>
static bool fail(MarvelStage01ClassCamera*c){if(c)c->failed=true;return false;}
static bool live(const MarvelStage01ClassCamera*c,const MarvelStage01ClassAdmissionProof*p)
{return c&&c->prepared&&!c->failed&&c->scope&&c->scope->proof==p&&p->prepared&&!p->failed&&p->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF;}
static bool physical(const MarvelStage01ClassCamera*c)
{
    if(!c||!c->constructed||!c->scope||!c->scope->proof||!c->member)return false;
    MarvelStage01ClassAdmissionProof*p=c->scope->proof;SceneObject*body=NULL;
    return live(c,p)&&p->receipts[c->emitted].actor_id==c->member&&p->receipts[c->emitted].admitted_row==c->row&&
       marvel_scene_identity_resolve(&p->room.identities,c->member,&body)&&body==&c->camera.obj&&p->room.camera==&c->camera&&
       p->room.camera_id==c->member&&p->room.scene->camera==c->scope->camera;
}
static bool scope_camera(const void*u,const MarvelStage01ClassLocalScope*s)
{
    const MarvelStage01ClassCamera*c=u;
    /* This must not recurse through SourceRegistry.Active scope owner. */
    return c&&c->scope==s&&physical(c)&&c->reset_entered&&
       (c->camera.productResetRunning||(c->reset_complete&&cameraObjectProductResetReady(&c->camera,s->proof->room.scene)));
}
static bool visible(void*u,const Scene*s,Rect z,bool*out)
{
    const MarvelStage01ClassCamera*c=u;MarvelStage01ClassCameraState x;
    if(!out||!s||!marvel_stage01_class_camera_read(c,&c->camera,&x)||s!=c->scope->proof->room.scene)return false;
    const StageCamera*k=s->camera;if(k->forceReset){*out=false;return true;}
    Rect r={(int)k->x,(int)k->y,(int)(x.width/x.zoom),(int)(x.height/x.zoom)};
    *out=(int64_t)r.x<(int64_t)z.x+z.w&&(int64_t)z.x<(int64_t)r.x+r.w&&
         (int64_t)r.y<(int64_t)z.y+z.h&&(int64_t)z.y<(int64_t)r.y+r.h;return true;
}
bool marvel_stage01_class_camera_prepare(MarvelStage01ClassCamera*c,MarvelStage01ClassLocalScope*s,MarvelStage01ClassCamBlocks*b,const MarvelStage01ClassCameraOps*ops)
{
    if(!c||c->prepared||!s||!s->prepared||s->init_active||!b||!b->prepared||b->proof!=s->proof||
       !ops||!ops->link_original_camera||!ops->reset_original_base||!ops->owns_original_base_reset||!ops->allow_start_without_authority)return false;
    c->scope=s;c->blocks=b;c->ops=ops;c->prepared=true;return true;
}
bool marvel_stage01_class_camera_construct(void*u,MarvelStage01ClassAdmissionProof*p,size_t i,const LvlObject*r,SceneObject**out)
{
    MarvelStage01ClassCamera*c=u;if(!live(c,p)||c->constructed||i>=412||!out||!r||p->joins[i].source_ordinal!=15||r->kind!=LVL_OBJ_CAMERA)return false;
    const MarvelStage01TypedActor*a=p->plan.catalog->objects+15;
    if(a->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA||!marvel_cooked_string_equals(a->common.name,"BeatEmUpCamera")||
       r!=(const LvlObject*)((const uint8_t*)p->profile.header+p->profile.header->objectsOffset)+i||
       !cameraObjectPrepareOriginalShell(&c->camera,r,p->room.scene))return fail(c);
    c->source=a;c->row=r;c->emitted=i;c->constructed=true;*out=&c->camera.obj;return true;
}
bool marvel_stage01_class_camera_owns_shell(void*u,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*r,const SceneObject*b)
{
    MarvelStage01ClassCamera*c=u;return live(c,p)&&c->constructed&&b==&c->camera.obj&&j==p->joins+c->emitted&&a==c->source&&r==c->row&&!b->initialized;
}
bool marvel_stage01_class_camera_owns_init(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{
    MarvelStage01ClassCamera*c=u;const MarvelStage01SourceRegistryRow*r=NULL;
    return live(c,p)&&c->constructed&&b==&c->camera.obj&&!b->initialized&&marvel_stage01_source_registry_find_body(&c->scope->registry,b,&r)&&
       r&&r->source==c->source&&r->member_id==p->receipts[c->emitted].actor_id;
}
static bool source_reset(void*u,CameraObject*a,Scene*s)
{
    MarvelStage01ClassCamera*c=u;if(!c||!physical(c)||!c->initialized||a!=&c->camera||s!=c->scope->proof->room.scene||
       !c->scope->reset_active||!a->productResetRunning||a->cutscene||s->cameraInCutscene)return fail(c);
    const bool again=c->reset_entered;
    if(again&&(!c->reset_complete||!c->owns_repeat||a->productResetCount!=1||
       c->reset_registry_generation==c->scope->registry.generation||
       !c->owns_repeat(c->repeat_ctx,c->scope,2)))return fail(c);
    if(!again&&a->productResetCount)return fail(c);
    c->reset_entered=true;c->reset_complete=false;
    c->scope->camera_runtime=c;c->scope->owns_camera_runtime=scope_camera;c->scope->camera_runtime_visibility=visible;
    /* Fresh source Reset: actual original pose remembered before base
     * GameObject2d.Reset equals source initial pose. No cheat-dependent
     * alternate old pose inferred here. */
    if(a->obj.pos.x!=a->obj.initialPos.x||a->obj.pos.y!=a->obj.initialPos.y||a->obj.pos.z!=a->obj.initialPos.z||
       !c->ops->reset_original_base(c->ops->ctx,a,s,&c->state)||
       !c->ops->owns_original_base_reset(c->ops->ctx,a,s,&c->state)||!c->state.reset_generation||
       c->state.width!=480.f||c->state.height!=270.f||c->state.zoom!=1.f||
       c->state.forced_spawn_position.x||c->state.forced_spawn_position.y||c->state.forced_spawn_position.z||
       c->state.movement_taken_over||s->camera->takenOver)return fail(c);
    /* Source BeatEmUpCamera.Reset after base: restore actual initial
     * position, pathRatio0/lineDragRatio-1/segment0, then enumerate all
     * real source CamBlockTrigger instances in source order. */
    cameraSetPosition(s->camera,a->obj.initialPos.x,a->obj.initialPos.y);
    a->obj.pos=(Vec3){s->camera->x,s->camera->y,0};
    s->camera->pathRatio=0.f;s->camera->dragRatio=-1.f;s->camera->dragSegment=0;
    CamBlock*blocks[16];CamBlock*intro=NULL;size_t n=0;
    const MarvelStage01TypedCatalog*cat=c->scope->proof->plan.catalog;
    for(int i=0;i<s->objectCount;++i){SceneObject*body=s->objects[i];if(body->kind!=OBJ_CAMBLOCK)continue;
      MarvelStage01ClassCamBlock*b=NULL;
      for(size_t j=0;j<c->blocks->count;++j)if(body==&c->blocks->blocks[j].body.obj){b=c->blocks->blocks+j;break;}
      if(!b||!b->init_done||n>=16)return fail(c);
      blocks[n++]=&b->body;
      if(marvel_cooked_string_equals(b->source->common.name,"Camblock_Intro")){if(intro)return fail(c);intro=&b->body;}
      if(b->body.data->triggerPoint==2&&b->body.data->waveCount>0&&b->body.waves[0].startActive){
        int group=b->body.waves[0].group;if(group<0||(size_t)group>=cat->group_count)return fail(c);
        const MarvelStage01TypedGroup*g=cat->groups+group;
        for(size_t j=0;j<g->member_count;++j){SceneObject*receiver=NULL;const MarvelStage01SourceRegistryRow*r=NULL;
          if(!marvel_stage01_source_registry_read(&c->scope->registry,cat->members[g->first_member+j],&receiver))return fail(c);
          if(receiver&&receiver->kind==OBJ_CUTSCENE){
            if(!marvel_stage01_source_registry_find_body(&c->scope->registry,receiver,&r)||!r||!r->member_id||
               !c->ops->allow_start_without_authority(c->ops->ctx,receiver,r->member_id))return fail(c);}}
      }
    }
    if(n!=16||!intro||!cameraObjectResetStage01Queue(a,s,blocks,n,intro))return fail(c);
    /* Original BeatEmUpCamera.Reset averages actual PlayerSpawnPoint
     * positions before participants exist, not selected Player bodies.
     * Exact Stage01 has four authored source SpawnPoint objects. */
    float tx=0.f,ty=0.f;size_t count=0;
    for(int i=0;i<s->objectCount;++i){
      SceneObject*body=s->objects[i];if(body->kind!=OBJ_MARVEL_PLAYER_SPAWN_POINT)continue;
      const MarvelStage01SourceRegistryRow*r=NULL;
      if(!marvel_stage01_source_registry_find_body(&c->scope->registry,body,&r)||!r||!r->source||
         r->source->type!=MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT||!r->member_id||!body->initialized||
         !marvel_stage01_native_scene_role_member((MarvelStage01NativeSceneRole*)body,s,&c->scope->proof->room.identities,r->member_id))return fail(c);
      tx+=body->pos.x;ty+=body->pos.y-body->pos.z;++count;
    }
    if(count!=4||s->camera->waypointCount!=2||s->camera->waypoints[0][1]!=s->camera->waypoints[1][1]||
       !c->scope->proof->plan.original||c->state.zoom<=0.f)return fail(c);
    tx/=(float)count;ty/=(float)count;
    StageCamera*k=s->camera;
    const float ratio=cameraFlatRatio(k,tx,ty);
    if(!isfinite(ratio)||ratio<0.f||ratio>1.f)return fail(c);
    const float wx=k->waypoints[0][0]+ratio*(k->waypoints[1][0]-k->waypoints[0][0]),wy=k->waypoints[0][1];
    const float half_x=c->state.width/c->state.zoom*.5f-c->scope->proof->plan.original->scene.offset_x;
    const float half_y=c->state.height/c->state.zoom*.5f;
    k->forceReset=true;k->targetX=tx;k->targetY=ty;
    cameraSetPosition(k,wx-half_x,wy-half_y);
    /* Original stores actual Position as InitialPosition and destination,
     * while initial pathRatio/lineDragRatio stay the original Reset values. */
    a->obj.pos=(Vec3){k->x,k->y,0};
    if(!marvel_stage01_source_registry_set_initial_position(&c->scope->registry,&a->obj,a->obj.pos))return fail(c);
    k->destX=k->x;k->destY=k->y;
    c->reset_registry_generation=c->scope->registry.generation;c->reset_complete=true;return true;
}
bool marvel_stage01_class_camera_init(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    MarvelStage01ClassCamera*c=u;if(!marvel_stage01_class_camera_owns_init(c,p,b))return fail(c);
    MarvelStage01RoomOwner*r=&c->scope->proof->room;c->member=p->receipts[c->emitted].actor_id;
    r->camera=&c->camera;r->camera_id=c->member;c->scope->proof->plan.camera_source=15;
    SceneObject*waypoint=NULL;const MarvelStage01SourceRegistryRow*wr=NULL;
    const MarvelStage01TypedActor*w=p->plan.catalog->objects+16;
    if(w->type!=MARVEL_COOKED_STAGE_WAYPOINTS||!marvel_stage01_source_registry_read(&c->scope->registry,w->common.id,&waypoint)||
       !waypoint||waypoint->kind!=OBJ_MARVEL_WAYPOINT_CONTAINER||
       !marvel_stage01_source_registry_find_body(&c->scope->registry,waypoint,&wr)||!wr||wr->source!=w)return fail(c);
    c->waypoints=(MarvelStage01NativeSceneRole*)waypoint;
    /* Original GameCamera2d.Init places at zero then base Init. */
    b->pos=(Vec3){0};
    if(!marvel_stage01_plain_role_base_init(b,&c->base))return fail(c);
    const int ids[]={15,16,30,67,68};
    for(size_t i=0;i<5;++i)if(!c->ops->link_original_camera(c->ops->ctx,&c->camera,c->member,ids[i]))return fail(c);
    if(!cameraObjectBindProductReset(&c->camera,r->scene,source_reset,c))return fail(c);
    c->initialized=true;return true;
}
bool marvel_stage01_class_camera_verify_init(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{MarvelStage01ClassCamera*c=u;return live(c,p)&&b==&c->camera.obj&&physical(c)&&b->initialized&&c->initialized&&c->base.has_focus;}
static bool authorize_repeat(void*u,const CameraObject*a,const Scene*s,unsigned visit)
{
    MarvelStage01ClassCamera*c=u;
    return c&&a==&c->camera&&s==c->scope->proof->room.scene&&visit==2&&
       c->owns_repeat&&c->owns_repeat(c->repeat_ctx,c->scope,visit);
}
bool marvel_stage01_class_camera_begin_repeat(MarvelStage01ClassCamera*c,const MarvelStage01ClassLocalScope*s,void*ctx,bool(*owns)(void*,const MarvelStage01ClassLocalScope*,uint64_t))
{
    if(!c||s!=c->scope||!physical(c)||!c->reset_complete||!ctx||!owns||c->owns_repeat||
        c->reset_registry_generation==s->registry.generation||!owns(ctx,s,2))return false;
    c->repeat_ctx=ctx;c->owns_repeat=owns;
    return cameraObjectAllowOriginalRepeatReset(&c->camera,s->proof->room.scene,c,authorize_repeat)||fail(c);
}
bool marvel_stage01_class_camera_reset(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    MarvelStage01ClassCamera*c=u;
    if(!live(c,p)||b!=&c->camera.obj||!physical(c)||!b->initialized||!c->initialized||!b->vt||!b->vt->reset)return fail(c);
    b->vt->reset(b,p->room.scene);return marvel_stage01_class_camera_verify_reset(c,p,b);
}
bool marvel_stage01_class_camera_verify_reset(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{MarvelStage01ClassCamera*c=u;return marvel_stage01_class_camera_verify_init(c,p,b)&&c->reset_complete&&!c->failed&&c->reset_registry_generation==c->scope->registry.generation&&cameraObjectProductResetReady(&c->camera,p->room.scene);}
bool marvel_stage01_class_camera_read(const MarvelStage01ClassCamera*c,const CameraObject*a,MarvelStage01ClassCameraState*out)
{
    if(!out||!c||a!=&c->camera||!c->reset_complete||!physical(c)||
       !cameraObjectProductResetReady(a,c->scope->proof->room.scene)||
       !c->ops->owns_original_base_reset(c->ops->ctx,a,c->scope->proof->room.scene,&c->state))return false;
    *out=c->state;return true;
}
