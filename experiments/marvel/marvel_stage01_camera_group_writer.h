#ifndef MARVEL_STAGE01_CAMERA_GROUP_WRITER_H
#define MARVEL_STAGE01_CAMERA_GROUP_WRITER_H

#include "marvel_stage01_native_level_writer.h"
#include <math.h>
#include <limits.h>
#include <string.h>

/* Exact authored ordered WaypointContainer from the accepted source Scene.
 * Preserve local container origin and per-point tolerance separately.
 * Native route authority must establish the actual world transform before
 * publication to TSTG; a source list alone is not the active path. */
typedef struct {
    float xy[2],tolerance;
} MarvelStage01AuthoredWaypoint;

static inline const MarvelCookedRoleField *marvel_stage01_writer_nested_field(
    const MarvelStage01TypedCatalog *c,const MarvelStage01TypedActor *a,
    const char *list,size_t ordinal,const char *owner,const char *name,
    MarvelCookedRoleValueKind kind,size_t width)
{
    if (!c||!a||!list||!owner||!name||!c->fields||a->first_field>c->field_count||
        a->field_count>c->field_count-a->first_field) return NULL;
    const MarvelCookedRoleField *found=NULL;
    for (size_t k=0;k<a->field_count;++k) {
        const MarvelCookedRoleField *f=c->fields+a->first_field+k;
        if (f->depth==1 && f->index[0]==ordinal && f->list[0] &&
            !strcmp(f->list[0],list) && f->owner && !strcmp(f->owner,owner) &&
            f->name && !strcmp(f->name,name)) {
            if (found||f->kind!=kind||f->width!=width) return NULL;
            found=f;
        }
    }
    return found;
}
static inline bool marvel_stage01_write_waypoint_source(
    const MarvelStage01TypedCatalog *c,size_t source_ordinal,
    MarvelStage01AuthoredWaypoint *points,size_t capacity,size_t *count,
    float origin[2],bool *allow_go_indicator)
{
    if (!c||c->staged||!c->accepted_scene.data||!c->objects||
        source_ordinal>=c->object_count||c->object_count>c->object_capacity||
        !points||!count||!origin||!allow_go_indicator) return false;
    const MarvelStage01TypedActor *a=c->objects+source_ordinal;
    if (a->is_texture||a->type!=MARVEL_COOKED_STAGE_WAYPOINTS||
        !isfinite(a->common.x)||!isfinite(a->common.y)) return false;
    const MarvelCookedRoleField *n=marvel_stage01_typed_scalar(c,a,"WaypointContainer","Waypoints");
    const MarvelCookedRoleField *go=marvel_stage01_typed_scalar(c,a,"WaypointContainer","AllowGoIndicator");
    if (!n||n->kind!=MARVEL_ROLE_LIST_COUNT||n->value.count<2||n->value.count>capacity||
        !go||go->kind!=MARVEL_ROLE_BOOL||go->width!=1) return false;
    for(size_t i=0;i<n->value.count;++i) {
        const MarvelCookedRoleField *p=marvel_stage01_writer_nested_field(c,a,
            "Waypoints",i,"WaypointInfo","Position",MARVEL_ROLE_F32,2);
        const MarvelCookedRoleField *t=marvel_stage01_writer_nested_field(c,a,
            "Waypoints",i,"WaypointInfo","Tolerance",MARVEL_ROLE_F32,1);
        if (!p||!t||!isfinite(p->value.floatv[0])||!isfinite(p->value.floatv[1])||
            !isfinite(t->value.floatv[0])) return false;
        points[i]=(MarvelStage01AuthoredWaypoint){{p->value.floatv[0],p->value.floatv[1]},
                                                t->value.floatv[0]};
    }
    origin[0]=a->common.x; origin[1]=a->common.y;
    *allow_go_indicator=go->value.flag;
    *count=n->value.count;
    return true;
}

/* Ordered authored group member handles -> source Scene row ordinal.
 * This does NOT mint native group member indexes from source ordinals. */
static inline bool marvel_stage01_group_source_members(
    const MarvelStage01TypedCatalog *c,size_t *source_ordinals,size_t capacity,
    size_t *count)
{
    if(!c||c->staged||!c->accepted_scene.data||!c->objects||!c->groups||!c->members||
       c->object_count>c->object_capacity||c->group_count>c->group_capacity||
       c->member_count>c->member_capacity||c->member_count>capacity||
       !source_ordinals||!count) return false;
    size_t seen=0;
    for(size_t g=0;g<c->group_count;++g) {
        const MarvelStage01TypedGroup *group=c->groups+g;
        if(group->first_member!=seen||group->member_count>c->member_count-seen||
           group->type!=1) return false; /* actual Activation groups only */
        for(size_t i=0;i<group->member_count;++i) {
            const MarvelStage01TypedActor *actor=marvel_stage01_typed_actor(c,c->members[seen]);
            if(!actor) return false;
            source_ordinals[seen++]=(size_t)(actor-c->objects);
        }
    }
    if(seen!=c->member_count) return false;
    *count=seen;
    return true;
}

/* Produce actual native LvlGroup / member-index sections ONLY when the
 * corresponding real authored members were emitted by the same retained
 * writer, not when a source ordinal happens to equal native position. */
static inline bool marvel_stage01_emit_native_groups(
    const MarvelStage01PlacedWriter *w,const size_t *source_ordinals,size_t source_count,
    LvlGroup *groups,size_t groups_capacity,int32_t *members,size_t members_capacity)
{
    if(!w||w->failed||!w->catalog||!w->catalog->groups||!w->joins||!w->count||
       w->count>INT32_MAX||!source_ordinals||!groups||!members||
       source_count!=w->catalog->member_count||groups_capacity<w->catalog->group_count||
       members_capacity<source_count||source_count>INT32_MAX) return false;
    const MarvelStage01TypedCatalog *c=w->catalog;
    for(size_t i=0;i<source_count;++i) {
        size_t found=SIZE_MAX;
        if(source_ordinals[i]>=c->object_count||
           memcmp(c->objects[source_ordinals[i]].common.id.identity,
                  c->members[i].identity,sizeof c->members[i].identity)) return false;
        for(size_t j=0;j<w->count;++j)
            if(w->joins[j].source_ordinal==source_ordinals[i]) {
                if(found!=SIZE_MAX||w->joins[j].emitted_index!=j||
                   memcmp(w->joins[j].source_guid.identity,c->members[i].identity,
                          sizeof c->members[i].identity)) return false;
                found=j;
            }
        if(found==SIZE_MAX) return false;
        members[i]=(int32_t)found;
    }
    for(size_t i=0;i<c->group_count;++i) {
        const MarvelStage01TypedGroup *g=c->groups+i;
        if(g->type!=1||g->first_member>source_count||
           g->member_count>source_count-g->first_member) return false;
        groups[i]=(LvlGroup){(int32_t)g->first_member,(int32_t)g->member_count};
    }
    return true;
}

/* Exact source WaveInfo/EndBlockInfo payload before native group emission.
 * Native CamBlock path ratios/min/max and source Reset/activation semantics
 * require their independent real geometry/owner preparation. Not a LvlCamBlock. */
typedef struct {
    size_t group_ordinal; /* SIZE_MAX only actual no matching group in complete typed source */
    MarvelCookedBytes group_name;
    int32_t difficulty,enemy_threshold;
    float delay;
    bool start_active,end_activation;
} MarvelStage01AuthoredWave;

static inline bool marvel_stage01_wave_source(
    const MarvelStage01TypedCatalog *c,size_t camblock_ordinal,bool end,
    MarvelStage01AuthoredWave *out,size_t capacity,size_t *count)
{
    if(!c||c->staged||!c->accepted_scene.data||!c->objects||!c->groups||
       c->object_count>c->object_capacity||c->group_count>c->group_capacity||
       camblock_ordinal>=c->object_count||!out||!count) return false;
    const MarvelStage01TypedActor *a=c->objects+camblock_ordinal;
    if(a->is_texture||a->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK) return false;
    const char *list=end?"EndOfBlockActivation":"Waves";
    const char *owner=end?"EndBlockInfo":"WaveInfo";
    const MarvelCookedRoleField *n=marvel_stage01_typed_scalar(c,a,"CameraBlockTrigger",list);
    if(!n||n->kind!=MARVEL_ROLE_LIST_COUNT||n->value.count>capacity) return false;
    for(size_t i=0;i<n->value.count;++i) {
        const MarvelCookedRoleField *g=marvel_stage01_writer_nested_field(
            c,a,list,i,owner,"Group",MARVEL_ROLE_STRING,1);
        const MarvelCookedRoleField *active=marvel_stage01_writer_nested_field(
            c,a,list,i,owner,"StartActive",MARVEL_ROLE_BOOL,1);
        if(!g||!g->value.text[0].data||!active) return false;
        MarvelStage01AuthoredWave row={.group_ordinal=SIZE_MAX,.group_name=g->value.text[0],
                                      .start_active=active->value.flag,.end_activation=end};
        for(size_t j=0;j<c->group_count;++j) {
            const MarvelCookedBytes name=c->groups[j].name;
            if(name.data&&name.size==row.group_name.size&&
               !memcmp(name.data,row.group_name.data,name.size)) {
                row.group_ordinal=j; /* original lookup visits first exact match */
                break;
            }
        }
        if(!end) {
            const MarvelCookedRoleField *d=marvel_stage01_writer_nested_field(
                c,a,list,i,owner,"AvailableDifficulty",MARVEL_ROLE_I32,1);
            const MarvelCookedRoleField *t=marvel_stage01_writer_nested_field(
                c,a,list,i,owner,"EnemyThresholdToNextWave",MARVEL_ROLE_I32,1);
            const MarvelCookedRoleField *delay=marvel_stage01_writer_nested_field(
                c,a,list,i,owner,"DelayToNextWave",MARVEL_ROLE_F32,1);
            if(!d||!t||!delay||!isfinite(delay->value.floatv[0])) return false;
            row.difficulty=d->value.intv[0];
            row.enemy_threshold=t->value.intv[0];
            row.delay=delay->value.floatv[0];
        }
        out[i]=row;
    }
    *count=n->value.count;
    return true;
}
#endif
