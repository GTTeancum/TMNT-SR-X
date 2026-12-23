#include "marvel_stage01_native_level_writer.h"
#include "marvel_native_level_key.h"
#include <limits.h>
#include <math.h>
#include <string.h>

#define LEVEL_HEADER_SIZE 384u /* tools/pack_level.py 4 * 96 */
_Static_assert(sizeof(LvlHeader)<=LEVEL_HEADER_SIZE,"native TLVL header must fit writer header");
_Static_assert(sizeof(LvlObject)==140,"native LvlObject wire layout");

static bool emit_failure(MarvelStage01PlacedWriter *w)
{
    if (w) w->failed=true;
    return false;
}
static bool nonzero_guid(MarvelCookedGuid id)
{
    for (size_t i=0;i<sizeof id.identity;++i)
        if (id.identity[i]) return true;
    return false;
}
bool marvel_stage01_emit_placed_row(MarvelStage01PlacedWriter *w,size_t ordinal,
    const MarvelStage01PlacedRoleEmission *role,bool (*qualify)(
        void *,uint64_t,const MarvelStage01TypedActor *,const MarvelStage01PlacedRoleEmission *),
    void *issuer)
{
    if (!w||w->failed||!w->conversion||!w->catalog||!w->rows||!w->joins||
        w->catalog->staged||!w->catalog->accepted_scene.data||!w->catalog->accepted_scene.size||
        !w->catalog->objects||w->catalog->object_count>w->catalog->object_capacity||
        ordinal>=w->catalog->object_count||w->count>=w->capacity||
        w->capacity>SCENE_MAX_OBJECTS||!role||!role->carrier_type||
        role->packed_kind<LVL_OBJ_OTHER||role->packed_kind>=LVL_OBJ_HOWTOPLAY_SEQUENCE||
        role->native_kind<0||role->native_kind>OBJ_MARVEL_CUTSCENE_NODE||
        (role->flags&LVL_OBJ_POOLED)||!qualify||!issuer||
        (w->count&&ordinal<=w->joins[w->count-1].source_ordinal))
        return emit_failure(w);
    const size_t row_bytes=w->capacity*sizeof(LvlObject);
    const size_t join_bytes=w->capacity*sizeof(MarvelStage01ActorJoin);
    const MarvelCookedBytes scene=w->catalog->accepted_scene;
    if (!marvel_level_stage_disjoint(w->rows,row_bytes,w->joins,join_bytes)||
        !marvel_level_stage_disjoint(w->rows,row_bytes,w,sizeof *w)||
        !marvel_level_stage_disjoint(w->joins,join_bytes,w,sizeof *w)||
        !marvel_level_stage_disjoint(w->rows,row_bytes,scene.data,scene.size)||
        !marvel_level_stage_disjoint(w->joins,join_bytes,scene.data,scene.size))
        return emit_failure(w);
    const MarvelStage01TypedActor *actor=w->catalog->objects+ordinal;
    const MarvelCookedObjectPrefix *source=&actor->common;
    const size_t type_len=strlen(role->carrier_type);
    if (!type_len||type_len>=sizeof(((LvlObject*)0)->type)||
        !source->name.data||source->name.size>=sizeof(((LvlObject*)0)->name)||
        memchr(source->name.data,0,source->name.size)||
        !isfinite(source->x)||!isfinite(source->y)||!isfinite(source->z)||
        !nonzero_guid(source->id)||marvel_stage01_typed_actor(w->catalog,source->id)!=actor||
        !qualify(issuer,w->conversion,actor,role))
        return emit_failure(w);
    if ((role->packed_kind==LVL_OBJ_CAMERA||role->native_kind==OBJ_CAMERA) &&
        (actor->is_texture||actor->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA ||
         role->packed_kind!=LVL_OBJ_CAMERA||role->native_kind!=OBJ_CAMERA))
        return emit_failure(w);
    if ((role->packed_kind==LVL_OBJ_CAMBLOCK||role->native_kind==OBJ_CAMBLOCK) &&
        (actor->is_texture||actor->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK ||
         role->packed_kind!=LVL_OBJ_CAMBLOCK||role->native_kind!=OBJ_CAMBLOCK))
        return emit_failure(w);
    if ((role->packed_kind==LVL_OBJ_CUTSCENE_PLAYER||role->native_kind==OBJ_CUTSCENE) &&
        (actor->is_texture||actor->type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER ||
         role->packed_kind!=LVL_OBJ_CUTSCENE_PLAYER||role->native_kind!=OBJ_CUTSCENE))
        return emit_failure(w);
    if ((!actor->is_texture&&actor->type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA) !=
        (role->packed_kind==LVL_OBJ_CAMERA&&role->native_kind==OBJ_CAMERA) ||
        (!actor->is_texture&&actor->type==MARVEL_COOKED_STAGE_CAMERA_BLOCK) !=
        (role->packed_kind==LVL_OBJ_CAMBLOCK&&role->native_kind==OBJ_CAMBLOCK) ||
        (!actor->is_texture&&actor->type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER) !=
        (role->packed_kind==LVL_OBJ_CUTSCENE_PLAYER&&role->native_kind==OBJ_CUTSCENE) ||
        (!actor->is_texture&&actor->type==MARVEL_COOKED_STAGE_CUTSCENE_NODE) !=
        (role->packed_kind==LVL_OBJ_OTHER&&role->native_kind==OBJ_MARVEL_CUTSCENE_NODE&&
         role->packed_data==-1&&!strcmp(role->carrier_type,"CutsceneNode")))
        return emit_failure(w);
    LvlObject row={.kind=role->packed_kind,.data=role->packed_data,
        .pos={source->x,source->y,source->z},
        .startActive=source->starts_active?1:0,.box=role->box,.flags=role->flags};
    memcpy(row.type,role->carrier_type,type_len);
    memcpy(row.name,source->name.data,source->name.size);
    const MarvelStage01ActorJoin join={.source_ordinal=ordinal,.source_guid=source->id,
        .emitted_index=(uint32_t)w->count,.packed_kind=row.kind,.packed_data=row.data,
        .native_kind=role->native_kind};
    w->rows[w->count]=row;
    w->joins[w->count]=join;
    ++w->count;
    return true;
}

typedef struct LevelLayout {
    LvlHeader h;
    size_t cursor,capacity;
    uint8_t *output;
    uint64_t conversion;
} LevelLayout;

static bool append(LevelLayout *l,const MarvelStage01LevelSection *s,
                   uint32_t *count,uint32_t *offset,size_t stride,size_t align)
{
    if (!s||!s->complete||s->conversion!=l->conversion||
        s->count>UINT32_MAX||s->count>SIZE_MAX/stride||
        s->size!=s->count*stride||(!s->bytes&&s->size)||
        l->cursor>l->capacity||s->size>l->capacity-l->cursor||
        l->cursor>UINT32_MAX||s->size>UINT32_MAX-l->cursor||
        (s->count&&l->cursor%align))
        return false;
    if (count) *count=(uint32_t)s->count;
    *offset=(uint32_t)l->cursor;
    if (l->output&&s->size)
        memcpy(l->output+l->cursor,s->bytes,s->size);
    l->cursor+=s->size;
    return true;
}
static bool layout(LevelLayout *l,const MarvelStage01NativeSections *s,const LvlRoom *room)
{
    const MarvelStage01LevelSection room_section={room,sizeof *room,1,l->conversion,true};
#define ADD(NAME,C,O,T) append(l,&s->NAME,&l->h.C,&l->h.O,sizeof(T),_Alignof(T))
    if (!ADD(objects,objectCount,objectsOffset,LvlObject)||
        !ADD(enemies,enemyCount,enemiesOffset,LvlEnemy)||
        !ADD(camblocks,camBlockCount,camBlocksOffset,LvlCamBlock)||
        !ADD(waves,waveCount,wavesOffset,LvlWave)||
        !ADD(end_blocks,endBlockCount,endBlocksOffset,LvlWave)||
        !ADD(groups,groupCount,groupsOffset,LvlGroup)||
        !ADD(group_members,groupMemberCount,groupMembersOffset,int32_t)||
        !append(l,&s->settings,NULL,&l->h.settingsOffset,sizeof(LvlSettings),_Alignof(LvlSettings))||
        !ADD(players,playerClassCount,playerClassesOffset,LvlPlayerClass)||
        !ADD(pools,poolCount,poolsOffset,LvlPool)||
        !ADD(spawners,spawnerCount,spawnersOffset,LvlSpawner)||
        !ADD(equip_pairs,equipPairCount,equipPairsOffset,LvlEquipPair)||
        !ADD(projectiles,projectileCount,projectilesOffset,LvlProjectile)||
        !ADD(breakables,breakableCount,breakablesOffset,LvlBreakable)||
        !ADD(triggers,trigger3DCount,trigger3DsOffset,LvlTrigger3D)||
        !ADD(fxs,fxCount,fxOffset,LvlFX)||
        !ADD(particle_fxs,particleFXCount,particleFXOffset,LvlParticleFX)||
        !ADD(particle_projects,particleProjectCount,particleProjectsOffset,LvlParticleProject)||
        !ADD(emitter_instances,emitterInstanceCount,emitterInstancesOffset,LvlEmitterInstance)||
        !ADD(emitter_patterns,emitterPatternCount,emitterPatternsOffset,LvlEmitterPattern)||
        !ADD(particle_instances,particleInstanceCount,particleInstancesOffset,LvlParticleInstance)||
        !ADD(particle_patterns,particlePatternCount,particlePatternsOffset,LvlParticlePattern)||
        !ADD(basic_anims,basicAnimCount,basicAnimsOffset,LvlBasicAnim)||
        !ADD(cutscenes,cutsceneCount,cutscenesOffset,LvlCutscene)||
        !ADD(cutscene_casts,cutsceneCastCount,cutsceneCastsOffset,LvlCutsceneCast)||
        !ADD(cutscene_actions,cutsceneActionCount,cutsceneActionsOffset,LvlCutsceneAction)||
        !ADD(cutscene_players,cutscenePlayerCount,cutscenePlayersOffset,LvlCutscenePlayer)||
        !ADD(bosses,bossCount,bossesOffset,LvlBoss)||
        !ADD(pickups,pickupCount,pickupsOffset,LvlPickup)||
        !ADD(cutscene_vos,cutsceneVOCount,cutsceneVOsOffset,LvlCutsceneVO)||
        !ADD(coordinators,spawnCoordinatorCount,spawnCoordinatorsOffset,LvlSpawnCoordinator)||
        !ADD(hazards,hazardCount,hazardsOffset,LvlHazard)||
        !ADD(autoscrolls,autoScrollCount,autoScrollsOffset,LvlAutoScroll)||
        !ADD(sequencers,sequencerCount,sequencersOffset,LvlSequencer)||
        !ADD(arrangements,arrangementCount,arrangementsOffset,LvlArrangement)||
        !ADD(vehicle_spawners,vehicleSpawnerCount,vehicleSpawnersOffset,LvlVehicleSpawner)||
        !ADD(static_hazards,staticHazardCount,staticHazardsOffset,LvlStaticHazard)||
        !append(l,&room_section,&l->h.roomCount,&l->h.roomsOffset,sizeof(LvlRoom),_Alignof(LvlRoom))||
        !ADD(room_exits,roomExitCount,roomExitsOffset,LvlRoomExit)||
        !ADD(exotics,exoticCount,exoticsOffset,LvlExotic)||
        !ADD(textures,textureCount,texturesOffset,LvlTexture))
        return false;
#undef ADD
    /* Ordinary native settings/cast/attack data occupy fixed fields; no
     * appended strings, Survival, HTP or fabricated optional sections. */
    l->h.stringsOffset=l->h.howToPlayOffset=l->h.survivalPortalsOffset=(uint32_t)l->cursor;
    return true;
}
static bool isolated_output(const MarvelStage01NativeSections *s,void *buf,size_t n,
                            const MarvelStage01PairedNativeLevel *out)
{
#define DISJOINT(NAME,C,O,T) \
    if (!marvel_level_stage_disjoint(buf,n,s->NAME.bytes,s->NAME.size)|| \
        !marvel_level_stage_disjoint(out,sizeof *out,s->NAME.bytes,s->NAME.size)) return false;
    MARVEL_STAGE01_LEVEL_ARRAYS(DISJOINT)
#undef DISJOINT
    return marvel_level_stage_disjoint(buf,n,out,sizeof *out);
}

bool marvel_stage01_assemble_paired_native_level(const MarvelStage01PairedStageInput *stage,
    const MarvelStage01PlacedWriter *w,const MarvelStage01NativeSections *s,
    const MarvelStage01NativeLevelWriterOps *ops,void *output,size_t capacity,
    MarvelStage01PairedNativeLevel *out)
{
    static const char scene[]="Level/Scene2d/Level01/Level01";
    static const char native_stage[]="stage/Level/Scene2d/Level01/Level01.stg";
    MarvelNativeLevelKey key;
    MarvelTstgAdoptedTerrain terrain;
    const uint32_t little=1;
    if (*(const uint8_t*)&little!=1 || !stage || !w || w->failed || !w->conversion ||
        !w->rows || !w->joins || !w->catalog || !w->count || w->count>w->capacity ||
        w->count>SCENE_MAX_OBJECTS || !s || !ops || !ops->verify_stage_art ||
        !ops->verify_level_sections || !stage->original ||
        stage->conversion!=w->conversion || !stage->actual_stage_key ||
        strcmp(stage->actual_stage_key,native_stage) || !stage->actual_scene_key ||
        strcmp(stage->actual_scene_key,scene) ||
        !marvel_native_level_key(native_stage,true,stage->approved_level_key,&key) ||
        !stage->decoded_stage||stage->stage_extent<sizeof(TstgHeader)||
        !stage->independent_sheet_count||stage->independent_sheet_count>UINT16_MAX||
        !w->catalog->accepted_scene.data||
        w->catalog->accepted_scene.data!=stage->original->scene_bytes.data||
        w->catalog->accepted_scene.size!=stage->original->scene_bytes.size||
        !marvel_stage01_tstg_preflight_matched_terrain(stage->original,stage->decoded_stage,
                                                    stage->stage_extent,&terrain)||
        !s->objects.bytes||s->objects.count<w->count||
        s->objects.count>INT_MAX||s->objects.count>SIZE_MAX/sizeof(LvlObject)||
        s->objects.size!=s->objects.count*sizeof(LvlObject)||
        (uintptr_t)s->objects.bytes%_Alignof(LvlObject)||
        memcmp(s->objects.bytes,w->rows,w->count*sizeof(LvlObject))||
        s->settings.count!=1||s->players.count==0||s->camblocks.count!=16||
        s->waves.count==0||s->groups.count==0||s->cutscenes.count==0||
        s->cutscene_players.count==0||!output||!out||
        capacity<LEVEL_HEADER_SIZE||(uintptr_t)output%_Alignof(LvlHeader))
        return false;
    TstgHeader h;
    memcpy(&h,stage->decoded_stage,sizeof h);
    if (h.sheetCount!=stage->independent_sheet_count)
        return false;
    const LvlObject *rows=s->objects.bytes;
    for (size_t i=0;i<s->objects.count;++i) {
        if (i<w->count ? (rows[i].flags&LVL_OBJ_POOLED) : !(rows[i].flags&LVL_OBJ_POOLED))
            return false;
    }
    /* Real first room, with the actual immutable source/Stage receipt,
     * exact canonical writer paths and actually emitted placed rows. */
    LvlRoom room={.firstObject=0,.objectCount=(int32_t)w->count};
    memcpy(room.stagePath,native_stage,sizeof native_stage);
    memcpy(room.scenePath,scene,sizeof scene);
    LevelLayout dry={.h={.magic=LVL_MAGIC,.version=LVL_VERSION},
                     .cursor=LEVEL_HEADER_SIZE,.capacity=capacity,.conversion=w->conversion};
    if (!layout(&dry,s,&room)||
        !isolated_output(s,output,dry.cursor,out)||
        !marvel_level_stage_disjoint(output,dry.cursor,stage->decoded_stage,stage->stage_extent)||
        !marvel_level_stage_disjoint(out,sizeof *out,stage->decoded_stage,stage->stage_extent)||
        !marvel_level_stage_disjoint(output,dry.cursor,w->joins,w->count*sizeof w->joins[0])||
        !marvel_level_stage_disjoint(out,sizeof *out,w->joins,w->count*sizeof w->joins[0])||
        !marvel_level_stage_disjoint(output,dry.cursor,w->rows,w->count*sizeof w->rows[0])||
        !marvel_level_stage_disjoint(out,sizeof *out,w->rows,w->count*sizeof w->rows[0])||
        !marvel_level_stage_disjoint(output,dry.cursor,w->catalog->accepted_scene.data,
                                     w->catalog->accepted_scene.size)||
        !marvel_level_stage_disjoint(out,sizeof *out,w->catalog->accepted_scene.data,
                                     w->catalog->accepted_scene.size)||
        !marvel_level_stage_disjoint(output,dry.cursor,stage->original->playfield_bytes.data,
                                     stage->original->playfield_bytes.size)||
        !marvel_level_stage_disjoint(out,sizeof *out,stage->original->playfield_bytes.data,
                                     stage->original->playfield_bytes.size)||
        !ops->verify_stage_art(ops->ctx,stage)||
        !ops->verify_level_sections(ops->ctx,stage,w,s))
        return false;
    LevelLayout write={.h={.magic=LVL_MAGIC,.version=LVL_VERSION},
        .cursor=LEVEL_HEADER_SIZE,.capacity=capacity,.output=output,.conversion=w->conversion};
    /* All provider visits have finished; the retained accepted immutable
     * inputs stay held. Nothing is emitted if any of those was incomplete. */
    if (!layout(&write,s,&room) || write.cursor!=dry.cursor ||
        memcmp(&write.h,&dry.h,sizeof dry.h))
        return false; /* caller discards partially written output, no lease */
    memset(output,0,LEVEL_HEADER_SIZE);
    memcpy(output,&write.h,sizeof write.h);
    *out=(MarvelStage01PairedNativeLevel){
        .conversion=w->conversion,
        .level={stage->approved_level_key,output,write.cursor},
        .stage={stage->actual_stage_key,stage->decoded_stage,stage->stage_extent},
        .independent_sheet_count=stage->independent_sheet_count,
        .joins=w->joins,.join_count=w->count
    };
    return true;
}
