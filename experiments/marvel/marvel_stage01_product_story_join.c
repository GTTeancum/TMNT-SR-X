#include "marvel_stage01_product_story_join.h"
#include "marvel_stage01_product_level_format.h"
#include <math.h>
#include <string.h>
bool marvel_stage01_product_story_selection(const MarvelStageDataCatalogOwner *catalog,
    MarvelStage01SelectionVisit *out)
{
    MarvelStageDataLiveSelection live={0};
    if (!out || !marvel_stage_data_read_live_selection(catalog,&live) ||
        !live.original_story_handoff || !live.stage_data || !live.catalog_generation)
        return false;
    *out=(MarvelStage01SelectionVisit){
        .stage_data=live.stage_data,.catalog_generation=live.catalog_generation,
        .original_story_handoff=live.original_story_handoff};
    return true;
}

bool marvel_stage01_product_story_join(const MarvelStageDataCatalogOwner *catalog,
    const MarvelStage01RoomOwner *room,const GameRunProductLaunchView *launch)
{
    MarvelStageDataLiveSelection live={0};
    if (!room || !launch || !room->selection_observed || room->failed ||
        !room->plan || !room->plan->selection_owner || !room->plan->package ||
        !marvel_stage_data_read_live_selection(catalog,&live) || !live.original_story_handoff ||
        live.stage_data!=launch->stage_data || live.catalog_generation!=launch->catalog_generation ||
        live.stage_context!=launch->context || live.stage_ticket!=launch->ticket ||
        !room->selection.original_story_handoff || room->selection.stage_data!=live.stage_data ||
        room->selection.catalog_generation!=live.catalog_generation ||
        !catalog->story || launch->difficulty!=catalog->story->story_difficulty)
        return false;
    const MarvelStageDataObject *selected=marvel_stage_data_catalog_at(catalog,catalog->selected_ordinal);
    MarvelLevelStageOrigin actual={0};
    const MarvelLevelSelectionOwner owner=marvel_stage_data_level_selection_owner(
        (MarvelStageDataCatalogOwner *)catalog);
    const MarvelLevelSelectionOwner *room_selection=room->plan->selection_owner;
    if (!selected || selected->handle!=live.stage_data ||
        selected->occurrence.row.index!=launch->authored_stage_index ||
        room_selection->ctx!=owner.ctx || room_selection->read_live_origin!=owner.read_live_origin ||
        !room_selection->read_live_origin(room_selection->ctx,live.stage_data,&actual) ||
        actual.stage_list_artifact!=room->plan->package->origin.stage_list_artifact ||
        actual.source_ordinal!=room->plan->package->origin.source_ordinal ||
        actual.source_ordinal!=catalog->selected_ordinal || !room->plan->package->story)
        return false;
    return true;
}

bool marvel_stage01_product_camera_seed(const MarvelStageDataCatalogOwner *catalog,
    const MarvelStage01RoomOwner *room,const GameRunProductLaunchView *launch,
    const Stage *stage,size_t bytes,float *x,float *y)
{
    if (!stage || !stage->blob || !bytes || !x || !y || x==y ||
        !marvel_stage01_product_story_join(catalog,room,launch) ||
        room->phase!=MARVEL_STAGE01_ROOM_STAGE_ADMITTED || !room->plan->catalog ||
        !room->plan->original || !room->plan->admission || !room->plan->joins)
        return false;
    const MarvelStage01TypedCatalog *c=room->plan->catalog;
    const MarvelStage01NativeContent *original=room->plan->original;
    const size_t raw=room->plan->camera_source;
    const MarvelLevelStageAdmission *a=room->plan->admission;
    const LvlHeader *h=a->admitted;
    if (!c->objects || raw>=c->object_count || c->accepted_scene.data!=original->scene_bytes.data ||
        c->accepted_scene.size!=original->scene_bytes.size ||
        !h || a->admitted_size<sizeof *h ||
        !marvel_room_exit_table_span((const uint8_t*)h,a->admitted_size,h->roomsOffset,h->roomCount,
            sizeof(LvlRoom),_Alignof(LvlRoom)) ||
        !marvel_room_exit_table_span((const uint8_t*)h,a->admitted_size,h->objectsOffset,h->objectCount,
            sizeof(LvlObject),_Alignof(LvlObject)))
        return false;
    const LvlRoom *native_rooms=(const LvlRoom*)((const uint8_t*)h+h->roomsOffset);
    MarvelProductLevelView profile;
    const MarvelExpectedStageLease *expected=a->expected_rooms;
    if(h->roomCount!=1||!marvel_product_level_profile_parse(h,a->admitted_size,&profile)||profile.trailer->metadata_only!=1||
       a->expected_room_count!=1||!expected||!expected->stage_path||!expected->bytes||expected->size!=bytes||
       !memchr(native_rooms[0].stagePath,0,sizeof native_rooms[0].stagePath)||
       strcmp(native_rooms[0].stagePath,expected->stage_path)||memcmp(stage->blob,expected->bytes,bytes))return false;
    const MarvelStage01TypedActor *typed=c->objects+raw;
    const MarvelStage01ActorJoin *join=NULL;
    for (size_t i=0;i<room->plan->join_count;++i) {
        const MarvelStage01ActorJoin *j=room->plan->joins+i;
        if (j->source_ordinal!=raw) continue;
        if (join || j->emitted_index!=i ||
            memcmp(j->source_guid.identity,typed->common.id.identity,sizeof j->source_guid.identity))
            return false;
        join=j;
    }
    if (!join || join->emitted_index>=h->objectCount || join->packed_kind!=LVL_OBJ_CAMERA ||
        typed->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA ||
        !marvel_cooked_string_equals(typed->common.reader_name,"ParisSerializer.BeatEmUpCameraReadWriter") ||
        !isfinite(typed->common.x) || !isfinite(typed->common.y) || !isfinite(typed->common.z))
        return false;
    const LvlObject *rows=(const LvlObject*)((const uint8_t*)h+h->objectsOffset);
    const LvlObject *native=rows+join->emitted_index;
    if (native->kind!=join->packed_kind || native->data!=join->packed_data ||
        native->pos[0]!=typed->common.x || native->pos[1]!=typed->common.y ||
        native->pos[2]!=typed->common.z || !memchr(native->name,0,sizeof native->name) ||
        !marvel_cooked_string_equals(typed->common.name,native->name))
        return false;
    *x=typed->common.x;*y=typed->common.y;
    return true;
}
