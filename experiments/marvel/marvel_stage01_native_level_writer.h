#ifndef MARVEL_STAGE01_NATIVE_LEVEL_WRITER_H
#define MARVEL_STAGE01_NATIVE_LEVEL_WRITER_H

#include "marvel_stage01_room_owner.h"

/* Native placed-row emission belongs to the retained genuine typed room
 * writer. A role writer supplies its actual completed typed section
 * reference, exact native class representation and original row-specific
 * extra fields. No stock TMNT default lookup or unsupported role output. */
typedef struct MarvelStage01PlacedRoleEmission {
    const char *carrier_type;
    int32_t packed_kind, packed_data;
    ObjectKind native_kind;
    Rect box;
    int32_t flags;
} MarvelStage01PlacedRoleEmission;

typedef struct MarvelStage01PlacedWriter {
    const MarvelStage01TypedCatalog *catalog;
    uint64_t conversion; /* actual writer transaction retained by caller */
    LvlObject *rows;
    MarvelStage01ActorJoin *joins;
    size_t capacity,count;
    bool failed;
} MarvelStage01PlacedWriter;

/* Called at the actual supported role's append, after proving its typed
 * native payload (or positively source-supported no-payload actor). Every
 * output row and join commit together; no look-up by final name or row
 * index as provenance. Preserve the raw authored Scene's relative order. */
bool marvel_stage01_emit_placed_row(MarvelStage01PlacedWriter *,size_t source_ordinal,
    const MarvelStage01PlacedRoleEmission *,bool (*qualify_role)(
        void *,uint64_t,const MarvelStage01TypedActor *,const MarvelStage01PlacedRoleEmission *),
    void *writer_owner);

/* A complete section from the one real original conversion. count=0 is
 * accepted only for a positively completed (not missing) section. The
 * producer retains each immutable byte extent and supplies actual role,
 * group, action, template, actor and resource correspondence. */
typedef struct MarvelStage01LevelSection {
    const void *bytes;
    size_t size,count;
    uint64_t conversion;
    bool complete;
} MarvelStage01LevelSection;

/* Stock native TLVL v16 ordering, not stock TMNT value/default policy.
 * Attack records live in actual attacks.bin; room record is produced from
 * actual selected Stage receipt; Stage01 has no Survival/how-to-play. */
#define MARVEL_STAGE01_LEVEL_ARRAYS(A) \
 A(objects,objectCount,objectsOffset,LvlObject) \
 A(enemies,enemyCount,enemiesOffset,LvlEnemy) \
 A(camblocks,camBlockCount,camBlocksOffset,LvlCamBlock) \
 A(waves,waveCount,wavesOffset,LvlWave) \
 A(end_blocks,endBlockCount,endBlocksOffset,LvlWave) \
 A(groups,groupCount,groupsOffset,LvlGroup) \
 A(group_members,groupMemberCount,groupMembersOffset,int32_t) \
 A(settings,unused,settingsOffset,LvlSettings) \
 A(players,playerClassCount,playerClassesOffset,LvlPlayerClass) \
 A(pools,poolCount,poolsOffset,LvlPool) \
 A(spawners,spawnerCount,spawnersOffset,LvlSpawner) \
 A(equip_pairs,equipPairCount,equipPairsOffset,LvlEquipPair) \
 A(projectiles,projectileCount,projectilesOffset,LvlProjectile) \
 A(breakables,breakableCount,breakablesOffset,LvlBreakable) \
 A(triggers,trigger3DCount,trigger3DsOffset,LvlTrigger3D) \
 A(fxs,fxCount,fxOffset,LvlFX) \
 A(particle_fxs,particleFXCount,particleFXOffset,LvlParticleFX) \
 A(particle_projects,particleProjectCount,particleProjectsOffset,LvlParticleProject) \
 A(emitter_instances,emitterInstanceCount,emitterInstancesOffset,LvlEmitterInstance) \
 A(emitter_patterns,emitterPatternCount,emitterPatternsOffset,LvlEmitterPattern) \
 A(particle_instances,particleInstanceCount,particleInstancesOffset,LvlParticleInstance) \
 A(particle_patterns,particlePatternCount,particlePatternsOffset,LvlParticlePattern) \
 A(basic_anims,basicAnimCount,basicAnimsOffset,LvlBasicAnim) \
 A(cutscenes,cutsceneCount,cutscenesOffset,LvlCutscene) \
 A(cutscene_casts,cutsceneCastCount,cutsceneCastsOffset,LvlCutsceneCast) \
 A(cutscene_actions,cutsceneActionCount,cutsceneActionsOffset,LvlCutsceneAction) \
 A(cutscene_players,cutscenePlayerCount,cutscenePlayersOffset,LvlCutscenePlayer) \
 A(bosses,bossCount,bossesOffset,LvlBoss) \
 A(pickups,pickupCount,pickupsOffset,LvlPickup) \
 A(cutscene_vos,cutsceneVOCount,cutsceneVOsOffset,LvlCutsceneVO) \
 A(coordinators,spawnCoordinatorCount,spawnCoordinatorsOffset,LvlSpawnCoordinator) \
 A(hazards,hazardCount,hazardsOffset,LvlHazard) \
 A(autoscrolls,autoScrollCount,autoScrollsOffset,LvlAutoScroll) \
 A(sequencers,sequencerCount,sequencersOffset,LvlSequencer) \
 A(arrangements,arrangementCount,arrangementsOffset,LvlArrangement) \
 A(vehicle_spawners,vehicleSpawnerCount,vehicleSpawnersOffset,LvlVehicleSpawner) \
 A(static_hazards,staticHazardCount,staticHazardsOffset,LvlStaticHazard) \
 A(room_exits,roomExitCount,roomExitsOffset,LvlRoomExit) \
 A(exotics,exoticCount,exoticsOffset,LvlExotic) \
 A(textures,textureCount,texturesOffset,LvlTexture)

typedef struct MarvelStage01NativeSections {
#define SECTION(NAME,C,O,T) MarvelStage01LevelSection NAME;
    MARVEL_STAGE01_LEVEL_ARRAYS(SECTION)
#undef SECTION
} MarvelStage01NativeSections;

typedef struct MarvelStage01PairedStageInput {
    const MarvelStage01NativeContent *original;
    uint64_t conversion;
    const char *actual_stage_key,*actual_scene_key,*approved_level_key;
    const void *decoded_stage;
    size_t stage_extent,independent_sheet_count;
} MarvelStage01PairedStageInput;

typedef struct MarvelStage01NativeLevelWriterOps {
    void *ctx;
    /* Independent real paired writer closure, including Stage-only art
     * source append receipts and actual referenced Stage sheets. */
    bool (*verify_stage_art)(void *,const MarvelStage01PairedStageInput *);
    /* Independent completed typed payload and native layout/source
     * correspondence for every supplied Level section and source role.
     * Includes real original globals/attack and roster artifacts, not
     * infer from a table label, byte count or the section conversion ID. */
    bool (*verify_level_sections)(void *,const MarvelStage01PairedStageInput *,
        const MarvelStage01PlacedWriter *,const MarvelStage01NativeSections *);
} MarvelStage01NativeLevelWriterOps;

typedef struct MarvelStage01PairedNativeLevel {
    uint64_t conversion;
    MarvelRoomExitPreparedLevel level;
    MarvelExpectedStageLease stage;
    size_t independent_sheet_count;
    const MarvelStage01ActorJoin *joins;
    size_t join_count;
} MarvelStage01PairedNativeLevel;

/* Compose an actual paired native decoded TSTG and TLVL; never perform
 * a second source read or generate absent sections. Output is caller
 * owned, writes only after accepted transaction, no compression/packaging
 * file, no Git, no native mount. Route sealed lease to existing original
 * package/staging owner for LZ11 and exact copied bytes verification. */
bool marvel_stage01_assemble_paired_native_level(const MarvelStage01PairedStageInput *,
    const MarvelStage01PlacedWriter *,const MarvelStage01NativeSections *,
    const MarvelStage01NativeLevelWriterOps *,void *decoded_level,size_t capacity,
    MarvelStage01PairedNativeLevel *);

#endif
