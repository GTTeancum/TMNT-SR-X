#include "marvel_stage01_native_scene_roles.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

_Static_assert(offsetof(MarvelStage01NativeSceneRole,obj)==0,"native base first");

static bool source_matches(const MarvelStage01TypedCatalog *c,size_t i,
                           MarvelStage01PlacedRoleEmission *out)
{
    if(!c||c->staged||!c->accepted_scene.data||!c->accepted_scene.size||
       !c->objects||c->object_count>c->object_capacity||i>=c->object_count||
       !out) return false;
    const MarvelStage01TypedActor *a=c->objects+i;
    if(a->is_texture||!isfinite(a->common.x)||!isfinite(a->common.y)||
       !isfinite(a->common.z)||!a->common.name.data) return false;
    if(a->type==MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT &&
       a->field_count==0&&marvel_cooked_string_equals(a->common.reader_name,
                                                  "ParisSerializer.PlayerSpawnPointReadWriter"))
        *out=(MarvelStage01PlacedRoleEmission){.carrier_type="PlayerSpawnPoint",
           .packed_kind=LVL_OBJ_PLAYER_SPAWN,.packed_data=-1,.native_kind=OBJ_MARVEL_PLAYER_SPAWN_POINT};
    else if(a->type==MARVEL_COOKED_STAGE_ROOM_ENTRANCE &&
       a->field_count==0&&marvel_cooked_string_equals(a->common.reader_name,
                                                  "ParisSerializer.RoomEntranceReadWriter"))
        *out=(MarvelStage01PlacedRoleEmission){.carrier_type="RoomEntrance",
           .packed_kind=LVL_OBJ_ROOM_ENTRANCE,.packed_data=-1,.native_kind=OBJ_MARVEL_ROOM_ENTRANCE};
    else if(a->type==MARVEL_COOKED_STAGE_WAYPOINTS &&
       marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.WaypointContainerReadWriter")) {
        MarvelStage01AuthoredWaypoint points[CAMERA_MAX_WAYPOINTS];
        size_t count=0; float origin[2];bool go=false;
        if(!marvel_stage01_write_waypoint_source(c,i,points,CAMERA_MAX_WAYPOINTS,&count,origin,&go)||
           count!=2) return false; /* exact observed Level01 ordinary path */
        *out=(MarvelStage01PlacedRoleEmission){.carrier_type="WaypointContainer",
           .packed_kind=LVL_OBJ_OTHER,.packed_data=-1,.native_kind=OBJ_MARVEL_WAYPOINT_CONTAINER};
    } else return false;
    return true;
}
bool marvel_stage01_project_native_scene_role(const MarvelStage01TypedCatalog *c,size_t i,
    MarvelStage01PlacedRoleEmission *out)
{
    return source_matches(c,i,out);
}
static bool qualify_role(void *opaque,uint64_t conversion,
    const MarvelStage01TypedActor *a,const MarvelStage01PlacedRoleEmission *role)
{
    const MarvelStage01PlacedWriter *w=opaque;
    if(!w||conversion!=w->conversion||!w->catalog||!a||!role)return false;
    const MarvelStage01TypedActor *source=marvel_stage01_typed_actor(w->catalog,a->common.id);
    if(source!=a)return false;
    MarvelStage01PlacedRoleEmission expected;
    return source_matches(w->catalog,(size_t)(a-w->catalog->objects),&expected)&&
        !strcmp(expected.carrier_type,role->carrier_type)&&
        expected.packed_kind==role->packed_kind&&expected.packed_data==role->packed_data&&
        expected.native_kind==role->native_kind&&role->flags==0&&
        role->box.x==0&&role->box.y==0&&role->box.w==0&&role->box.h==0;
}
bool marvel_stage01_emit_native_scene_role(MarvelStage01PlacedWriter *w,size_t i)
{
    MarvelStage01PlacedRoleEmission role;
    return w&&source_matches(w->catalog,i,&role)&&
        marvel_stage01_emit_placed_row(w,i,&role,qualify_role,w);
}

static bool member_now(const MarvelStage01NativeSceneRole *a,const Scene *s)
{
    return a&&s&&a->admitted&&!a->failed&&a->scene==s&&
        !a->obj.pooled&&!a->obj.transient&&!a->obj.disposed&&
        a->obj.index>=0&&a->obj.index<s->objectCount&&s->objects[a->obj.index]==&a->obj;
}
static void native_role_reset(SceneObject *o,Scene *s)
{
    MarvelStage01NativeSceneRole *a=(MarvelStage01NativeSceneRole *)o;
    if(!member_now(a,s)||!a->original_init_done) {a->failed=true;return;}
    /* Original ordinary local GameObject2d.Reset: these concrete classes
     * have no body, player seat, network role, visibility-activation
     * group or role-specific Reset override. Native equivalent stores. */
    if(!marvel_stage01_plain_role_base_reset(o,&a->original_base,s))a->failed=true;
}
static const ObjectVT role_vt={.reset=native_role_reset};

static bool row_matches(const MarvelStage01TypedCatalog *c,size_t i,const LvlObject *r,
                        MarvelStage01PlacedRoleEmission *role)
{
    if(!r||!source_matches(c,i,role))return false;
    const MarvelCookedObjectPrefix *a=&c->objects[i].common;
    const char *end=memchr(r->name,0,sizeof r->name);
    return end&&(size_t)(end-r->name)==a->name.size&&
        !memcmp(r->name,a->name.data,a->name.size)&&
        memchr(r->type,0,sizeof r->type)&&!strcmp(r->type,role->carrier_type)&&
        r->kind==role->packed_kind&&r->data==role->packed_data&&
        r->flags==0&&r->box.x==0&&r->box.y==0&&r->box.w==0&&r->box.h==0&&
        (r->startActive==0||r->startActive==1)&&a->starts_active==(r->startActive!=0)&&
        a->x==r->pos[0]&&a->y==r->pos[1]&&a->z==r->pos[2];
}

bool marvel_stage01_native_scene_role_admit(MarvelStage01NativeSceneRole *a,
    Scene *s,const MarvelStage01TypedCatalog *c,size_t i,const LvlObject *r)
{
    MarvelStage01PlacedRoleEmission role;
    if(!a||!s||a->admitted||a->failed||a->scene||s->started||
       s->objectCount<0||s->objectCount>=SCENE_MAX_OBJECTS||
       s->levelCount<0||s->levelCount>=SCENE_MAX_OBJECTS||
       !row_matches(c,i,r,&role))return false;
    const MarvelCookedObjectPrefix *source=&c->objects[i].common;
    const int index=s->objectCount,level_index=s->levelCount;
    *a=(MarvelStage01NativeSceneRole){
        .obj={.vt=&role_vt,.kind=role.native_kind,.name=r->name,
              .active=source->starts_active,.startActive=source->starts_active,
              .pos={source->x,source->y,source->z},.initialPos={source->x,source->y,source->z}},
        .scene=s,.catalog=c,.native_row=r,.source_ordinal=i,.source_guid=source->id,
        .role=role.native_kind==OBJ_MARVEL_PLAYER_SPAWN_POINT?MARVEL_STAGE01_ROLE_SPAWN:
              role.native_kind==OBJ_MARVEL_ROOM_ENTRANCE?MARVEL_STAGE01_ROLE_ENTRANCE:MARVEL_STAGE01_ROLE_WAYPOINT,
        .player_index=-1
    };
    if(a->role==MARVEL_STAGE01_ROLE_WAYPOINT) {
        float origin[2];
        if(!marvel_stage01_write_waypoint_source(c,i,a->waypoints,CAMERA_MAX_WAYPOINTS,
                                               &a->waypoint_count,origin,&a->allow_go_indicator)) {
            a->failed=true;return false;
        }
    }
    sceneAdd(s,&a->obj);
    a->admitted=s->objectCount==index+1&&s->levelCount==level_index+1&&
        s->objects[index]==&a->obj&&s->level[level_index]==&a->obj&&a->obj.index==index;
    a->failed=!a->admitted;
    return a->admitted;
}
bool marvel_stage01_native_scene_role_member(const MarvelStage01NativeSceneRole *a,
    const Scene *s,const MarvelSceneIdentityOwner *ids,MarvelSceneIdentity id)
{
    SceneObject *o=NULL;MarvelStage01PlacedRoleEmission role;
    return member_now(a,s)&&a->obj.vt==&role_vt&&ids&&ids->scene==s&&
        row_matches(a->catalog,a->source_ordinal,a->native_row,&role)&&
        !memcmp(a->source_guid.identity,a->catalog->objects[a->source_ordinal].common.id.identity,
                sizeof a->source_guid.identity)&&
        marvel_scene_identity_resolve(ids,id,&o)&&o==&a->obj;
}
static bool checked_member_kind(const Scene *s,const SceneObject *o,ObjectKind kind)
{
    if(!o||o->kind!=kind||o->vt!=&role_vt)return false;
    return member_now((const MarvelStage01NativeSceneRole *)o,s);
}
static float source_length(float x,float y)
{
    const volatile float xx=x*x,yy=y*y;
    return (float)sqrt((double)(xx+yy));
}
bool marvel_stage01_native_scene_role_base_init(void *ctx,MarvelStage01NativeSceneRole *a)
{
    Scene*s=ctx;
    return member_now(a,s)&&marvel_stage01_plain_role_base_init(&a->obj,&a->original_base);
}
bool marvel_stage01_native_scene_role_init(MarvelStage01NativeSceneRole *a,
    Scene *s,bool (*base)(void *,MarvelStage01NativeSceneRole *),void *ctx)
{
    if(!member_now(a,s)||a->obj.initialized||a->original_init_done||!base||!ctx||
       !base(ctx,a)||!member_now(a,s)||!a->obj.initialized||!a->original_base.has_focus) {if(a)a->failed=true;return false;}
    if(a->role==MARVEL_STAGE01_ROLE_SPAWN) {
        if(a->player_index!=-1) {a->failed=true;return false;}
        bool found=false;
        /* Original PlayerSpawnPoint.Init (non-editor) asks first
         * unused nonnegative PlayerIndex in actual assignable scene
         * order; uninitialized actors still have constructor -1. */
        for(int candidate=0;candidate<=s->objectCount&&!found;++candidate) {
            bool used=false;
            for(int i=0;i<s->objectCount;++i) {
                SceneObject *o=s->objects[i];
                if(o->kind!=OBJ_MARVEL_PLAYER_SPAWN_POINT)continue;
                if(!checked_member_kind(s,o,OBJ_MARVEL_PLAYER_SPAWN_POINT)) {
                    a->failed=true;return false;
                }
                if(((MarvelStage01NativeSceneRole *)o)->player_index==candidate)used=true;
            }
            if(!used){a->player_index=candidate;found=true;}
        }
        if(!found) {a->failed=true;return false;}
    } else if(a->role==MARVEL_STAGE01_ROLE_WAYPOINT) {
        /* Source WaypointContainer.Init computes segment lengths and
         * normalized directions from its actual authored positions,
         * then accumulated ratios. No container origin addition. */
        a->length=0.0f;
        for(size_t i=1;i<a->waypoint_count;++i) {
            const float dx=a->waypoints[i].xy[0]-a->waypoints[i-1].xy[0];
            const float dy=a->waypoints[i].xy[1]-a->waypoints[i-1].xy[1];
            const float len=source_length(dx,dy);
            if(!isfinite(len)||len<=0.0f){a->failed=true;return false;}
            const float inv=1.0f/len;
            a->segments[i-1]=(CameraSegment){.length=len,.dirX=dx*inv,.dirY=dy*inv};
            a->length+=len;
        }
        if(!isfinite(a->length)||a->length<=0.0f){a->failed=true;return false;}
        for(size_t i=0;i+1<a->waypoint_count;++i) {
            CameraSegment *seg=&a->segments[i];
            seg->startRatio=i?a->segments[i-1].endRatio:0.0f;
            seg->endRatio=seg->startRatio+seg->length/a->length;
        }
    }
    a->original_init_done=true;
    return true;
}

bool marvel_stage01_native_waypoint_matches_camera(const MarvelStage01NativeSceneRole *a,
                                                    const StageCamera *camera)
{
    if(!a||!camera||a->role!=MARVEL_STAGE01_ROLE_WAYPOINT||!a->original_init_done||
       a->failed||a->waypoint_count!=(size_t)camera->waypointCount||a->length!=camera->pathLength)
        return false;
    for(size_t i=0;i<a->waypoint_count;++i) {
        if(a->waypoints[i].xy[0]!=camera->waypoints[i][0]||
           a->waypoints[i].xy[1]!=camera->waypoints[i][1])return false;
        if(i) {
            const CameraSegment *x=&a->segments[i-1],*y=&camera->segments[i-1];
            if(x->length!=y->length||x->dirX!=y->dirX||x->dirY!=y->dirY||
               x->startRatio!=y->startRatio||x->endRatio!=y->endRatio)return false;
        }
    }
    return true;
}
static bool read_role_identity(const MarvelSceneIdentityOwner *ids,SceneObject *o,
                               MarvelSceneIdentity *out)
{
    if(!ids||!ids->slots||!out||!o)return false;
    for(size_t i=0;i<ids->capacity;++i) {
        const MarvelSceneIdentitySlot *slot=ids->slots+i;
        if(slot->body!=o)continue;
        SceneObject *resolved=NULL;
        if(!slot->id||!marvel_scene_identity_resolve(ids,slot->id,&resolved)||resolved!=o)
            return false;
        *out=slot->id;return true;
    }
    return false;
}
bool marvel_stage01_visit_native_room_entrances(Scene *s,MarvelSceneIdentityOwner *ids,
    bool (*accept)(void *,MarvelStage01SceneRoleType,MarvelSceneIdentity,const char *,bool),void *ctx)
{
    if(!s||!ids||ids->scene!=s||!accept||!ctx||s->objectCount<0||
       s->objectCount>SCENE_MAX_OBJECTS)return false;
    bool first=true;
    for(int i=s->objectCount-1;i>=0;--i) {
        SceneObject *o=s->objects[i];
        if(!o)return false;
        if(o->kind!=OBJ_MARVEL_ROOM_ENTRANCE&&o->kind!=OBJ_MARVEL_PLAYER_SPAWN_POINT)continue;
        MarvelSceneIdentity id=0;
        if(!checked_member_kind(s,o,o->kind)||!read_role_identity(ids,o,&id)||
           !accept(ctx,((MarvelStage01NativeSceneRole *)o)->role,id,o->name,first))return false;
        first=false;
    }
    return !first;
}
bool marvel_stage01_average_native_spawn_points(Scene *s,const MarvelSceneIdentityOwner *ids,
                                                float out_xy[2])
{
    if(!s||!ids||ids->scene!=s||!out_xy||s->objectCount<0||s->objectCount>SCENE_MAX_OBJECTS)
        return false;
    float x=0.0f,y=0.0f;unsigned count=0;bool indexes[4]={0};
    for(int i=0;i<s->objectCount;++i) {
        SceneObject *o=s->objects[i];
        if(!o)return false;
        if(o->kind!=OBJ_MARVEL_PLAYER_SPAWN_POINT)continue;
        MarvelSceneIdentity id;
        if(!checked_member_kind(s,o,OBJ_MARVEL_PLAYER_SPAWN_POINT)||
           !read_role_identity(ids,o,&id))return false;
        const MarvelStage01NativeSceneRole *a=(const MarvelStage01NativeSceneRole *)o;
        if(!a->original_init_done||a->player_index<0||a->player_index>=4||
           indexes[a->player_index]||!isfinite(o->pos.x)||!isfinite(o->pos.y))return false;
        indexes[a->player_index]=true;
        x+=o->pos.x;y+=o->pos.y;++count;
    }
    if(count!=4||!isfinite(x)||!isfinite(y))return false;
    out_xy[0]=x/(float)count;out_xy[1]=y/(float)count;
    return true;
}
