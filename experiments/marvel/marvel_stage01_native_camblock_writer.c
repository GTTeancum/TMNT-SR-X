#include "marvel_stage01_native_camblock_writer.h"
#include <math.h>
#include <float.h>
#include <limits.h>
#include <string.h>

static bool fail_writer(MarvelStage01CamBlockWriter *w)
{
    if(w)w->failed=true;
    return false;
}
static const MarvelCookedRoleField *scalar(const MarvelStage01TypedCatalog *c,
    const MarvelStage01TypedActor *a,const char *owner,const char *name,
    MarvelCookedRoleValueKind kind,size_t width)
{
    const MarvelCookedRoleField *f=marvel_stage01_typed_scalar(c,a,owner,name);
    return f&&f->kind==kind&&f->width==width?f:NULL;
}
bool marvel_stage01_camblock_writer_configure(MarvelStage01CamBlockWriter *w,
    const MarvelCookedBootEngineSettings *engine,size_t waypoint)
{
    MarvelStage01AuthoredWaypoint pts[CAMERA_MAX_WAYPOINTS];
    size_t count=0;float origin[2];bool go=false;
    if(!w||w->failed||w->configured||!w->catalog||!w->conversion||
       !w->blocks||!w->receipts||w->block_capacity<16||w->block_capacity>INT_MAX||
       !w->waves||w->wave_capacity>INT_MAX||(!w->ends&&w->end_capacity)||w->end_capacity>INT_MAX||
       !engine||engine->logical_resolution[0]!=(float)CAMERA_FRAME_W||
       engine->logical_resolution[1]!=(float)CAMERA_FRAME_H||
       !marvel_stage01_write_waypoint_source(w->catalog,waypoint,
             pts,CAMERA_MAX_WAYPOINTS,&count,origin,&go)||count!=2||
       pts[0].xy[1]!=pts[1].xy[1]||!(pts[1].xy[0]>pts[0].xy[0])||
       pts[0].tolerance!=0.0f||pts[1].tolerance!=0.0f)
        return fail_writer(w);
    w->path=(MarvelCameraPath){.start_x=pts[0].xy[0],.end_x=pts[1].xy[0],
        .path_y=pts[0].xy[1],.width=(int)engine->logical_resolution[0],
        .height=(int)engine->logical_resolution[1]};
    w->configured=true;
    return true;
}
static bool integral(float v,int *out)
{
    if(!isfinite(v)||(double)v<(double)INT_MIN||(double)v>(double)INT_MAX)
        return false;
    const int i=(int)v;
    if((float)i!=v)return false;
    *out=i;return true;
}
static bool qualify_block(void *opaque,uint64_t tx,const MarvelStage01TypedActor *a,
                           const MarvelStage01PlacedRoleEmission *role)
{
    const MarvelStage01CamBlockWriter *w=opaque;
    if(!w||tx!=w->conversion||!w->block_count||!role||!a||!w->catalog||
       a->is_texture||a->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK||
       role->packed_kind!=LVL_OBJ_CAMBLOCK||role->native_kind!=OBJ_CAMBLOCK||
       role->packed_data<0||(size_t)role->packed_data!=w->block_count-1||
       strcmp(role->carrier_type,"CameraBlockTrigger")||role->flags||
       role->box.x||role->box.y||role->box.w||role->box.h)return false;
    const MarvelStage01CamBlockReceipt *r=w->receipts+(w->block_count-1);
    return r->source_ordinal<w->catalog->object_count&&w->catalog->objects+r->source_ordinal==a&&
        r->block_index==w->block_count-1&&
        !memcmp(r->guid.identity,a->common.id.identity,sizeof r->guid.identity);
}
bool marvel_stage01_emit_native_camblock(MarvelStage01CamBlockWriter *w,
                                        MarvelStage01PlacedWriter *placed,size_t ordinal)
{
    if(!w||w->failed||!w->configured||!placed||placed->failed||
       placed->catalog!=w->catalog||placed->conversion!=w->conversion||
       ordinal>=w->catalog->object_count||w->block_count>=w->block_capacity||
       w->wave_count>w->wave_capacity||w->end_count>w->end_capacity)return fail_writer(w);
    const MarvelStage01TypedActor *a=w->catalog->objects+ordinal;
    if(a->is_texture||a->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK||
       !marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.CameraBlockTriggerReadWriter"))
        return fail_writer(w);
    const char *owner="CameraBlockTrigger";
#define FIELD(N,K,W) scalar(w->catalog,a,owner,N,K,W)
    const MarvelCookedRoleField *zone=FIELD("InstanceZone",MARVEL_ROLE_I32,4),
      *delay=FIELD("DelayStart",MARVEL_ROLE_F32,1),*point=FIELD("TriggerPoint",MARVEL_ROLE_I32,1),
      *top=FIELD("WanderScreenOffsetPositionTop",MARVEL_ROLE_F32,1),
      *middle=FIELD("WanderScreenOffsetPositionMiddle",MARVEL_ROLE_F32,1),
      *bottom=FIELD("WanderScreenOffsetPositionBottom",MARVEL_ROLE_F32,1),
      *never=FIELD("NeverUnlockCamera",MARVEL_ROLE_BOOL,1),
      *manual=FIELD("IsManagedManually",MARVEL_ROLE_BOOL,1),
      *survival=FIELD("HasSurvivalBoss",MARVEL_ROLE_BOOL,1),
      *cameo=FIELD("CameoToFreeHandle",MARVEL_ROLE_GUID,1),
      *maxflight=FIELD("MaxInFlight",MARVEL_ROLE_I32,1),
      *mindelay=FIELD("MinFlightDelay",MARVEL_ROLE_F32,1),
      *maxdelay=FIELD("MaxFlightDelay",MARVEL_ROLE_F32,1);
#undef FIELD
    int x=0,y=0;
    MarvelCameraBlockGeometry geometry;
    if(!zone||!delay||!point||!top||!middle||!bottom||!never||!manual||!survival||
       !cameo||!maxflight||!mindelay||!maxdelay||!integral(a->common.x,&x)||
       !integral(a->common.y,&y)||!isfinite(delay->value.floatv[0])||
       !isfinite(top->value.floatv[0])||!isfinite(middle->value.floatv[0])||
       !isfinite(bottom->value.floatv[0])||!isfinite(mindelay->value.floatv[0])||
       !isfinite(maxdelay->value.floatv[0]))return fail_writer(w);
    Rect z={zone->value.intv[0],zone->value.intv[1],zone->value.intv[2],zone->value.intv[3]};
    /* Original get_Zone uses EngineSettings.GameResolution only when
     * instance Rectangle.IsEmpty, not a stock inferred stage position. */
    if(!z.x&&!z.y&&!z.w&&!z.h){z.w=w->path.width;z.h=w->path.height;}
    if(!marvel_camera_geometry(w->path,x,y,z.x,z.y,z.w,z.h,point->value.intv[0],&geometry))
        return fail_writer(w);
    /* Source constructor's separate IntroWave is unassigned (null) on
     * this ordinary typed scene; only actual serialized Waves visited. */
    const size_t wi=w->wave_count,ei=w->end_count,bi=w->block_count;
    MarvelStage01AuthoredWave empty_end;
    size_t wn=0,en=0;
    if(!marvel_stage01_wave_source(w->catalog,ordinal,false,w->waves+wi,w->wave_capacity-wi,&wn)||
       !marvel_stage01_wave_source(w->catalog,ordinal,true,w->ends?w->ends+ei:&empty_end,
                                   w->end_capacity-ei,&en)||
       wn>CAMBLOCK_MAX_WAVES||en>CAMBLOCK_MAX_WAVES||wi>INT_MAX-wn||ei>INT_MAX-en)
        return fail_writer(w);
    LvlCamBlock native={.zone=z,.pathPosRatio=geometry.trigger_ratio,.pathMin=geometry.path_min,
       .pathMax=geometry.path_max,.wanderScreenOffsetPositionTop=top->value.floatv[0],
       .wanderScreenOffsetPositionMiddle=middle->value.floatv[0],
       .wanderScreenOffsetPositionBottom=bottom->value.floatv[0],.triggerPoint=point->value.intv[0],
       .delayStart=delay->value.floatv[0],.neverUnlockCamera=never->value.flag,
       .isManagedManually=manual->value.flag,.firstWave=(int32_t)wi,.waveCount=(int32_t)wn,
       .introWave=-1,.firstEndBlock=(int32_t)ei,.endBlockCount=(int32_t)en,
       .hasSurvivalBoss=survival->value.flag};
    /* cameraBounceFactor is not consumed by this native ordinary product
     * path or present in the original typed CamBlock; inert wire field. */
    w->blocks[bi]=native;
    w->receipts[bi]=(MarvelStage01CamBlockReceipt){.source_ordinal=ordinal,.block_index=bi,
        .guid=a->common.id,.cameo_to_free=cameo->value.guid[0],.geometry=geometry,
        .max_in_flight=maxflight->value.intv[0],.min_flight_delay=mindelay->value.floatv[0],
        .max_flight_delay=maxdelay->value.floatv[0]};
    ++w->block_count;w->wave_count+=wn;w->end_count+=en;
    const MarvelStage01PlacedRoleEmission placed_role={.carrier_type="CameraBlockTrigger",
        .packed_kind=LVL_OBJ_CAMBLOCK,.packed_data=(int32_t)bi,.native_kind=OBJ_CAMBLOCK};
    if(!marvel_stage01_emit_placed_row(placed,ordinal,&placed_role,qualify_block,w))
        return fail_writer(w);
    return true;
}

static bool actual_groups(const MarvelStage01PlacedWriter *w,const LvlGroup *groups,
                          size_t ng,const int32_t *members,size_t nm)
{
    const MarvelStage01TypedCatalog *c=w->catalog;
    if(!c||!groups||!members||ng!=c->group_count||nm!=c->member_count)return false;
    size_t at=0;
    for(size_t i=0;i<ng;++i) {
        const MarvelStage01TypedGroup *g=c->groups+i;
        if(g->type!=1||g->first_member!=at||g->member_count>nm-at||
           groups[i].firstMember!=(int32_t)at||groups[i].memberCount!=(int32_t)g->member_count)
            return false;
        for(size_t k=0;k<g->member_count;++k,++at) {
            const int32_t native=members[at];
            if(native<0||(size_t)native>=w->count)return false;
            const MarvelStage01ActorJoin *j=w->joins+native;
            if(j->emitted_index!=(size_t)native||j->source_ordinal>=c->object_count||
               memcmp(j->source_guid.identity,c->members[at].identity,sizeof j->source_guid.identity)||
               memcmp(c->objects[j->source_ordinal].common.id.identity,c->members[at].identity,
                      sizeof j->source_guid.identity))return false;
        }
    }
    return at==nm;
}
static bool wave_native(const MarvelStage01AuthoredWave *w,size_t ng,LvlWave *out)
{
    if(w->group_ordinal>=ng||w->group_ordinal>INT_MAX)return false;
    *out=(LvlWave){.group=(int32_t)w->group_ordinal,.enemyThresholdToNextWave=w->enemy_threshold,
        .delayToNextWave=w->delay,.startActive=w->start_active,.availableDifficulty=w->difficulty};
    return true;
}
bool marvel_stage01_finish_native_camblock_waves(const MarvelStage01CamBlockWriter *w,
    const MarvelStage01PlacedWriter *placed,const LvlGroup *groups,size_t ng,
    const int32_t *members,size_t nm,LvlWave *waves,size_t wave_cap,
    LvlWave *ends,size_t end_cap)
{
    if(!w||w->failed||!w->configured||w->block_count!=16||!placed||placed->failed||
       placed->catalog!=w->catalog||placed->conversion!=w->conversion||
       !waves||w->wave_count>wave_cap||(!ends&&w->end_count)||w->end_count>end_cap||
       !actual_groups(placed,groups,ng,members,nm))return false;
    size_t seen=0;
    for(size_t i=0;i<placed->count;++i) {
        const MarvelStage01ActorJoin *j=placed->joins+i;
        if(j->packed_kind!=LVL_OBJ_CAMBLOCK)continue;
        if(seen>=w->block_count||j->native_kind!=OBJ_CAMBLOCK||j->packed_data!=(int32_t)seen||
           j->source_ordinal!=w->receipts[seen].source_ordinal||
           memcmp(j->source_guid.identity,w->receipts[seen].guid.identity,sizeof j->source_guid.identity))
            return false;
        ++seen;
    }
    if(seen!=w->block_count)return false;
    for(size_t i=0;i<w->wave_count;++i)
        if(w->waves[i].end_activation||!wave_native(w->waves+i,ng,waves+i))return false;
    for(size_t i=0;i<w->end_count;++i)
        if(!w->ends[i].end_activation||!wave_native(w->ends+i,ng,ends+i))return false;
    return true;
}
static bool qualify_camera(void *opaque,uint64_t tx,const MarvelStage01TypedActor *actor,
                            const MarvelStage01PlacedRoleEmission *r)
{
    const MarvelStage01PlacedWriter *w=opaque;
    return w&&w->conversion==tx&&actor&&!actor->is_texture&&actor->type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA&&
        actor->common.starts_active&&r&&r->packed_kind==LVL_OBJ_CAMERA&&r->packed_data==-1&&
        r->native_kind==OBJ_CAMERA&&!strcmp(r->carrier_type,"BeatEmUpCamera");
}
bool marvel_stage01_emit_native_camera(MarvelStage01PlacedWriter *w,size_t ordinal,
                                      MarvelStage01CameraSourceReceipt *out)
{
    if(!w||w->failed||!w->catalog||ordinal>=w->catalog->object_count||!out)return false;
    const MarvelStage01TypedActor *a=w->catalog->objects+ordinal;
    const MarvelCookedRoleField *permit=scalar(w->catalog,a,"BeatEmUpCamera","PermitCameraBoundCollisions",MARVEL_ROLE_BOOL,1),
      *estate=scalar(w->catalog,a,"BeatEmUpCamera","ScreenYNavigatableEstateFromBottom",MARVEL_ROLE_F32,1);
    if(a->is_texture||a->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA||
       !marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.BeatEmUpCameraReadWriter")||
       !permit||!estate||!isfinite(estate->value.floatv[0])||!a->common.starts_active)return false;
    const size_t emitted=w->count;
    const MarvelStage01PlacedRoleEmission role={.carrier_type="BeatEmUpCamera",
        .packed_kind=LVL_OBJ_CAMERA,.packed_data=-1,.native_kind=OBJ_CAMERA};
    if(!marvel_stage01_emit_placed_row(w,ordinal,&role,qualify_camera,w))return false;
    *out=(MarvelStage01CameraSourceReceipt){ordinal,emitted,a->common.id,permit->value.flag,estate->value.floatv[0]};
    return true;
}
