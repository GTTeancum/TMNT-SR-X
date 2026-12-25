#include "marvel_stage01_room_owner.h"
#include "marvel_stage01_native_scene_roles.h"
#include "marvel_stage01_native_sound_trigger.h"
#include "marvel_level01_admitted_camera.h"
#include "marvel_stage01_product_level_format.h"
#include <limits.h>
#include <string.h>

static const char kStagePath[] = "stage/Level/Scene2d/Level01/Level01.stg";
static const char kRoomPath[] = "Level/Scene2d/Level01/Level01";

static bool reject(MarvelStage01RoomOwner *p)
{
    if (p && p->phase != MARVEL_STAGE01_ROOM_RETIRING &&
        p->phase != MARVEL_STAGE01_ROOM_RETIRED) {
        p->failed = true;
        if(p->phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF)p->phase = MARVEL_STAGE01_ROOM_FAILED;
    }
    return false;
}

static bool guid_equal(MarvelCookedGuid a, MarvelCookedGuid b)
{
    return memcmp(a.identity,b.identity,sizeof a.identity)==0;
}
static bool guid_known(MarvelCookedGuid a)
{
    for (size_t i=0;i<sizeof a.identity;++i)
        if (a.identity[i]) return true;
    return false;
}
static bool same_bytes(MarvelCookedBytes a, MarvelCookedBytes b)
{
    return a.data && a.size && a.data==b.data && a.size==b.size;
}
static bool role_at(const MarvelStage01TypedCatalog *c, size_t i,
                    MarvelCookedStageType type, const char *name)
{
    if (!c || !c->objects || i>=c->object_count ||
        c->object_count>c->object_capacity)
        return false;
    const MarvelStage01TypedActor *a=c->objects+i;
    return !a->is_texture && a->type==type &&
        guid_known(a->common.id) &&
        (!name || marvel_cooked_string_equals(a->common.name,name)) &&
        marvel_stage01_typed_actor(c,a->common.id)==a;
}
static bool source_plan(const MarvelStage01RoomPlan *p)
{
    if (!p||!p->package||!p->selection_owner||!p->admission||
        p->package->admission!=p->admission || !p->package->story ||
        !p->admission->expected_rooms || p->admission->expected_room_count!=1 ||
        p->admission->admitted || p->admission->admitted_size ||
        !p->original || !p->catalog || p->catalog->staged || !p->catalog->objects ||
        p->catalog->object_count>p->catalog->object_capacity ||
        !p->catalog->fields || !p->catalog->groups || !p->catalog->members ||
        p->catalog->field_count>p->catalog->field_capacity ||
        p->catalog->group_count>p->catalog->group_capacity ||
        p->catalog->member_count>p->catalog->member_capacity ||
        p->catalog->object_count!=p->original->scene.row_count ||
        !same_bytes(p->catalog->accepted_scene,p->original->scene_bytes) ||
        !p->original->has_collision || !p->original->has_ground ||
        !p->stage_path || strcmp(p->stage_path,kStagePath) ||
        !p->admission->expected_rooms[0].stage_path ||
        strcmp(p->admission->expected_rooms[0].stage_path,kStagePath) ||
        !p->independent_sheet_count || !p->joins || p->join_count!=412 ||
        p->join_count>SCENE_MAX_OBJECTS ||
        !role_at(p->catalog,p->camera_source,MARVEL_COOKED_STAGE_BEATEMUP_CAMERA,NULL) ||
        !role_at(p->catalog,p->intro_block_source,MARVEL_COOKED_STAGE_CAMERA_BLOCK,"Camblock_Intro") ||
        !role_at(p->catalog,p->intro_source,MARVEL_COOKED_STAGE_CUTSCENE_PLAYER,"IntroCutscene") ||
        !role_at(p->catalog,p->marker_source,MARVEL_COOKED_STAGE_CUTSCENE_NODE,"Player0Spawn"))
        return false;
    return true;
}

/* Actual product TLVL is the source-authenticated metadata dialect.
 * Keep metadata_only=1 immutable; source-owned runtime providers are
 * separately independently qualified before native materialization.
 * Never interpret absent original sections as stock LvlSettings. */
static bool level_spans(const void *bytes,size_t size)
{
    MarvelProductLevelView v;
    if(!marvel_product_level_profile_parse(bytes,size,&v)||!v.header||!v.trailer||
       v.trailer->metadata_only!=1)return false;
    const LvlHeader*h=v.header;
    return h->magic==LVL_MAGIC&&h->version==LVL_VERSION_MARVEL&&h->roomCount==1&&
       !h->settingsOffset&&!h->survivalOffset&&!h->howToPlayCount&&!h->survivalPortalCount&&
       h->objectCount==412&&!h->poolCount&&h->stringsOffset<=size;
}
static bool actor_join_plan(const MarvelStage01RoomPlan *p,
                            const void *bytes,size_t size)
{
    if (!level_spans(bytes,size))
        return false;
    const LvlHeader *h=bytes;
    const uint8_t *b=bytes;
    const LvlRoom *room=(const LvlRoom *)(b+h->roomsOffset);
    const LvlObject *rows=(const LvlObject *)(b+h->objectsOffset);
    size_t placed=0,blocks=0,cameras=0,intro_blocks=0,intros=0,markers=0,spawns=0,paths=0,curves=0,entrances=0,sounds=0;
    while (placed<h->objectCount && !(rows[placed].flags&LVL_OBJ_POOLED)) ++placed;
    if (placed!=p->join_count || room->firstObject!=0 ||
        room->objectCount!=(int32_t)placed ||
        !memchr(room->stagePath,0,sizeof room->stagePath) ||
        !memchr(room->scenePath,0,sizeof room->scenePath) ||
        strcmp(room->stagePath,p->stage_path) || strcmp(room->scenePath,kRoomPath))
        return false;
    for (size_t i=placed;i<h->objectCount;++i)
        if (!(rows[i].flags&LVL_OBJ_POOLED)) return false;
    for (size_t i=0;i<placed;++i) {
        const MarvelStage01ActorJoin *j=p->joins+i;
        const LvlObject *row=rows+i;
        if (j->emitted_index!=i || j->source_ordinal>=p->catalog->object_count ||
            j->packed_kind!=row->kind || j->packed_data!=row->data ||
            !guid_known(j->source_guid) ||
            !memchr(row->name,0,sizeof row->name) || !memchr(row->type,0,sizeof row->type))
            return false;
        const MarvelStage01TypedActor *a=p->catalog->objects+j->source_ordinal;
        if (!guid_equal(a->common.id,j->source_guid) ||
            marvel_stage01_typed_actor(p->catalog,j->source_guid)!=a ||
            !marvel_cooked_string_equals(a->common.name,row->name))
            return false;
        for (size_t k=0;k<i;++k)
            if (p->joins[k].source_ordinal==j->source_ordinal ||
                guid_equal(p->joins[k].source_guid,j->source_guid))
                return false;
        if (!a->is_texture && a->type==MARVEL_COOKED_STAGE_CAMERA_BLOCK) {
            if (j->native_kind!=OBJ_CAMBLOCK || row->kind!=LVL_OBJ_CAMBLOCK ||
                row->data<0 || (uint32_t)row->data>=h->camBlockCount)
                return false;
            ++blocks;
            if (j->source_ordinal==p->intro_block_source) ++intro_blocks;
        }
        if (!a->is_texture && a->type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA) {
            if (j->source_ordinal!=p->camera_source ||
                j->native_kind!=OBJ_CAMERA || row->kind!=LVL_OBJ_CAMERA)
                return false;
            ++cameras;
        }
        if (!a->is_texture && a->type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER) {
            if (j->native_kind!=OBJ_CUTSCENE || row->kind!=LVL_OBJ_CUTSCENE_PLAYER ||
                row->data<0 || (uint32_t)row->data>=h->cutscenePlayerCount)
                return false;
            if (j->source_ordinal==p->intro_source) ++intros;
        }
        if (!a->is_texture && a->type==MARVEL_COOKED_STAGE_CUTSCENE_NODE) {
            if (j->native_kind!=OBJ_MARVEL_CUTSCENE_NODE || row->kind!=LVL_OBJ_OTHER ||
                row->data!=-1)
                return false;
            if (j->source_ordinal==p->marker_source) ++markers;
        }
        if (!a->is_texture && (a->type==MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT ||
            a->type==MARVEL_COOKED_STAGE_ROOM_ENTRANCE || a->type==MARVEL_COOKED_STAGE_WAYPOINTS)) {
            MarvelStage01PlacedRoleEmission expected;
            if (!marvel_stage01_project_native_scene_role(p->catalog,j->source_ordinal,&expected) ||
                j->native_kind!=expected.native_kind || row->kind!=expected.packed_kind ||
                row->data!=expected.packed_data || strcmp(row->type,expected.carrier_type))
                return false;
            if (a->type==MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT) ++spawns;
            else if (a->type==MARVEL_COOKED_STAGE_WAYPOINTS) ++paths;
            else ++entrances;
        }
        if (!a->is_texture && a->type==MARVEL_COOKED_STAGE_CURVE) {
            if (j->native_kind!=OBJ_MARVEL_CURVE_OBJECT || row->kind!=LVL_OBJ_OTHER ||
                row->data!=-1 || strcmp(row->type,"CurveObject")) return false;
            ++curves;
        }
        if (!a->is_texture && a->type==MARVEL_COOKED_STAGE_SOUND_TRIGGER) {
            MarvelStage01SoundTriggerSource src;
            if (!marvel_stage01_sound_trigger_source(p->catalog,j->source_ordinal,&src)||
                j->native_kind!=OBJ_MARVEL_SOUND_TRIGGER||row->kind!=LVL_OBJ_OTHER||
                row->data!=-1||strcmp(row->type,"SoundTrigger")||
                row->box.x!=src.zone.x||row->box.y!=src.zone.y||row->box.w!=src.zone.w||
                row->box.h!=src.zone.h)return false;
            ++sounds;
        }
        /* A packed role is not itself provenance; don't let an unmatching
         * authored type become one of these special factory classes. */
        if ((row->kind==LVL_OBJ_CAMERA) !=
                (!a->is_texture && a->type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA) ||
            (row->kind==LVL_OBJ_CAMBLOCK) !=
                (!a->is_texture && a->type==MARVEL_COOKED_STAGE_CAMERA_BLOCK) ||
            (row->kind==LVL_OBJ_CUTSCENE_PLAYER) !=
                (!a->is_texture && a->type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER))
            return false;
        if (row->kind==LVL_OBJ_CAMBLOCK || row->kind==LVL_OBJ_CUTSCENE_PLAYER)
            for (size_t k=0;k<i;++k)
                if (rows[k].kind==row->kind && rows[k].data==row->data)
                    return false;
    }
    return blocks==16 && h->camBlockCount==16 && cameras==1 &&
           intro_blocks==1 && intros==1 && markers==1 && spawns==4 && paths==1 &&
           entrances==0 && curves==4 && sounds==3;
}

static bool same_selection(MarvelStage01RoomOwner *p,MarvelStage01SelectionVisit current)
{
    return p->selection_observed && current.original_story_handoff &&
        current.stage_data && current.catalog_generation &&
        current.stage_data==p->selection.stage_data &&
        current.catalog_generation==p->selection.catalog_generation;
}
static bool read_selected(void *opaque,const char *chosen,bool story,uint64_t *stage_data)
{
    MarvelStage01RoomOwner *p=opaque;
    MarvelStage01SelectionVisit current={0};
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_SELECTING || !stage_data ||
        !chosen || strcmp(chosen,p->plan->stage_path) || !story ||
        !p->ops->read_stage_selection(p->ops->ctx,&current) ||
        !same_selection(p,current))
        return false;
    *stage_data=current.stage_data;
    return true;
}
static bool source_active(MarvelStage01RoomOwner *p)
{
    MarvelStage01Id actual=0;
    return p && p->scene && p->scene_id &&
        p->ops->read_active_scene(p->ops->ctx,&actual) && actual==p->scene_id;
}

static bool native_member(MarvelStage01RoomOwner *p,MarvelSceneIdentity id,SceneObject **body)
{
    return p && p->scene && p->scene->nativeMembership==&p->membership &&
        p->identities.scene==p->scene && !p->membership.fault &&
        marvel_scene_identity_resolve(&p->identities,id,body);
}
static bool intro_marker_member(MarvelStage01RoomOwner *p)
{
    return p && p->marker && p->marker_id &&
        p->marker->catalog==p->plan->catalog &&
        p->marker->source_ordinal==p->plan->marker_source &&
        marvel_stage01_native_cutscene_node_member(p->marker,p->scene,
                                                  &p->identities,p->marker_id);
}
static bool all_live(MarvelStage01RoomOwner *);
static bool publish_live(void *opaque,const void *level,const struct Scene *scene,
                         const void *bytes,size_t extent)
{
    MarvelStage01RoomOwner *p=opaque;
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_READY || p->failed ||
        p->native_level!=level || p->scene!=scene || !scene || !bytes ||
        p->plan->admission->admitted!=bytes ||
        p->plan->admission->admitted_size!=extent || !source_active(p) ||
        !intro_marker_member(p) ||
        !cameraObjectProductResetReady(p->camera,p->scene) ||
        !p->intro || cutscenePlayerAuthoredFailed(p->intro) ||
        p->intro->authoredResolveCount!=1 || p->intro->authoredResetCount!=1 ||
        p->original_scene_reset_visits!=1 || p->repeated_reset_running ||
        !p->ops->publish_original_room(p->ops->ctx,p) ||
        p->phase!=MARVEL_STAGE01_ROOM_READY || p->original_scene_reset_visits!=2 || p->repeated_reset_running ||
        !source_active(p) || !all_live(p) || !intro_marker_member(p) ||
        !cameraObjectProductResetReady(p->camera,p->scene) || p->camera->productResetCount!=2 ||
        cutscenePlayerAuthoredFailed(p->intro) || p->intro->authoredResetCount!=2 ||
        !p->ops->verify_original_cinematics(p->ops->ctx,p,true))
        return reject(p);
    p->phase=MARVEL_STAGE01_ROOM_PUBLISHED;
    return true;
}
static void revoke_original(void *opaque)
{
    MarvelStage01RoomOwner *p=opaque;
    if (p && p->phase==MARVEL_STAGE01_ROOM_RETIRING)
        p->ops->revoke_original_room(p->ops->ctx,p);
}
static bool bytes_zero_slots(const MarvelStage01RoomStorage *s)
{
    for (size_t i=0;i<s->receipt_capacity;++i)
        if (s->receipts[i].actor_id || s->receipts[i].admitted_row) return false;
    for (size_t i=0;i<s->identity_capacity;++i)
        if (s->identity_slots[i].id || s->identity_slots[i].body ||
            s->identity_slots[i].owner_lifetime) return false;
    for (size_t i=0;i<s->node_capacity;++i)
        if (s->nodes[i].admitted || s->nodes[i].failed || s->nodes[i].scene) return false;
    for (size_t i=0;i<s->role_capacity;++i)
        if (s->roles[i].admitted || s->roles[i].failed || s->roles[i].scene) return false;
    for (size_t i=0;i<s->curve_capacity;++i)
        if (s->curves[i].admitted || s->curves[i].failed || s->curves[i].scene) return false;
    for(size_t i=0;i<s->sound_trigger_capacity;++i)
        if(s->sound_triggers[i].admitted||s->sound_triggers[i].scene||s->sound_triggers[i].failed)return false;
    if(s->sound_scene->scene||s->sound_scene->failed)return false;
    return true;
}
static bool storage_disjoint(MarvelStage01RoomOwner *p,const MarvelStage01RoomPlan *plan,
                             const MarvelStage01RoomOps *ops,const MarvelStage01RoomStorage *s)
{
    typedef struct {const void *ptr; size_t size;} Span;
    const Span writes[]={
        {p,sizeof *p},{s->room_serial,sizeof *s->room_serial},
        {s->native_serial,sizeof *s->native_serial},{s->actor_serial,sizeof *s->actor_serial},
        {s->receipts,s->receipt_capacity*sizeof s->receipts[0]},
        {s->identity_slots,s->identity_capacity*sizeof s->identity_slots[0]},
        {s->nodes,s->node_capacity*sizeof s->nodes[0]},
        {s->roles,s->role_capacity*sizeof s->roles[0]},
        {s->curves,s->curve_capacity*sizeof s->curves[0]},
        {s->curve_keys,s->curve_key_capacity*sizeof s->curve_keys[0]},
        {s->sound_triggers,s->sound_trigger_capacity*sizeof s->sound_triggers[0]},
        {s->sound_scene,sizeof *s->sound_scene}
    };
    const Span retained[]={
        {s,sizeof *s},{plan,sizeof *plan},{ops,sizeof *ops},{s->sound_ops,sizeof *s->sound_ops},
        {plan->admission,sizeof *plan->admission},{plan->package,sizeof *plan->package},
        {plan->original,sizeof *plan->original},{plan->catalog,sizeof *plan->catalog},
        {plan->joins,plan->join_count*sizeof plan->joins[0]},
        {plan->catalog->accepted_scene.data,plan->catalog->accepted_scene.size},
        {plan->original->playfield_bytes.data,plan->original->playfield_bytes.size},
        {plan->admission->expected_level.decoded,plan->admission->expected_level.decoded_size},
        {plan->admission->expected_rooms, sizeof plan->admission->expected_rooms[0]},
        {plan->admission->expected_rooms[0].bytes,plan->admission->expected_rooms[0].size}
    };
    for (size_t i=0;i<sizeof writes/sizeof writes[0];++i) {
        for (size_t j=0;j<i;++j)
            if (!marvel_level_stage_disjoint(writes[i].ptr,writes[i].size,writes[j].ptr,writes[j].size))
                return false;
        for (size_t j=0;j<sizeof retained/sizeof retained[0];++j)
            if (!marvel_level_stage_disjoint(writes[i].ptr,writes[i].size,
                                             retained[j].ptr,retained[j].size))
                return false;
    }
    return true;
}
bool marvel_stage01_room_owner_configure(MarvelStage01RoomOwner *p,
    const MarvelStage01RoomPlan *plan,const MarvelStage01RoomOps *ops,
    const MarvelStage01RoomStorage *s)
{
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_EMPTY || p->plan || p->ops ||
        p->membership.scene || !source_plan(plan) || !ops || !s ||
        !ops->read_stage_selection || !ops->read_original_launch_ready ||
        !ops->qualify_native_level || !ops->prepare_original_resources || !ops->qualify_native_actor ||
        !ops->bind_original_actor_visual || !ops->finish_original_draw ||
        !ops->read_scene_identity || !ops->read_active_scene ||
        !ops->prepare_typed_actors || !ops->verify_original_cinematics || !ops->init_original_cinematic_actor || !ops->reset_original_camera ||
        !ops->run_original_room_lifecycle || !ops->publish_original_room ||
        !ops->revoke_original_room ||
        !s->room_serial || !s->native_serial || !s->actor_serial ||
        s->room_serial==s->native_serial || s->room_serial==s->actor_serial ||
        s->native_serial==s->actor_serial ||
        !s->receipts || s->receipt_capacity<plan->join_count ||
        s->receipt_capacity>SIZE_MAX/sizeof s->receipts[0] ||
        !s->identity_slots || s->identity_capacity<SCENE_MAX_OBJECTS ||
        s->identity_capacity>UINT32_MAX ||
        s->identity_capacity>SIZE_MAX/sizeof s->identity_slots[0] ||
        !s->nodes || !s->node_capacity ||
        s->node_capacity>SIZE_MAX/sizeof s->nodes[0] ||
        !s->roles || s->role_capacity<5 || s->role_capacity>SIZE_MAX/sizeof s->roles[0] ||
        !s->curves || s->curve_capacity<4 || s->curve_capacity>SIZE_MAX/sizeof s->curves[0] ||
        !s->curve_keys || s->curve_capacity>SIZE_MAX/4 || s->curve_key_capacity<4*s->curve_capacity ||
        s->curve_key_capacity>SIZE_MAX/sizeof s->curve_keys[0] ||
        !s->sound_triggers||s->sound_trigger_capacity<3||s->sound_trigger_capacity>SIZE_MAX/sizeof s->sound_triggers[0]||
        !s->sound_scene||!s->sound_ops||!s->sound_ops->ctx||!s->sound_ops->play_original_sound||
        !s->sound_ops->body_lifecycle||
        !storage_disjoint(p,plan,ops,s) || !bytes_zero_slots(s))
        return false;
    p->plan=plan;
    p->ops=ops;
    p->storage=*s;
    p->launch=(MarvelProductLevelLaunch){
        .owner=p,.package=plan->package,.origins=plan->selection_owner,
        .admission=plan->admission,.read_selected_stage=read_selected,
        .publish_live=publish_live,.revoke_live=revoke_original
    };
    return true;
}

static bool select_stage(void *opaque,const GameStory *story,const char **out)
{
    MarvelStage01RoomOwner *p=opaque;
    MarvelStage01SelectionVisit current={0};
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_EMPTY || p->selection_observed ||
        !p->plan || !p->ops || !story || story->intro || !out ||
        !p->ops->read_stage_selection(p->ops->ctx,&current) ||
        !current.stage_data || !current.catalog_generation || !current.original_story_handoff ||
        !marvel_packaged_level_matches_stage(p->plan->selection_owner,
            p->plan->package,current.stage_data,true) ||
        !p->ops->read_original_launch_ready(p->ops->ctx,&current))
        return false;
    p->selection=current;
    p->selection_observed=true; /* no room ownership or file read yet */
    *out=p->plan->stage_path;
    return true;
}
static bool select_keys(void *opaque,const char *chosen,bool story,char *base,size_t base_cap,
                        char *selected,size_t selected_cap)
{
    MarvelStage01RoomOwner *p=opaque;
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_EMPTY || !p->selection_observed)
        return false;
    p->phase=MARVEL_STAGE01_ROOM_SELECTING;
    if (!marvel_product_level_select_keys(&p->launch,chosen,story,base,base_cap,
                                         selected,selected_cap))
        return reject(p);
    p->phase=MARVEL_STAGE01_ROOM_LEVEL_KEY;
    return true;
}
/* Distinct product admission, same authorized exact writer lease. The
 * generic stock Level helper intentionally rejects this dialect. Keep
 * its ordinary TMNT callers and LVL_VERSION guard unchanged. */
static bool product_admit_decoded(MarvelProductLevelLaunch*l,const char*path,const void*bytes,size_t size)
{
    if(!l||l->phase!=MARVEL_PRODUCT_LEVEL_KEY)return false;
    l->phase=MARVEL_PRODUCT_LEVEL_CHECKING;
    MarvelLevelStageAdmission*a=l->admission;
    if(!a||a->admitted||a->admitted_size||a->expected_room_count!=1||!a->expected_rooms||
       a->native_room_limit<1||!path||!a->expected_level.selected_path||
       strcmp(path,a->expected_level.selected_path)||!a->expected_level.decoded||size!=a->expected_level.decoded_size||
       !marvel_level_stage_attempt_storage_isolated(a,path,bytes,size)||!level_spans(bytes,size)||
       memcmp(bytes,a->expected_level.decoded,size))return false;
    const LvlHeader*h=bytes;
    if(h->roomExitCount||h->poolCount)return false;
    const LvlRoom*room=(const LvlRoom*)((const uint8_t*)h+h->roomsOffset);
    const MarvelExpectedStageLease*expected=a->expected_rooms;
    if(!expected->stage_path||!expected->bytes||!expected->size||!memchr(room->stagePath,0,sizeof room->stagePath)||
       strcmp(room->stagePath,expected->stage_path))return false;
    a->admitted=bytes;a->admitted_size=size;l->phase=MARVEL_PRODUCT_LEVEL_DECODED;return true;
}
static bool product_stage_match(const MarvelLevelStageAdmission*a,const void*actual,size_t extent,unsigned room,
    const char*path,const void*stage,size_t size)
{
    if(!a||!a->admitted||a->admitted!=actual||a->admitted_size!=extent||a->expected_room_count!=1||room||
       !a->expected_rooms||!stage||!size||!level_spans(actual,extent))return false;
    const LvlHeader*h=actual;
    const LvlRoom*r=(const LvlRoom*)((const uint8_t*)h+h->roomsOffset);
    const MarvelExpectedStageLease*expected=a->expected_rooms;
    return path==r->stagePath&&memchr(r->stagePath,0,sizeof r->stagePath)&&expected->stage_path&&
       !strcmp(path,expected->stage_path)&&expected->bytes&&expected->size==size&&!memcmp(stage,expected->bytes,size);
}
static bool product_admit_stage(MarvelProductLevelLaunch*l,const void*actual,size_t extent,unsigned room,
    const char*path,const void*stage,size_t size)
{
    if(!l||l->phase!=MARVEL_PRODUCT_LEVEL_DECODED)return false;
    if(room!=l->rooms_seen||!product_stage_match(l->admission,actual,extent,room,path,stage,size)){
       l->phase=MARVEL_PRODUCT_LEVEL_CHECKING;return false;}
    ++l->rooms_seen;return true;
}
bool marvel_stage01_room_admit_level(void *opaque,const char *path,const void *bytes,size_t size)
{
    MarvelStage01RoomOwner *p=opaque;
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_LEVEL_KEY ||
        !product_admit_decoded(&p->launch,path,bytes,size) ||
        !actor_join_plan(p->plan,bytes,size) ||
        !p->ops->qualify_native_level(p->ops->ctx,p,bytes,size))
        return reject(p);
    p->phase=MARVEL_STAGE01_ROOM_LEVEL_DECODED;
    return true;
}
static bool admit_stage(void *opaque,const void *level,size_t level_size,unsigned room,
                        const char *path,const void *stage,size_t stage_size)
{
    MarvelStage01RoomOwner *p=opaque;
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_LEVEL_DECODED || room ||
        !product_admit_stage(&p->launch,level,level_size,room,path,stage,stage_size))
        return reject(p);
    MarvelTstgAdoptedTerrain verified;
    if(!marvel_stage01_tstg_preflight_matched_terrain(p->plan->original,stage,stage_size,&verified))
        return reject(p);
    p->phase=MARVEL_STAGE01_ROOM_STAGE_ADMITTED;
    return true;
}
static bool prepare_room(void *opaque,const void *level,size_t level_size,unsigned room,
                         const char *path,const void *native_stage,size_t stage_extent,Scene *scene)
{
    MarvelStage01RoomOwner *p=opaque;
    const Stage *stage=native_stage;
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_STAGE_ADMITTED || room ||
        !stage || !scene || !scene->map || scene->objectCount || scene->started ||
        p->scene || p->stage || *p->storage.room_serial==UINT64_MAX ||
        !product_stage_match(p->plan->admission,level,level_size,room,
                                      path,stage->blob,stage_extent) ||
        !marvel_stage01_prepare_live_room(p->plan->original,room,path,stage,stage_extent,
            scene,scene->map,p->plan->independent_sheet_count,&p->prepared))
        return reject(p);
    p->stage=stage;
    p->stage_extent=stage_extent;
    p->scene=scene;
    p->room_generation=++*p->storage.room_serial;
    if (!marvel_stage01_install_native_membership(scene,&p->membership,&p->identities,
            p->storage.identity_slots,p->storage.identity_capacity,
            p->storage.native_serial,p->storage.actor_serial))
        return reject(p);
    p->phase=MARVEL_STAGE01_ROOM_STAGED;
    return true;
}

static bool prepare_resources(void *opaque,void *level,Scene *scene)
{
    MarvelStage01RoomOwner *p=opaque;
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_STAGED || p->failed ||
        !level || !scene || scene!=p->scene || p->native_level ||
        p->resources_prepared || scene->objectCount ||
        scene->nativeMembership!=&p->membership || p->membership.fault)
        return reject(p);
    p->native_level=level;
    /* Actual selected retained source scene identity is available before
       source class construction, after native Level owner is known.
       Separate from the original eventual Scene2d.Init Active store. */
    if(!p->ops->read_scene_identity(p->ops->ctx,p,&p->scene_id)||!p->scene_id)return reject(p);
    if (!p->ops->prepare_original_resources(p->ops->ctx,p))
        return reject(p);
    p->resources_prepared=true;
    return true;
}

static const MarvelStage01ActorJoin *factory_row(MarvelStage01RoomOwner *p,void *level,
                                               unsigned room,unsigned index,const void *row,
                                               Scene *scene)
{
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_STAGED || p->failed || room ||
        !p->resources_prepared || !level || !row || scene!=p->scene || !scene ||
        scene->nativeMembership!=&p->membership || p->membership.fault ||
        (p->native_level && p->native_level!=level) || index>=p->plan->join_count ||
        index!=p->receipt_count)
        return NULL;
    const LvlHeader *h=p->plan->admission->admitted;
    if (!h) return NULL;
    const LvlObject *objects=(const LvlObject *)((const uint8_t *)h+h->objectsOffset);
    const MarvelStage01ActorJoin *j=p->plan->joins+index;
    if (row!=objects+index || j->emitted_index!=index)
        return NULL;
    p->native_level=level;
    return j;
}
static MarvelStage01NativeCutsceneNode *native_node(MarvelStage01RoomOwner *p,const SceneObject *o)
{
    for (size_t i=0;i<p->node_count;++i)
        if (&p->storage.nodes[i].obj==o)
            return &p->storage.nodes[i];
    return NULL;
}
static bool construct_actor(void *opaque,void *level,unsigned room,unsigned index,
                            const void *raw,Scene *scene,SceneObject **out)
{
    MarvelStage01RoomOwner *p=opaque;
    const MarvelStage01ActorJoin *j=factory_row(p,level,room,index,raw,scene);
    if (!j || !out)
        return reject(p);
    const MarvelStage01TypedActor *a=p->plan->catalog->objects+j->source_ordinal;
    if (!a->is_texture && a->type==MARVEL_COOKED_STAGE_CUTSCENE_NODE) {
        if (p->node_count>=p->storage.node_capacity)
            return reject(p);
        MarvelStage01NativeCutsceneNode *node=&p->storage.nodes[p->node_count++];
        if (!marvel_stage01_native_cutscene_node_admit(node,scene,p->plan->catalog,
                                                     j->source_ordinal,raw))
            return reject(p);
        *out=&node->obj;
        return true;
    }
    if (!a->is_texture && (a->type==MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT ||
        a->type==MARVEL_COOKED_STAGE_ROOM_ENTRANCE || a->type==MARVEL_COOKED_STAGE_WAYPOINTS)) {
        if (p->role_count>=p->storage.role_capacity) return reject(p);
        MarvelStage01NativeSceneRole *role=p->storage.roles+p->role_count;
        if (!marvel_stage01_native_scene_role_admit(role,scene,p->plan->catalog,j->source_ordinal,raw))
            return reject(p);
        ++p->role_count;
        *out=&role->obj;
        return true;
    }
    if (!a->is_texture && a->type==MARVEL_COOKED_STAGE_CURVE) {
        if (p->curve_count>=p->storage.curve_capacity) return reject(p);
        MarvelStage01NativeCurve *curve=p->storage.curves+p->curve_count;
        if (!marvel_stage01_native_curve_admit(curve,scene,p->plan->catalog,j->source_ordinal,raw,
             p->storage.curve_keys+4*p->curve_count,4)) return reject(p);
        ++p->curve_count;
        *out=&curve->obj;
        return true;
    }
    if (!a->is_texture && a->type==MARVEL_COOKED_STAGE_SOUND_TRIGGER) {
        if(p->sound_trigger_count>=p->storage.sound_trigger_capacity)return reject(p);
        MarvelStage01NativeSoundTrigger *t=p->storage.sound_triggers+p->sound_trigger_count;
        if(!marvel_stage01_native_sound_trigger_admit(t,scene,p->plan->catalog,j->source_ordinal,raw,
                                                      p->storage.sound_ops))return reject(p);
        ++p->sound_trigger_count;*out=&t->obj;return true;
    }
    if (!p->ops->construct_original_actor ||
        !p->ops->construct_original_actor(p->ops->ctx,p,j,a,raw,out) || !*out)
        return reject(p);
    return true;
}
static bool record_actor(MarvelStage01RoomOwner *p,const MarvelStage01ActorJoin *j,
                         const LvlObject *row,SceneObject *actual)
{
    if (!j || !actual || actual->initialized || actual->pooled || actual->transient ||
        actual->kind!=j->native_kind ||
        p->storage.receipts[j->emitted_index].actor_id)
        return reject(p);
    MarvelSceneIdentity id=0;
    const MarvelStage01TypedActor *a=p->plan->catalog->objects+j->source_ordinal;
    if (!marvel_scene_identity_bind(&p->identities,actual,&id))
        return reject(p);
    MarvelStage01NativeCutsceneNode *node=NULL;
    if (!a->is_texture && a->type==MARVEL_COOKED_STAGE_CUTSCENE_NODE) {
        node=native_node(p,actual);
        if (!node || node->source_ordinal!=j->source_ordinal ||
            node->native_row!=row ||
            !marvel_stage01_native_cutscene_node_member(node,p->scene,&p->identities,id))
            return reject(p);
    } else if (!a->is_texture && (a->type==MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT ||
        a->type==MARVEL_COOKED_STAGE_ROOM_ENTRANCE || a->type==MARVEL_COOKED_STAGE_WAYPOINTS)) {
        MarvelStage01NativeSceneRole *role=NULL;
        for(size_t i=0;i<p->role_count;++i)
            if (&p->storage.roles[i].obj==actual) role=p->storage.roles+i;
        if (!role || role->source_ordinal!=j->source_ordinal || role->native_row!=row ||
            !marvel_stage01_native_scene_role_member(role,p->scene,&p->identities,id)) return reject(p);
    } else if (!a->is_texture && a->type==MARVEL_COOKED_STAGE_CURVE) {
        MarvelStage01NativeCurve *curve=NULL;
        for(size_t i=0;i<p->curve_count;++i)
            if (&p->storage.curves[i].obj==actual) curve=p->storage.curves+i;
        if (!curve || curve->source_ordinal!=j->source_ordinal || curve->native_row!=row ||
            !marvel_stage01_native_curve_member(curve,p->scene,&p->identities,id)) return reject(p);
    } else if (!a->is_texture && a->type==MARVEL_COOKED_STAGE_SOUND_TRIGGER) {
        MarvelStage01NativeSoundTrigger *t=NULL;
        for(size_t i=0;i<p->sound_trigger_count;++i)
            if(&p->storage.sound_triggers[i].obj==actual)t=p->storage.sound_triggers+i;
        if(!t||t->source.source_ordinal!=j->source_ordinal||t->native_row!=row||
           !marvel_stage01_native_sound_trigger_member(t,p->scene,&p->identities,id))return reject(p);
    } else if (!p->ops->qualify_native_actor(p->ops->ctx,p,j,a,actual)) {
        return reject(p);
    }
    SceneObject *readback=NULL;
    if (!native_member(p,id,&readback) || readback!=actual)
        return reject(p);
    p->storage.receipts[j->emitted_index]=(MarvelStage01ActorReceipt){id,row};
    ++p->receipt_count;
    if(!p->ops->bind_original_actor_visual(p->ops->ctx,p,j->emitted_index,row,actual))return reject(p);
    if (j->source_ordinal==p->plan->intro_block_source)
        p->intro_block_id=id;
    if (j->source_ordinal==p->plan->intro_source) {
        if (actual->kind!=OBJ_CUTSCENE || p->intro_id) return reject(p);
        p->intro=(CutscenePlayer *)actual;
        p->intro_id=id;
    }
    if (j->source_ordinal==p->plan->marker_source) {
        if (!node || p->marker_id) return reject(p);
        p->marker=node;
        p->marker_id=id;
    }
    return true;
}
bool marvel_stage01_room_verify_actor_join(void *opaque,const Scene *scene,size_t emitted,
    const LvlObject *row,const SceneObject *actor)
{
    MarvelStage01RoomOwner *p=opaque;SceneObject *current=NULL;
    if(!p||p->failed||p->scene!=scene||!scene||!row||!actor||emitted>=p->plan->join_count||
       emitted>=p->storage.receipt_capacity||
       p->phase<MARVEL_STAGE01_ROOM_STAGED||p->phase>MARVEL_STAGE01_ROOM_PUBLISHED)return false;
    const MarvelStage01ActorReceipt *r=p->storage.receipts+emitted;
    return r->admitted_row==row&&r->actor_id&&native_member(p,r->actor_id,&current)&&
        current==actor&&actor->kind==p->plan->joins[emitted].native_kind;
}
static bool camera_reset(void *opaque,CameraObject *camera,Scene *scene)
{
    MarvelStage01RoomOwner *p=opaque;
    SceneObject *body=NULL;
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED ||
        p->camera!=camera || p->scene!=scene || !source_active(p) ||
        !native_member(p,p->camera_id,&body) || body!=&camera->obj ||
        !p->ops->reset_original_camera(p->ops->ctx,p,camera))
        return reject(p);
    return true;
}
static bool camera_shell(const Scene*s,const CameraObject*c)
{
    if(!s||!c||c->obj.kind!=OBJ_CAMERA||c->obj.initialized||c->obj.index<0||
       c->obj.index>=s->objectCount||s->objects[c->obj.index]!=&c->obj)return false;
    size_t count=0;
    for(int i=0;i<s->objectCount;++i)if(s->objects[i]&&s->objects[i]->kind==OBJ_CAMERA)++count;
    return count==1;
}
static bool admit_camera(void *opaque,void *level,unsigned room,unsigned index,
                         const void *raw,Scene *scene,CameraObject *camera)
{
    MarvelStage01RoomOwner *p=opaque;
    const MarvelStage01ActorJoin *j=factory_row(p,level,room,index,raw,scene);
    if (!j || j->source_ordinal!=p->plan->camera_source || p->camera ||
        !camera_shell(scene,camera)||!record_actor(p,j,raw,&camera->obj))
        return reject(p);
    p->camera=camera;p->camera_id=p->storage.receipts[index].actor_id;
    return true;
}
bool marvel_stage01_room_bind_original_camera_reset(MarvelStage01RoomOwner *p,CameraObject *camera)
{
    SceneObject *actual=NULL;
    return (p&&p->phase==MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&!p->failed&&source_active(p)&&
       camera&&camera==p->camera&&camera->obj.initialized&&native_member(p,p->camera_id,&actual)&&actual==&camera->obj&&
       cameraObjectBindProductReset(camera,p->scene,camera_reset,p))||reject(p);
}
static bool admit_actor(void *opaque,void *level,unsigned room,unsigned index,
                        const void *raw,Scene *scene,SceneObject *actor)
{
    MarvelStage01RoomOwner *p=opaque;
    const MarvelStage01ActorJoin *j=factory_row(p,level,room,index,raw,scene);
    return j ? record_actor(p,j,raw,actor) : reject(p);
}
static bool all_live(MarvelStage01RoomOwner *p)
{
    if (!p || !p->scene || p->receipt_count!=p->plan->join_count || p->membership.fault)
        return false;
    for (size_t i=0;i<p->receipt_count;++i) {
        SceneObject *actor=NULL;
        const MarvelStage01ActorReceipt *r=p->storage.receipts+i;
        if (!r->admitted_row || !native_member(p,r->actor_id,&actor) ||
            !actor || actor->kind!=p->plan->joins[i].native_kind)
            return false;
    }
    return true;
}
static bool prepare_actors(void *opaque,void *level,Scene *scene,unsigned room_count)
{
    MarvelStage01RoomOwner *p=opaque;MarvelStage01Id retained_scene_id=0;
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_STAGED || room_count!=1 ||
        p->native_level!=level || p->scene!=scene || !all_live(p) || !p->camera_id ||
        !p->intro_block_id || !p->intro_id || !p->intro || p->role_count!=5 || p->curve_count!=4 || p->sound_trigger_count!=3 ||
        !intro_marker_member(p) || !p->scene_id||!p->ops->read_scene_identity(p->ops->ctx,p,&retained_scene_id) ||
        retained_scene_id!=p->scene_id)
        return reject(p);
    /* Real original SoundTrigger body owner provides source CollisionManager
       contact; never install the older extra productContactPhase shortcut. */
    if(!p->storage.sound_ops->body_lifecycle||scene->productContactPhase||scene->productContactCtx)
        return reject(p);
    if(!p->ops->finish_original_draw(p->ops->ctx,p)||!all_live(p))return reject(p);
    p->phase=MARVEL_STAGE01_ROOM_FACTORY_BOUND;
    if(!p->ops->prepare_typed_actors(p->ops->ctx,p)||!all_live(p)||!intro_marker_member(p)||
       !p->ops->verify_original_cinematics(p->ops->ctx,p,false))return reject(p);
    for(size_t i=0;i<p->receipt_count;++i){
        SceneObject *body=NULL;
        if(!native_member(p,p->storage.receipts[i].actor_id,&body)||!body||body->initialized)return reject(p);
        if(body->kind==OBJ_CUTSCENE){
            const CutscenePlayer *cp=(const CutscenePlayer*)body;
            if(!cp->sourceClassShell||cp->sourceClassInitAttempted||cp->authoredDriver||
               cp->authoredResolveCount||cp->authoredResetCount||cp->authoredDriverFailed)return reject(p);
        }
    }
    return true;
}
bool marvel_stage01_room_init_static_role(MarvelStage01RoomOwner *p,MarvelSceneIdentity id,
    bool (*base)(void *,MarvelStage01NativeSceneRole *),void *ctx)
{
    SceneObject *actual=NULL;
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED || !source_active(p) ||
        !native_member(p,id,&actual)) return reject(p);
    for(size_t i=0;i<p->role_count;++i) {
        MarvelStage01NativeSceneRole *role=p->storage.roles+i;
        if (&role->obj!=actual) continue;
        if (!marvel_stage01_native_scene_role_member(role,p->scene,&p->identities,id) ||
            !marvel_stage01_native_scene_role_init(role,p->scene,base,ctx)) return reject(p);
        if (role->role==MARVEL_STAGE01_ROLE_WAYPOINT &&
            !marvel_stage01_native_waypoint_matches_camera(role,p->scene->camera)) return reject(p);
        return true;
    }
    return reject(p);
}
bool marvel_stage01_room_init_sound_trigger(MarvelStage01RoomOwner *p,MarvelSceneIdentity id,
    bool (*base)(void *,SceneObject *),void *ctx)
{
    SceneObject *actual=NULL;
    if(!p||p->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||!source_active(p)||
       !native_member(p,id,&actual))return reject(p);
    for(size_t i=0;i<p->sound_trigger_count;++i) {
        MarvelStage01NativeSoundTrigger *t=p->storage.sound_triggers+i;
        if(&t->obj!=actual)continue;
        if(!marvel_stage01_native_sound_trigger_member(t,p->scene,&p->identities,id)||
           !marvel_stage01_native_sound_trigger_init(t,base,ctx))return reject(p);
        return true;
    }
    return reject(p);
}
bool marvel_stage01_room_resolve_cinematic(MarvelStage01RoomOwner *p,MarvelSceneIdentity id)
{
    SceneObject *body=NULL;
    if(!p||p->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||!source_active(p)||!id||
       !native_member(p,id,&body)||!body||body->kind!=OBJ_CUTSCENE||body->initialized)return reject(p);
    CutscenePlayer *cp=(CutscenePlayer*)body;
    if(!cp->sourceClassShell||cp->sourceClassInitAttempted||cp->authoredDriver||
       cp->authoredResolveCount||cp->authoredResetCount||cp->authoredDriverFailed||
       !p->ops->init_original_cinematic_actor(p->ops->ctx,p,id)||!body->initialized||
       !cp->sourceClassInitAttempted||!cp->authoredDriver||cp->authoredResolveCount!=1||cp->authoredResetCount||
       cp->authoredDriverFailed)return reject(p);
    return true;
}
bool marvel_stage01_room_resolve_intro(MarvelStage01RoomOwner *p)
{
    return (p&&p->intro&&p->intro_id&&intro_marker_member(p)&&marvel_stage01_room_resolve_cinematic(p,p->intro_id))||reject(p);
}
bool marvel_stage01_room_reset_camera_queue(MarvelStage01RoomOwner *p,CameraObject *camera)
{
    SceneObject *actual_camera=NULL,*intro=NULL;
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED ||
        !source_active(p) || camera!=p->camera ||
        !native_member(p,p->camera_id,&actual_camera) || actual_camera!=&camera->obj ||
        !native_member(p,p->intro_block_id,&intro) || intro->kind!=OBJ_CAMBLOCK)
        return reject(p);
    CamBlock *blocks[16];
    size_t count=0;
    for (size_t i=0;i<p->receipt_count;++i) {
        if (p->plan->joins[i].native_kind!=OBJ_CAMBLOCK) continue;
        SceneObject *actor=NULL;
        if (count==16 || !native_member(p,p->storage.receipts[i].actor_id,&actor) ||
            actor->kind!=OBJ_CAMBLOCK)
            return reject(p);
        blocks[count++]=(CamBlock *)actor;
    }
    return cameraObjectResetStage01Queue(camera,p->scene,blocks,count,
                                         (CamBlock *)intro) || reject(p);
}
static bool run_lifecycle(void *opaque,void *level,Scene *scene)
{
    MarvelStage01RoomOwner *p=opaque;
    if (!p || p->phase!=MARVEL_STAGE01_ROOM_FACTORY_BOUND ||
        p->native_level!=level || p->scene!=scene || !all_live(p) ||
        !p->ops->verify_original_cinematics(p->ops->ctx,p,false))
        return reject(p);
    p->phase=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED;
    if (!p->ops->run_original_room_lifecycle(p->ops->ctx,p) ||
        p->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED || p->failed ||
        !source_active(p) || !scene->started ||
        !all_live(p) || !intro_marker_member(p) ||
        !cameraObjectProductResetReady(p->camera,scene) ||
        cutscenePlayerAuthoredFailed(p->intro) ||
        p->intro->authoredResolveCount!=1 || p->intro->authoredResetCount!=1 ||
        !p->ops->verify_original_cinematics(p->ops->ctx,p,true))
        return reject(p);
    for(size_t i=0;i<p->role_count;++i)
        if (!p->storage.roles[i].original_init_done || p->storage.roles[i].failed) return reject(p);
    if(scene->productContactPhase||scene->productContactCtx||!p->storage.sound_ops->body_lifecycle)
        return reject(p);
    for(size_t i=0;i<p->receipt_count;++i){
        SceneObject *body=NULL;
        if(!native_member(p,p->storage.receipts[i].actor_id,&body)||!body||!body->initialized||body->disposed)return reject(p);
    }
    for(size_t i=0;i<p->sound_trigger_count;++i) {
        const MarvelStage01NativeSoundTrigger *t=p->storage.sound_triggers+i;
        if(!t->original_init_done||t->failed||!t->rigid.constructed||!t->rigid.allocation||t->body_type!=COL_TRIGGER||t->body_mask!=COL_PLAYER||
           t->collide_with_tiles!=0)return reject(p);
    }
    float spawn_average[2];
    if (!marvel_stage01_average_native_spawn_points(scene,&p->identities,spawn_average)) return reject(p);
    p->original_scene_reset_visits=1;
    p->phase=MARVEL_STAGE01_ROOM_READY; /* private room, not mounted gameplay */
    return true;
}
bool marvel_stage01_room_run_original_second_reset(MarvelStage01RoomOwner*p,void*ctx,
    bool(*owns_outer_visit)(void*,const MarvelStage01RoomOwner*,unsigned),
    bool(*run_reset_only)(void*,MarvelStage01RoomOwner*))
{
    if(!p||p->failed||p->phase!=MARVEL_STAGE01_ROOM_READY||p->original_scene_reset_visits!=1||
       p->repeated_reset_running||!p->selection_observed||!p->selection.original_story_handoff||
       !p->scene||!p->scene->started||!p->native_level||!source_active(p)||!all_live(p)||
       !ctx||!owns_outer_visit||!run_reset_only||!owns_outer_visit(ctx,p,2))return false;
    p->repeated_reset_running=true;
    p->phase=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED;
    if(!run_reset_only(ctx,p)||p->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||p->failed||
       !source_active(p)||!all_live(p)||!intro_marker_member(p)||!p->scene->started||
       !cameraObjectProductResetReady(p->camera,p->scene)||p->camera->productResetCount!=2||
       cutscenePlayerAuthoredFailed(p->intro)||p->intro->authoredResolveCount!=1||
       p->intro->authoredResetCount!=2||!p->ops->verify_original_cinematics(p->ops->ctx,p,true)||
       !owns_outer_visit(ctx,p,2))return reject(p);
    p->original_scene_reset_visits=2;
    p->repeated_reset_running=false;p->phase=MARVEL_STAGE01_ROOM_READY;
    return true;
}
static bool publish_adopted(void *opaque,const void *native_level,const Scene *scene,
                            const void *actual,size_t size)
{
    MarvelStage01RoomOwner *p=opaque;
    if (!p || p->original_scene_reset_visits!=1 || p->repeated_reset_running || !marvel_product_level_publish(&p->launch,native_level,scene,actual,size))
        return reject(p);
    return p->phase==MARVEL_STAGE01_ROOM_PUBLISHED;
}
bool marvel_stage01_room_active_placement(void *opaque,MarvelStage01PlacementRoom *out)
{
    MarvelStage01RoomOwner *p=opaque;
    if (!p || !out || p->phase!=MARVEL_STAGE01_ROOM_PUBLISHED || p->failed ||
        !p->room_generation || !source_active(p) || !intro_marker_member(p) ||
        p->prepared.native_scene!=p->scene || p->prepared.native_stage!=p->stage)
        return false;
    *out=(MarvelStage01PlacementRoom){
        .scene_id=p->scene_id,.player0spawn=p->marker_id,.generation=p->room_generation,
        .scene=p->scene,.stage=p->stage,.stage_extent=p->stage_extent,
        .prepared=&p->prepared,.ids=&p->identities,.participants=&p->participants
    };
    return true;
}
bool marvel_stage01_room_owns_player0spawn(void *opaque,const MarvelStage01PlacementRoom *view,
                                           const SceneObject *marker)
{
    MarvelStage01RoomOwner *p=opaque;
    MarvelStage01PlacementRoom active={0};
    return p && view && marker &&
        marvel_stage01_room_active_placement(p,&active) &&
        view->generation==active.generation && view->scene==active.scene &&
        view->scene_id==active.scene_id && view->player0spawn==active.player0spawn &&
        view->stage==active.stage && view->stage_extent==active.stage_extent &&
        view->prepared==active.prepared && view->ids==active.ids &&
        view->participants==active.participants && marker==&p->marker->obj;
}
void marvel_stage01_room_revoke(void *opaque)
{
    MarvelStage01RoomOwner *p=opaque;
    if (!p || p->phase==MARVEL_STAGE01_ROOM_EMPTY || p->phase==MARVEL_STAGE01_ROOM_CLASS_PROOF ||
        p->phase==MARVEL_STAGE01_ROOM_RETIRED || p->phase==MARVEL_STAGE01_ROOM_RETIRING)
        return;
    p->phase=MARVEL_STAGE01_ROOM_RETIRING; /* stop active-room publication first */
    if(p->scene && p->scene->productContactCtx==p->storage.sound_scene) {
        p->scene->productContactPhase=NULL;
        p->scene->productContactCtx=NULL;
    }
    marvel_product_level_revoke(&p->launch); /* source typed teardown while retained */
    p->participants=(MarvelSceneParticipants){0};
    if (p->scene && p->identities.scene==p->scene &&
        !marvel_stage01_revoke_native_membership(p->scene,&p->membership,&p->identities))
        p->retiring_fault=true;
    p->camera_id=p->intro_id=p->marker_id=p->intro_block_id=0;
    p->scene_id=0;
    p->prepared=(MarvelStage01PreparedRoom){0};
    p->stage=NULL;
    p->stage_extent=0;
    p->scene=NULL;
    p->native_level=NULL;
    memset(p->storage.receipts,0,p->receipt_count*sizeof p->storage.receipts[0]);
    p->receipt_count=0;
    /* Driver/nodes/source storage remain stable for actual native cleanup.
     * Do not reset owner, generation or external serials for a new room. */
    p->phase=MARVEL_STAGE01_ROOM_RETIRED;
}
const GameRunProductLevelHooks *marvel_stage01_room_hooks(void)
{
    static const GameRunProductLevelHooks hooks={
        .revoke=marvel_stage01_room_revoke,.require_stage_room=true,
        .select_stage_path=select_stage,.select_level_keys=select_keys,
        .publish_adopted=publish_adopted,.admit_stage_room=admit_stage,
        .prepare_adopted_room=prepare_room,.prepare_product_resources=prepare_resources,
        .admit_camera_actor=admit_camera,
        .admit_factory_actor=admit_actor,.construct_original_actor=construct_actor,
        .prepare_level_actors=prepare_actors,.run_original_room_lifecycle=run_lifecycle
    };
    return &hooks;
}
