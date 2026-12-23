#include "marvel_stage01_product_preflight.h"
#include "marvel_stage01_tstg_terrain_write.h"

static MarvelNativeTerrainStatus result(MarvelStage01ProductTerrainProof *p,
                                         MarvelNativeTerrainStatus s)
{
    if (p) p->status=s;
    return s;
}

static bool same_bytes(MarvelCookedBytes a,MarvelCookedBytes b)
{
    return a.data && a.size && a.data==b.data && a.size==b.size;
}

static bool same_floor(const MarvelStage01NativeContent *original,
    const MarvelTstgFloorView *floor,float x,float y,MarvelTstgFloorSample *out)
{
    MarvelCookedHeight a;
    MarvelTstgFloorSample b;
    if (!marvel_cooked_get_height(&original->collision,original->height_rows,
          original->height_count,x,y,&a) || !marvel_tstg_world_floor(floor,x,y,&b) ||
        a.height!=b.height || a.pit_detection_height!=b.pit_height || a.flag!=b.flags)
        return false;
    if (out) *out=b;
    return true;
}

MarvelNativeTerrainStatus marvel_stage01_product_terrain_preflight(
    const MarvelStage01SourceAdmission *admission,const MarvelStage01TypedCatalog *catalog,
    uint8_t *scratch,size_t capacity,MarvelStage01ProductTerrainProof *p)
{
    if (!p) return MARVEL_NATIVE_TERRAIN_SOURCE_REJECTED;
    *p=(MarvelStage01ProductTerrainProof){.marker_ordinal=SIZE_MAX};
    if (!admission || !catalog || !scratch || !capacity || (uintptr_t)scratch%4u ||
        !admission->admitted || admission->status!=MARVEL_SOURCE_ADMITTED ||
        admission->step!=MARVEL_SOURCE_VISIT_COUNT || catalog->staged ||
        !admission->visits[MARVEL_SOURCE_SCENE].typed || !admission->visits[MARVEL_SOURCE_PLAYFIELD].typed ||
        !same_bytes(catalog->accepted_scene,admission->original.scene_bytes) ||
        !same_bytes(admission->visits[MARVEL_SOURCE_SCENE].decoded,admission->original.scene_bytes) ||
        !same_bytes(admission->visits[MARVEL_SOURCE_PLAYFIELD].decoded,admission->original.playfield_bytes) ||
        !catalog->objects || catalog->object_count>catalog->object_capacity ||
        catalog->object_count!=admission->original.scene.row_count)
        return result(p,MARVEL_NATIVE_TERRAIN_SOURCE_REJECTED);

    const MarvelStage01NativeContent *s=&admission->original;
    const MarvelCookedTileLayer *collision=&s->collision;
    /* The writer's exact private section is derived from source cells;
     * preflight the bounded result BEFORE stock unbounded physicsReadMap. */
    if (!marvel_stage01_write_tstg_terrain(s,scratch,capacity,&p->packed_bytes))
        return result(p,MARVEL_NATIVE_TERRAIN_WRITER_REJECTED);
    MarvelTstgTerrainReceipt receipt;
    if (!marvel_tstg_terrain_receipt(scratch,p->packed_bytes,collision->width,
        collision->height,collision->tile_scale,&receipt) ||
        !marvel_stage01_tstg_terrain_matches(s,&receipt))
        return result(p,MARVEL_NATIVE_TERRAIN_RECEIPT_REJECTED);
    for (unsigned i=0;i<6;++i)
        p->distinct_strips[i]=receipt.planes[i].extent.distinct_strips;
    CollisionMap map;
    MarvelTstgFloorView floor;
    if (physicsReadMap(&map,collision->width,collision->height,collision->tile_scale,
            scratch)!=scratch+p->packed_bytes ||
        !marvel_tstg_terrain_bind_floor(&receipt,&map,&floor))
        return result(p,MARVEL_NATIVE_TERRAIN_READER_REJECTED);
    for (int y=0;y<collision->height;++y)
        for (int x=0;x<collision->width;++x)
            for (unsigned sub=0;sub<3;++sub) {
                const float wx=(x+(sub==0?.25f:sub==1?.75f:.5f))*collision->tile_scale;
                const float wy=(y+(sub==0?.75f:sub==1?.25f:.5f))*collision->tile_scale;
                if (!same_floor(s,&floor,wx,wy,NULL))
                    return result(p,MARVEL_NATIVE_TERRAIN_FLOOR_REJECTED);
                ++p->compared_points;
            }

    /* Sample the one real retained typed CutsceneNode occurrence; the
     * point is not an invented spawn coordinate or a native actor identity. */
    const MarvelStage01TypedActor *marker=NULL;
    for (size_t i=0;i<catalog->object_count;++i) {
        const MarvelStage01TypedActor *a=catalog->objects+i;
        if (!marvel_cooked_string_equals(a->common.name,"Player0Spawn")) continue;
        if (marker || a->is_texture || a->type!=MARVEL_COOKED_STAGE_CUTSCENE_NODE)
            return result(p,MARVEL_NATIVE_TERRAIN_MARKER_REJECTED);
        marker=a;
        p->marker_ordinal=i;
    }
    MarvelTstgFloorSample spawn;
    if (!marker || !same_floor(s,&floor,marker->common.x,marker->common.y,&spawn))
        return result(p,MARVEL_NATIVE_TERRAIN_MARKER_REJECTED);
    p->marker_height=spawn.height;
    p->marker_pit_height=spawn.pit_height;
    p->marker_flags=spawn.flags;
    return result(p,MARVEL_NATIVE_TERRAIN_COMPLETE);
}
