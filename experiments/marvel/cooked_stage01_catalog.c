#include "cooked_stage01_catalog.h"
#include <string.h>

static bool guid_equal(MarvelCookedGuid a,MarvelCookedGuid b)
{
    return memcmp(a.identity,b.identity,sizeof a.identity)==0;
}
const MarvelStage01TypedActor *marvel_stage01_typed_actor(const MarvelStage01TypedCatalog *c,MarvelCookedGuid id)
{
    if (!c||!c->objects||c->object_count>c->object_capacity) return NULL;
    for (size_t i=0;i<c->object_count;++i)
        if (guid_equal(c->objects[i].common.id,id)) return c->objects+i;
    return NULL;
}

static bool begin(void *x,size_t i,const MarvelCookedObjectPrefix *a,MarvelCookedStageType t,
                  bool is_texture,void **stage)
{
    MarvelStage01TypedCatalog *c=x;
    if (c->staged||i!=c->object_count||c->object_count>=c->object_capacity||
        marvel_stage01_typed_actor(c,a->id))
        return false;
    c->stage=(MarvelStage01TypedActor){.common=*a,.type=t,.first_field=c->field_count,.is_texture=is_texture};
    c->staged=true;
    *stage=&c->stage;
    return true;
}
static bool role(void *x,void *candidate,const MarvelCookedRoleField *a)
{
    MarvelStage01TypedCatalog *c=x;
    if (!c->staged||candidate!=&c->stage||c->stage.is_texture||c->field_count>=c->field_capacity)
        return false;
    c->fields[c->field_count++]=*a;
    ++c->stage.field_count;
    return true;
}
static bool texture(void *x,void *candidate,const MarvelCookedTextureActor *a)
{
    MarvelStage01TypedCatalog *c=x;
    if (!c->staged||candidate!=&c->stage||!c->stage.is_texture) return false;
    c->stage.texture=*a;
    return true;
}
static bool commit(void *x,void *candidate)
{
    MarvelStage01TypedCatalog *c=x;
    if (!c->staged||candidate!=&c->stage||c->object_count>=c->object_capacity) return false;
    c->objects[c->object_count++]=c->stage;
    c->staged=false;
    return true;
}
static void discard(void *x,void *candidate)
{
    MarvelStage01TypedCatalog *c=x;
    if (c->staged&&candidate==&c->stage) {
        c->field_count=c->stage.first_field;
        c->staged=false;
    }
}
static bool row(void *x,size_t i,const MarvelCookedObjectPrefix *a,MarvelCookedReader *r)
{
    MarvelStage01ObjectSink sink={
        .world=x,.begin=begin,.role_field=role,.texture_actor=texture,.finish=commit,.discard=discard
    };
    return marvel_stage01_read_scene_role(&sink,i,a,r);
}
static bool member(void *x,size_t g,MarvelCookedGuid id)
{
    MarvelStage01TypedCatalog *c=x;
    if (g!=c->group_count||c->member_count>=c->member_capacity) return false;
    const size_t start=c->member_count-c->new_group_members;
    for (size_t i=start;i<c->member_count;++i)
        if (guid_equal(c->members[i],id)) return false; /* stock dictionary Add duplicate */
    c->members[c->member_count++]=id;
    ++c->new_group_members;
    return true;
}
static bool group(void *x,size_t g,int32_t difficulty,MarvelCookedBytes name,int32_t type)
{
    MarvelStage01TypedCatalog *c=x;
    if (g!=c->group_count||c->group_count>=c->group_capacity) return false;
    c->groups[c->group_count++]=(MarvelStage01TypedGroup){
        name,c->member_count-c->new_group_members,c->new_group_members,difficulty,type
    };
    c->new_group_members=0;
    return true;
}
static void clear_catalog(MarvelStage01TypedCatalog *c)
{
    c->accepted_scene=(MarvelCookedBytes){0};
    c->object_count=c->field_count=c->group_count=c->member_count=c->new_group_members=0;
    c->staged=false;
}
bool marvel_stage01_typed_catalog_bind(MarvelStage01TypedCatalog *c,MarvelCookedSceneOps *o)
{
    if (!c) return false;
    clear_catalog(c);
    if (!o||!c->objects||!c->fields||!c->groups||!c->members) return false;
    *o=(MarvelCookedSceneOps){.ctx=c,.read_native_row=row,.group_member=member,.group_complete=group};
    return true;
}
bool marvel_stage01_typed_catalog_read(MarvelStage01TypedCatalog *c,
    MarvelCookedBytes bytes,MarvelCookedSceneData *out)
{
    MarvelCookedSceneOps ops;
    MarvelCookedSceneData scene;
    if (!marvel_stage01_typed_catalog_bind(c,&ops)) return false;
    if (!out||!marvel_cooked_scene_read(bytes,&ops,&scene)) {
        clear_catalog(c);
        return false;
    }
    c->accepted_scene=bytes;
    *out=scene;
    return true;
}
const MarvelCookedRoleField *marvel_stage01_typed_scalar(const MarvelStage01TypedCatalog *c,
                                               const MarvelStage01TypedActor *a,const char *owner,const char *name)
{
    if (!c||!a||!owner||!name||!c->fields||a->first_field>c->field_count||
        a->field_count>c->field_count-a->first_field)
        return NULL;
    for (size_t i=0;i<a->field_count;++i) {
        const MarvelCookedRoleField *v=c->fields+a->first_field+i;
        if (!v->depth&&v->owner&&v->name&&!strcmp(v->owner,owner)&&!strcmp(v->name,name))
            return v;
    }
    return NULL;
}

bool marvel_cooked_room_exit_source(const MarvelStage01TypedCatalog *c,
    size_t ordinal,MarvelCookedRoomExitSource *out)
{
    if (!c||!out||!c->accepted_scene.data||c->staged||!c->objects||
        c->object_count>c->object_capacity||
        c->field_count>c->field_capacity||ordinal>=c->object_count)
        return false;
    const MarvelStage01TypedActor *a=c->objects+ordinal;
    if (a->type!=MARVEL_COOKED_STAGE_ROOM_EXIT||a->is_texture)
        return false;
    const MarvelCookedRoleField *entrance=marvel_stage01_typed_scalar(c,a,"RoomExit","TargetEntrance");
    const MarvelCookedRoleField *target=marvel_stage01_typed_scalar(c,a,"RoomExit","TargetScenePath");
    const MarvelCookedRoleField *delay=marvel_stage01_typed_scalar(c,a,"RoomExit","RoomExitDelay");
    const MarvelCookedRoleField *decel=marvel_stage01_typed_scalar(c,a,"RoomExit","DecelerateAutoScroll");
    const MarvelCookedRoleField *stop=marvel_stage01_typed_scalar(c,a,"RoomExit","StopAutoScroll");
    const MarvelCookedRoleField *steps=marvel_stage01_typed_scalar(c,a,"RoomExit","RoomExitSteps");
    if (!entrance||entrance->kind!=MARVEL_ROLE_STRING||entrance->width!=1||
        !entrance->value.text[0].data||!target||target->kind!=MARVEL_ROLE_STRING||
        target->width!=1||!target->value.text[0].data||
        !delay||delay->kind!=MARVEL_ROLE_F32||delay->width!=1||
        !decel||decel->kind!=MARVEL_ROLE_F32||decel->width!=1||
        !stop||stop->kind!=MARVEL_ROLE_BOOL||stop->width!=1||
        !steps||steps->kind!=MARVEL_ROLE_LIST_COUNT)
        return false;
    *out=(MarvelCookedRoomExitSource){.scene_bytes=c->accepted_scene,
        .scene_object_ordinal=ordinal,.object_id=a->common.id,
        .target_entrance=entrance->value.text[0],.target_scene_path=target->value.text[0],
        .step_count=steps->value.count,.exit_delay=delay->value.floatv[0],
        .decelerate_auto_scroll=decel->value.floatv[0],.stop_auto_scroll=stop->value.flag};
    return true;
}

bool marvel_cooked_room_exit_source_with_targets(const MarvelStage01TypedCatalog *c,
    size_t ordinal,MarvelCookedRoomExitSourceWithTargets *out,
    MarvelCookedRoomExitTarget *staged_targets,size_t staged_capacity)
{
    MarvelCookedRoomExitSourceWithTargets staged = {0};
    if (!out || !marvel_cooked_room_exit_source(c,ordinal,&staged.source))
        return false;
    const MarvelStage01TypedActor *a = c->objects+ordinal;
    const MarvelCookedRoleField *count = marvel_stage01_typed_scalar(c,a,"Trigger","Targets");
    if (!count || count->kind!=MARVEL_ROLE_LIST_COUNT ||
        count->value.count>staged_capacity || (count->value.count&&!staged_targets))
        return false;
    const MarvelCookedRoleField *zone = marvel_stage01_typed_scalar(c,a,"Trigger","Zone");
    const MarvelCookedRoleField *once = marvel_stage01_typed_scalar(c,a,"Trigger","TriggerOnce");
    if (!zone || zone->kind!=MARVEL_ROLE_I32 || zone->width!=4 ||
        !once || once->kind!=MARVEL_ROLE_BOOL || once->width!=1)
        return false;
    staged.trigger = (MarvelCookedRoomExitTrigger){
        .x=zone->value.intv[0],.y=zone->value.intv[1],
        .width=zone->value.intv[2],.height=zone->value.intv[3],
        .trigger_once=once->value.flag,.target_count=count->value.count
    };

    size_t done = 0;
    bool have_index = false;
    MarvelCookedRoomExitTarget pair = {0};
    for (size_t i=0;i<a->field_count;++i) {
        const MarvelCookedRoleField *f = c->fields+a->first_field+i;
        if (f->depth!=1 || !f->list[0] || strcmp(f->list[0],"Targets"))
            continue;
        if (done>=staged.trigger.target_count || f->index[0]!=done ||
            !f->owner || strcmp(f->owner,"GameObjectHandle") ||
            !f->name || f->kind!=MARVEL_ROLE_GUID || f->width!=1)
            return false;
        if (!have_index && !strcmp(f->name,"Index")) {
            pair.serialized_index = f->value.guid[0];
            have_index = true;
        } else if (have_index && !strcmp(f->name,"Value")) {
            pair.serialized_value = f->value.guid[0];
            staged_targets[done++] = pair;
            have_index = false;
        } else {
            return false;
        }
    }
    if (have_index || done!=staged.trigger.target_count)
        return false;
    *out = staged;
    return true;
}

bool marvel_cooked_room_exit_source_with_steps(const MarvelStage01TypedCatalog *c,
    size_t ordinal,MarvelCookedRoomExitSource *out,
    MarvelCookedRoomExitStep *staged_steps,size_t staged_capacity)
{
    static const char *const fields[] = {"Action","Height","KeepPreviousY","Width","X","Y"};
    MarvelCookedRoomExitSource source;
    if (!out || !marvel_cooked_room_exit_source(c,ordinal,&source) ||
        source.step_count>staged_capacity || (source.step_count&&!staged_steps))
        return false;
    const MarvelStage01TypedActor *a = c->objects+ordinal;
    size_t done = 0, field = 0;
    MarvelCookedRoomExitStep step = {0};
    for (size_t i=0;i<a->field_count;++i) {
        const MarvelCookedRoleField *f = c->fields+a->first_field+i;
        if (f->depth!=1 || !f->list[0] || strcmp(f->list[0],"RoomExitSteps"))
            continue;
        if (done>=source.step_count || f->index[0]!=done || !f->owner ||
            strcmp(f->owner,"RoomExitStep") || !f->name || strcmp(f->name,fields[field]) ||
            f->width!=1 || f->kind!=(field==2 ? MARVEL_ROLE_BOOL : MARVEL_ROLE_I32))
            return false;
        switch (field) {
        case 0: step.action=f->value.intv[0]; break;
        case 1: step.height=f->value.intv[0]; break;
        case 2: step.keep_previous_y=f->value.flag; break;
        case 3: step.width=f->value.intv[0]; break;
        case 4: step.x=f->value.intv[0]; break;
        case 5: step.y=f->value.intv[0]; break;
        }
        if (++field==sizeof fields/sizeof fields[0]) {
            staged_steps[done++]=step;
            field=0;
        }
    }
    if (field || done!=source.step_count)
        return false;
    *out=source;
    return true;
}

bool marvel_cooked_room_entrance_ordinals(const MarvelStage01TypedCatalog *c,
    MarvelCookedBytes requested,MarvelCookedEntranceCompare compare,void *ctx,
    MarvelCookedEntranceOrdinals *out)
{
    if (!c||!out||!c->accepted_scene.data||!c->accepted_scene.size||c->staged||!c->objects||
        c->object_count>c->object_capacity||
        (requested.size&&(!requested.data||!compare)))
        return false;
    MarvelCookedEntranceOrdinals selection={SIZE_MAX,SIZE_MAX};
    for (size_t i=c->object_count;i;) {
        const MarvelStage01TypedActor *a=&c->objects[--i];
        if (a->is_texture ||
            (a->type!=MARVEL_COOKED_STAGE_ROOM_ENTRANCE &&
             a->type!=MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT))
            continue;
        if (!a->common.name.data)
            return false;
        if (selection.default_ordinal==SIZE_MAX)
            selection.default_ordinal=i;
        if (requested.size) {
            const MarvelCookedEntranceEquality equal=compare(ctx,a->common.name,requested);
            if (equal==MARVEL_ENTRANCE_NAME_EQUAL)
                selection.named_ordinal=i; /* reverse assignment keeps earliest row */
            else if (equal!=MARVEL_ENTRANCE_NAME_DIFFERENT)
                return false;
        }
    }
    *out=selection;
    return true;
}
