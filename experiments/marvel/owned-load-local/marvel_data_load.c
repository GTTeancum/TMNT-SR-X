#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <hal/video.h>
#include <hal/debug.h>
#include "marvel_stage01_source_admission.h"
#ifdef MARVEL_SOURCE_AUDIO_GATE_BUILD
#include "marvel_stage01_audio_catalog_preflight.h"
#include "marvel_stage01_source_audio_guest_preflight.h"
#endif
#ifdef MARVEL_PRODUCT_GATE_BUILD
#include "marvel_stage01_product_preflight.h"
#ifdef MARVEL_RESOURCE_GATE_BUILD
#include "marvel_stage01_native_resource_preflight.h"
#ifdef MARVEL_ROOM_RESOURCE_GATE_BUILD
#include "marvel_stage_data_catalog_owner.h"
#ifdef MARVEL_ATTACK_GATE_BUILD
#include "marvel_stage01_attack_preflight.h"
#ifdef MARVEL_STAGE_ART_GATE_BUILD
#include "marvel_stage01_native_stage_preflight.h"
#ifdef MARVEL_FX_INIT_GATE_BUILD
#include "marvel_stage01_fx_init_preflight.h"
#endif
#ifdef MARVEL_STATIC_ART_DRAW_GATE_BUILD
#include "marvel_stage01_native_static_art_draw.h"
#ifdef MARVEL_PRODUCT_LEVEL_METADATA_GATE_BUILD
#include "marvel_stage01_native_level_metadata_preflight.h"
#ifdef MARVEL_HERO_CLASS_GATE_BUILD
#include "marvel_stage01_hero_class_load_preflight.h"
#ifndef MARVEL_HERO_ROOM_MANIFEST_SHA
#error Supply independently verified native retained actor manifest digest.
#endif
static MarvelStage01HeroClassLoadPreflight *hero_class;
#endif
#ifdef MARVEL_PARTICLE_POOL_GATE_BUILD
#include "marvel_stage01_particle_pool_preflight.h"
#endif
#if defined(MARVEL_PLAIN_CLASS_GATE_BUILD)||defined(MARVEL_COMBINED_CLASS_GATE_BUILD)
#include "marvel_stage01_audio_catalog_preflight.h"
#ifndef MARVEL_AUDIO_CATALOG_SHA256_HEX
#error Supply independently approved original named source audio catalog conversion receipt
#endif
#endif
#ifdef MARVEL_VISUAL_PACKAGE_GATE_BUILD
#include "marvel_stage01_visual_package_preflight.h"
#ifdef MARVEL_EAGER_ONE_GATE_BUILD
#include "marvel_stage01_eager_one_preflight.h"
#include "marvel_stage01_eager_one_resource_preflight.h"
#include "marvel_stage01_spawn_sequence_preflight.h"
#endif
#ifdef MARVEL_COMBINED_CLASS_GATE_BUILD
#include "marvel_stage01_basic_class_frame_preflight.h"
#include "marvel_stage01_newspaper_resource_preflight.h"
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
#include "marvel_stage01_joint_eager_scope.h"
#ifdef MARVEL_JOINT_REMAINING_GATE_BUILD
#include "marvel_stage01_joint_remaining_scope.h"
#ifdef MARVEL_JOINT_DUMPSTER_GATE_BUILD
#include "marvel_stage01_joint_dumpster_scope.h"
#ifdef MARVEL_JOINT_FULLROOM_GATE_BUILD
#include "marvel_stage01_joint_room_scope.h"
#ifdef MARVEL_JOINT_FULL_DRAW_BUILD
#include "marvel_level01_joint_full_room_draw.h"
#endif
#ifdef MARVEL_JOINT_FULL_POSTRESET_BUILD
#include "marvel_stage01_full_post_reset.h"
#ifdef MARVEL_JOINT_FULL_COLLISION_BUILD
#include "marvel_stage01_class_collision_session.h"
#endif
#endif
#endif
#include "marvel_source_sha256.h"
#endif
#include "marvel_stage01_hero_class_load_preflight.h"
#endif
#ifdef MARVEL_JOINT_BOSS_GATE_BUILD
#include "marvel_stage01_joint_boss_scope.h"
#ifdef MARVEL_JOINT_CAMERA_GATE_BUILD
#include "marvel_stage01_joint_camera_cinematic_scope.h"
#ifdef MARVEL_JOINT_CAMERA_HERO_BUILD
#include "marvel_stage01_joint_camera_hero_attach.h"
#ifdef MARVEL_JOINT_CAMERA_DRAW_BUILD
#include "marvel_level01_joint_camera_draw.h"
#endif
#endif
#endif
#include "marvel_stage01_boss_audio_parameter_bridge.h"
#include "marvel_stage01_hero_class_load_preflight.h"
#include "marvel_original_audio_parameter_owner.h"
#include "marvel_source_sha256.h"
#include "ndsp_xbox.h"
#endif
#ifdef MARVEL_WAVE17_POSTRESET_GATE_BUILD
#include "marvel_stage01_joint_wave17_scope.h"
#include "marvel_stage01_hero_class_load_preflight.h"
#endif
#ifdef MARVEL_JOINT_EAGER_EXPANDED_BUILD
#include "marvel_native_memory_snapshot.h"
#endif
#ifdef MARVEL_JOINT_EAGER_DRAW_BUILD
#include "marvel_level01_joint_eager_draw.h"
#endif
#include "marvel_stage01_spawn_sequence_preflight.h"
#endif
#endif
#endif
#endif
#endif
#endif
#endif
#endif
#endif
#endif

#define COUNT(a) (sizeof(a)/sizeof((a)[0]))
#define MARVEL_LIMIT (2u*1024u*1024u)
/* Distinct retained typed source buffers: every Bytes view survives next read.
 * The catalog budget is explicitly bounded above the observed Stage01 counts;
 * exceeding any capacity rejects the source instead of dropping actor fields. */
static uint8_t engine_bytes[8u*1024u], menu_bytes[8u*1024u],
    game_bytes[128u*1024u], stage_bytes[64u*1024u],
    scene_bytes[2u*1024u*1024u], playfield_bytes[512u*1024u];
static uint8_t read_window[4096];
static char path[512];
static MarvelStage01TypedActor actors[512];
static MarvelCookedRoleField role_fields[65536];
static MarvelStage01TypedGroup groups[256];
static MarvelCookedGuid members[1024];
static MarvelCookedHeight height_rows[80u*1024u];
static MarvelStage01TypedCatalog catalog={
    .objects=actors,.object_capacity=COUNT(actors),
    .fields=role_fields,.field_capacity=COUNT(role_fields),
    .groups=groups,.group_capacity=COUNT(groups),
    .members=members,.member_capacity=COUNT(members)
};
static MarvelStage01SourceAdmission admission;

/* Preserve the old StageData record offsets 0..16, then append source
 * chain status (17..32), nine words per original typed-file visit, then
 * the accepted retained original source projection. SMOKE_OK means these
 * original source admissions only, never native mount. */
#define VISIT_BASE 33u
#define VISIT_WORDS 9u
#define ORIGINAL_BASE (VISIT_BASE+VISIT_WORDS*MARVEL_SOURCE_VISIT_COUNT)
#define SOURCE_RECORD_WORDS (ORIGINAL_BASE+5u+MARVEL_SOURCE_VISIT_COUNT)
#ifdef MARVEL_PRODUCT_GATE_BUILD
/* Same source diagnostic words, then actual native terrain leaf status.
 * No complete paired Stage/Level or product launch providers are created
 * by this compile/link gate. Native mount remains explicitly unattempted. */
#define PRODUCT_BASE SOURCE_RECORD_WORDS
static uint32_t native_terrain_scratch[64u*1024u];
static MarvelStage01ProductTerrainProof terrain_proof;
#ifdef MARVEL_RESOURCE_GATE_BUILD
#define RESOURCE_BASE (PRODUCT_BASE+15u)
#define RESOURCE_WORDS 8u
static MarvelStage01NativeResourcePreflightProof resource_proof;
#define RESOURCE_RECORD_WORDS (RESOURCE_BASE+5u+RESOURCE_WORDS*MARVEL_NATIVE_RESOURCE_SET_COUNT)
#ifdef MARVEL_ROOM_RESOURCE_GATE_BUILD
static MarvelStageDataCatalogOwner stage_owner;
static MarvelStageDataObject stage_objects[32];
static uint64_t stage_serial;
#ifdef MARVEL_ATTACK_GATE_BUILD
static uint8_t attack_bytes[1024u*1024u];
static MarvelStage01AttackPreflight attack_proof;
#define ATTACK_BASE (RESOURCE_RECORD_WORDS+8u)
#ifdef MARVEL_STAGE_ART_GATE_BUILD
static MarvelStage01NativeStagePreflight stage_art;
#define STAGE_BASE (ATTACK_BASE+14u)
#define STAGE_END (STAGE_BASE+13u)
#ifdef MARVEL_FX_INIT_GATE_BUILD
static MarvelStage01FXInitPreflight fx_proof;
static uint64_t fx_source_serial;
#define FX_BASE STAGE_END
#define FX_END (FX_BASE+10u)
#else
#define FX_END STAGE_END
#endif
#ifdef MARVEL_STATIC_ART_DRAW_GATE_BUILD
static MarvelStage01StaticArtDrawProof art_proof;
static uint8_t render_priorities_bytes[8192];
#define ART_BASE FX_END
#ifdef MARVEL_PRODUCT_LEVEL_METADATA_GATE_BUILD
static MarvelStage01LevelMetadataPreflight level_metadata;
#define LEVEL_BASE (ART_BASE+20u)
#ifdef MARVEL_CHARACTER_FX_GATE_BUILD
#define CHAR_FX_BASE (LEVEL_BASE+22u)
#define CHAR_FX_END (CHAR_FX_BASE+8u)
#ifdef MARVEL_PARTICLE_POOL_GATE_BUILD
static MarvelStage01ParticlePoolPreflight particle_proof;
static uint64_t particle_serial;
#ifdef MARVEL_DIRECT_PARTICLE_GATE_BUILD
static MarvelStage01DirectParticlePreflight direct_particle;
#endif
#define PARTICLE_BASE CHAR_FX_END
#define PARTICLE_END (PARTICLE_BASE+14u)
#else
#define PARTICLE_END CHAR_FX_END
#endif
#ifdef MARVEL_VISUAL_PACKAGE_GATE_BUILD
#ifndef MARVEL_VISUAL_MVIS_SHA256_HEX
#error Supply independently approved private actual converter MVIS hash
#endif
#ifndef MARVEL_VISUAL_MART_SHA256_HEX
#error Supply independently approved private actual converter MART hash
#endif
static MarvelStage01VisualPackagePreflight visual_proof;
#ifdef MARVEL_BASIC_SHELL_GATE_BUILD
static MarvelStage01BasicShellPreflight basic_shell_proof;
#if defined(MARVEL_PLAIN_CLASS_GATE_BUILD)||defined(MARVEL_COMBINED_CLASS_GATE_BUILD)
static MarvelStage01AudioCatalogPreflight audio_catalog_proof;
static uint64_t audio_catalog_serial;
#endif
#ifdef MARVEL_PLAIN_CLASS_GATE_BUILD
static MarvelStage01PlainClassPreflight plain_classes;
#endif
#ifdef MARVEL_COMBINED_CLASS_GATE_BUILD
static MarvelStage01NewspaperResourcePreflight *newspaper_resources;
static MarvelStage01BasicClassFrameRecord combined_classes;
static uint64_t combined_serial;
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
static MarvelStage01JointEagerScope *joint_eager;
static MarvelStage01SpawnSequencePreflight joint_spawn;
#ifdef MARVEL_JOINT_REMAINING_GATE_BUILD
static MarvelStage01JointRemainingScope *joint_remaining;
#ifdef MARVEL_JOINT_DUMPSTER_GATE_BUILD
static MarvelStage01JointDumpsterScope *joint_dumpster;
#ifdef MARVEL_JOINT_FULLROOM_GATE_BUILD
static MarvelStage01JointRoomScope *joint_room;
#ifdef MARVEL_JOINT_FULL_DRAW_BUILD
static MarvelLevel01JointFullRoomDraw full_room_draw;
#endif
#ifdef MARVEL_JOINT_FULL_POSTRESET_BUILD
static MarvelStage01FullPostResetOwner full_post;
#ifdef MARVEL_JOINT_FULL_COLLISION_BUILD
static MarvelStage01ClassCollisionSession collision_session;
#endif
#endif
static uint8_t cube_actor_storage[4096],cube_project_storage[32768],spark_storage[8192];
static MarvelCookedBytes cube_actor,cube_project,spark_source;
static MarvelRetainedAnimOwner cube_spark_animations;
#endif
static uint8_t dumpster_actor_storage[4096],dumpster_project_storage[32768];
static MarvelCookedBytes dumpster_actor,dumpster_project;
static uint64_t dumpster_source_generation;
#endif
static MarvelStage01HeroClassLoadPreflight *remaining_characters;
#endif
#ifdef MARVEL_JOINT_BOSS_GATE_BUILD
static MarvelStage01JointBossScope *joint_boss;
#ifdef MARVEL_JOINT_CAMERA_GATE_BUILD
static MarvelStage01JointCameraCinematicScope *joint_camera;
#ifdef MARVEL_JOINT_CAMERA_HERO_BUILD
static MarvelStage01JointCameraHeroAttach *camera_hero;
#ifdef MARVEL_JOINT_FULL_HERO_BUILD
static MarvelStage01JointHeroResolver *room_hero_resolver;
#endif
static MarvelOriginalDamageCounter hero_damage;
static uint64_t hero_allocation_serial,hero_guid_serial;
#endif
static MarvelXboxOwnedFiles camera_files;
static MarvelCookedFileOps camera_file_ops;
#endif
static MarvelStage01HeroClassLoadPreflight *boss_characters;
static MarvelOriginalAudioParameterOwner boss_audio;
static MarvelCookedBytes boss_parameter_bytes;
static MarvelOriginalAudioParameterOps boss_audio_ops;
static MarvelStage01JointBossAudio boss_audio_bridge;
#endif
#ifdef MARVEL_WAVE17_POSTRESET_GATE_BUILD
static MarvelStage01JointWave17Scope *wave17;
static MarvelStage01HeroClassLoadPreflight *wave17_hero;
static MarvelXboxOwnedFiles wave17_files;
static MarvelCookedFileOps wave17_ops;
#endif
#endif
#endif
#endif
static uint64_t visual_serial;
#define VISUAL_BASE PARTICLE_END
#define DIRECT_PARTICLE_BASE (VISUAL_BASE+8u)
#ifdef MARVEL_DIRECT_PARTICLE_GATE_BUILD
#define BASIC_SHELL_BASE (DIRECT_PARTICLE_BASE+10u)
#ifdef MARVEL_BASIC_SHELL_GATE_BUILD
#define PLAIN_CLASS_BASE (BASIC_SHELL_BASE+10u)
#ifdef MARVEL_PLAIN_CLASS_GATE_BUILD
volatile uint32_t marvel_smoke_record[PLAIN_CLASS_BASE+14u];
#else
#ifdef MARVEL_HERO_CLASS_GATE_BUILD
#define HERO_CLASS_BASE PLAIN_CLASS_BASE
volatile uint32_t marvel_smoke_record[HERO_CLASS_BASE+84u];
#else
#ifdef MARVEL_COMBINED_CLASS_GATE_BUILD
#define COMBINED_CLASS_BASE PLAIN_CLASS_BASE
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
#if defined(MARVEL_JOINT_CAMERA_DRAW_BUILD)||defined(MARVEL_JOINT_FULL_POSTRESET_BUILD)
#ifdef MARVEL_FULL_LAYER_VISIBILITY_BUILD
#ifdef MARVEL_JOINT_FULL_HERO_COLLISION_BUILD
volatile uint32_t marvel_smoke_record[COMBINED_CLASS_BASE+210u];
#elif defined(MARVEL_JOINT_FULL_COLLISION_BUILD)
volatile uint32_t marvel_smoke_record[COMBINED_CLASS_BASE+196u];
#elif defined(MARVEL_JOINT_FULL_DRAW_BUILD)
volatile uint32_t marvel_smoke_record[COMBINED_CLASS_BASE+188u];
#elif defined(MARVEL_JOINT_FULL_HERO_BUILD)
volatile uint32_t marvel_smoke_record[COMBINED_CLASS_BASE+168u];
#else
volatile uint32_t marvel_smoke_record[COMBINED_CLASS_BASE+165u];
#endif
#else
volatile uint32_t marvel_smoke_record[COMBINED_CLASS_BASE+144u];
#endif
#else
volatile uint32_t marvel_smoke_record[COMBINED_CLASS_BASE+126u];
#endif
#else
volatile uint32_t marvel_smoke_record[COMBINED_CLASS_BASE+72u];
#endif
#else
#ifdef MARVEL_EAGER_ONE_GATE_BUILD
#define EAGER_BASE PLAIN_CLASS_BASE
volatile uint32_t marvel_smoke_record[EAGER_BASE+64u];
#else
volatile uint32_t marvel_smoke_record[PLAIN_CLASS_BASE];
#endif
#endif
#endif
#endif
#else
volatile uint32_t marvel_smoke_record[BASIC_SHELL_BASE];
#endif
#else
volatile uint32_t marvel_smoke_record[DIRECT_PARTICLE_BASE];
#endif
#else
volatile uint32_t marvel_smoke_record[PARTICLE_END];
#endif
#else
volatile uint32_t marvel_smoke_record[LEVEL_BASE+22u];
#endif
#else
volatile uint32_t marvel_smoke_record[ART_BASE+20u];
#endif
#else
volatile uint32_t marvel_smoke_record[FX_END];
#endif
#else
volatile uint32_t marvel_smoke_record[ATTACK_BASE+14u];
#endif
#else
volatile uint32_t marvel_smoke_record[RESOURCE_RECORD_WORDS+8u];
#endif
#else
volatile uint32_t marvel_smoke_record[RESOURCE_RECORD_WORDS];
#endif
#else
volatile uint32_t marvel_smoke_record[PRODUCT_BASE+15u];
#endif
#else
#ifdef MARVEL_SOURCE_AUDIO_GATE_BUILD
#define AUDIO_BASE SOURCE_RECORD_WORDS
volatile uint32_t marvel_smoke_record[AUDIO_BASE+42u];
#else
volatile uint32_t marvel_smoke_record[SOURCE_RECORD_WORDS];
#endif
#endif
enum { SMOKE_TAG=0x4d415256u, SMOKE_BOOT=0x424f4f54u,
       SMOKE_OK=0x4c4f4144u, SMOKE_BAD=0x4641494cu, SMOKE_SOURCE_V3=0x53524333u };

static uint32_t inflate_reason(const MarvelStage01SourceVisit *v)
{
    return v->observation.inflate_attempted ? (uint32_t)v->observation.inflate.reason : UINT32_MAX;
}
static uint32_t zlib_result(const MarvelStage01SourceVisit *v)
{
    return v->observation.inflate.has_zlib_result ? (uint32_t)v->observation.inflate.zlib_result : UINT32_MAX;
}
static void record(const MarvelStage01SourceAdmission *s,MarvelStage01SourceStatus status)
{
    const MarvelStage01SourceVisit *a=s->visits+MARVEL_SOURCE_STAGES;
    marvel_smoke_record[2]=(uint32_t)a->compressed_bytes;
    marvel_smoke_record[3]=(uint32_t)a->decoded.size;
    marvel_smoke_record[4]=(uint32_t)s->stage_rows;
    marvel_smoke_record[5]=(uint32_t)s->first_stage_index;
    marvel_smoke_record[6]=(uint32_t)s->first_stage_room_count;
    marvel_smoke_record[7]=!a->attempted ? UINT32_MAX :
        a->file_status==MARVEL_COOKED_CONTENT_OK ? (uint32_t)s->stage_status :
        (0x100u+(uint32_t)a->file_status)|((a->owner_flags&4u)?0:0x200u);
    marvel_smoke_record[8]=a->observation.inflate_attempted?1u:0u;
    marvel_smoke_record[9]=inflate_reason(a);
    marvel_smoke_record[10]=zlib_result(a);
    marvel_smoke_record[11]=(uint32_t)a->observation.inflate.produced_in_budget;
    marvel_smoke_record[12]=(uint32_t)a->observation.inflate.buffered_compressed;
    marvel_smoke_record[13]=(uint32_t)s->stage_matches;
    marvel_smoke_record[14]=s->stage_matches?(uint32_t)s->stage_ordinal:UINT32_MAX;
    marvel_smoke_record[15]=(uint32_t)s->stage_issue.at;
    marvel_smoke_record[16]=a->owner_flags;
    marvel_smoke_record[17]=SMOKE_SOURCE_V3;
    marvel_smoke_record[18]=(uint32_t)status;
    marvel_smoke_record[19]=(uint32_t)s->step;
    uint32_t typed=0;
    for (size_t i=0;i<MARVEL_SOURCE_VISIT_COUNT;++i) {
        const MarvelStage01SourceVisit *v=s->visits+i;
        const size_t n=VISIT_BASE+i*VISIT_WORDS;
        if (v->typed) typed|=1u<<i;
        marvel_smoke_record[n]=v->attempted?1u:0u;
        marvel_smoke_record[n+1]=v->attempted ? (uint32_t)v->file_status : UINT32_MAX;
        marvel_smoke_record[n+2]=(uint32_t)v->compressed_bytes;
        marvel_smoke_record[n+3]=(uint32_t)v->decoded.size;
        marvel_smoke_record[n+4]=v->typed?1u:0u;
        marvel_smoke_record[n+5]=inflate_reason(v);
        marvel_smoke_record[n+6]=zlib_result(v);
        marvel_smoke_record[n+7]=v->owner_flags;
        marvel_smoke_record[n+8]=(uint32_t)v->observation.inflate.buffered_compressed;
    }
    marvel_smoke_record[20]=typed;
    marvel_smoke_record[21]=(uint32_t)s->typed_objects;
    marvel_smoke_record[22]=(uint32_t)s->typed_fields;
    marvel_smoke_record[23]=(uint32_t)s->typed_groups;
    marvel_smoke_record[24]=(uint32_t)s->group_members;
    marvel_smoke_record[25]=(uint32_t)s->texture_objects;
    marvel_smoke_record[26]=(uint32_t)s->playfield.accepted_layers;
    marvel_smoke_record[27]=(uint32_t)s->collision.width;
    marvel_smoke_record[28]=(uint32_t)s->collision.height;
    marvel_smoke_record[29]=s->visits[MARVEL_SOURCE_GAME].attempted &&
        s->visits[MARVEL_SOURCE_GAME].file_status==MARVEL_COOKED_CONTENT_OK ?
        (uint32_t)s->game_status:UINT32_MAX;
    marvel_smoke_record[30]=(uint32_t)s->game_issue.at;
    marvel_smoke_record[31]=(uint32_t)s->engine.max_players;
    marvel_smoke_record[32]=(uint32_t)s->game.max_heroes_per_seat;
    marvel_smoke_record[ORIGINAL_BASE]=s->admitted?1u:0u;
    marvel_smoke_record[ORIGINAL_BASE+1]=(uint32_t)s->original.height_count;
    marvel_smoke_record[ORIGINAL_BASE+2]=(uint32_t)s->original.scene_bytes.size;
    marvel_smoke_record[ORIGINAL_BASE+3]=(uint32_t)s->original.playfield_bytes.size;
    marvel_smoke_record[ORIGINAL_BASE+4]=s->admitted?(uint32_t)s->stage_ordinal:UINT32_MAX;
    for (size_t i=0;i<MARVEL_SOURCE_VISIT_COUNT;++i)
        marvel_smoke_record[ORIGINAL_BASE+5u+i]=(uint32_t)s->visits[i].observation.inflate.produced_in_budget;
}
#define BUFFER(a) {a,sizeof(a)}
#ifdef MARVEL_PRODUCT_GATE_BUILD
static void record_terrain(const MarvelStage01ProductTerrainProof *p)
{
    marvel_smoke_record[PRODUCT_BASE]=0x50524431u; /* PRD1 */
    marvel_smoke_record[PRODUCT_BASE+1]=(uint32_t)p->status;
    marvel_smoke_record[PRODUCT_BASE+2]=(uint32_t)p->packed_bytes;
    marvel_smoke_record[PRODUCT_BASE+3]=(uint32_t)p->compared_points;
    marvel_smoke_record[PRODUCT_BASE+4]=(uint32_t)p->marker_ordinal;
    marvel_smoke_record[PRODUCT_BASE+5]=(uint32_t)(int32_t)p->marker_height;
    marvel_smoke_record[PRODUCT_BASE+6]=(uint32_t)(int32_t)p->marker_pit_height;
    marvel_smoke_record[PRODUCT_BASE+7]=(uint32_t)p->marker_flags;
    for (unsigned i=0;i<6;++i)
        marvel_smoke_record[PRODUCT_BASE+8u+i]=p->distinct_strips[i];
    marvel_smoke_record[PRODUCT_BASE+14]=0; /* actual native room mount not attempted */
}
#ifdef MARVEL_RESOURCE_GATE_BUILD
static void record_resources(const MarvelStage01NativeResourcePreflightProof *p,bool attempted)
{
    marvel_smoke_record[RESOURCE_BASE]=0x52534331u; /* RSC1 */
    marvel_smoke_record[RESOURCE_BASE+1]=attempted?(p->admitted?1u:2u):0u;
    marvel_smoke_record[RESOURCE_BASE+2]=p->loaded_sets;
    marvel_smoke_record[RESOURCE_BASE+3]=p->resident_sheets;
    marvel_smoke_record[RESOURCE_BASE+4]=p->failed_set;
    for (unsigned i=0;i<MARVEL_NATIVE_RESOURCE_SET_COUNT;++i) {
        const MarvelNativeResourceObservation *v=p->observed+i;
        const size_t n=RESOURCE_BASE+5u+i*RESOURCE_WORDS;
        marvel_smoke_record[n]=v->version;
        marvel_smoke_record[n+1]=v->clips;
        marvel_smoke_record[n+2]=v->frames;
        marvel_smoke_record[n+3]=v->sheets;
        marvel_smoke_record[n+4]=v->rows;
        marvel_smoke_record[n+5]=v->messages;
        marvel_smoke_record[n+6]=v->texture_bytes;
        marvel_smoke_record[n+7]=v->live?1u:0u;
    }
}
#endif
#endif
#ifdef MARVEL_ROOM_RESOURCE_GATE_BUILD
/* Capture the same actual original StageList into the retained owner. A
 * valid independent writer origin is not a Story-selected live context. */
static bool record_stage_catalog(const MarvelStage01SourceAdmission *s)
{
    const unsigned n=RESOURCE_RECORD_WORDS;
    MarvelLevelStageOrigin origin={0}, forbidden={0};
    MarvelStageDataLiveSelection live={0};
    const bool captured=marvel_stage_data_catalog_capture(&stage_owner,
        s->visits[MARVEL_SOURCE_STAGES].decoded,stage_objects,COUNT(stage_objects),&stage_serial);
    const MarvelStageDataObject *row=marvel_stage_data_catalog_at(&stage_owner,s->stage_ordinal);
    const MarvelLevelSelectionOwner selection=marvel_stage_data_level_selection_owner(&stage_owner);
    const bool has_origin=marvel_stage_data_catalog_origin_at(&stage_owner,s->stage_ordinal,&origin);
    const bool has_live=marvel_stage_data_read_live_selection(&stage_owner,&live);
    const bool has_live_origin=row && selection.read_live_origin(selection.ctx,row->handle,&forbidden);
    const bool ok=captured && row && has_origin && !has_live && !has_live_origin &&
        row->occurrence.row.name.data==s->selection.name.data &&
        row->occurrence.row.name.size==s->selection.name.size &&
        row->occurrence.row.index==s->first_stage_index &&
        stage_owner.count==s->stage_rows && origin.source_ordinal==s->stage_ordinal;
    marvel_smoke_record[n]=0x43415431u; /* CAT1 */
    marvel_smoke_record[n+1]=ok?1u:2u;
    marvel_smoke_record[n+2]=(uint32_t)stage_owner.count;
    marvel_smoke_record[n+3]=has_origin?(uint32_t)origin.source_ordinal:UINT32_MAX;
    marvel_smoke_record[n+4]=row?(uint32_t)row->occurrence.row.index:UINT32_MAX;
    marvel_smoke_record[n+5]=(uint32_t)stage_owner.generation;
    marvel_smoke_record[n+6]=has_live?1u:0u;
    marvel_smoke_record[n+7]=has_live_origin?1u:0u;
    return ok;
}
#endif
#ifdef MARVEL_STATIC_ART_DRAW_GATE_BUILD
static uint32_t float_word(float v) {uint32_t w; memcpy(&w,&v,sizeof w); return w;}
#ifdef MARVEL_COMBINED_CLASS_GATE_BUILD
#ifdef MARVEL_JOINT_BOSS_GATE_BUILD
static bool boss_parameter_package(void*ctx,uint64_t generation,MarvelCookedBytes bytes)
{
    if(ctx!=&boss_audio||!audio_catalog_proof.accepted||generation!=audio_catalog_proof.catalog.generation||
       bytes.data!=boss_parameter_bytes.data||bytes.size!=boss_parameter_bytes.size||bytes.size!=228)return false;
    uint8_t actual[32];marvel_source_sha256(bytes.data,bytes.size,actual);
    static const uint8_t approved[32]={0xd1,0x03,0xae,0x66,0x3b,0x0c,0xf1,0x8c,0x0f,0xf6,0x69,0xd4,0x05,0xf4,0x3d,0x5a,
       0x64,0x4c,0xa1,0xbf,0x8c,0x94,0x7c,0x83,0xd4,0x19,0x92,0xc0,0x55,0xdb,0x87,0x89};
    return !memcmp(actual,approved,32);
}
static bool boss_parameter_registry(void*ctx,const MarvelOriginalAudioParameterOwner*o,uint64_t generation)
{return ctx==&boss_audio&&o==&boss_audio&&o->catalog==&audio_catalog_proof.catalog&&
    boss_parameter_package(ctx,generation,o->manifest);}
static bool boss_parameter_reached(void*ctx,const void*source,const MarvelOriginalAudioParameter*p,float value)
{return ctx==&boss_audio&&joint_boss&&source==&joint_boss->boss&&
    marvel_stage01_boss_audio_parameter_reached(source,p,value);}
static bool boss_current_voices(void*ctx,size_t*out)
{
    if(ctx!=&boss_audio||!out||!joint_boss||!joint_boss->scope||gAudioHooks)return false;
    size_t n=0;for(int ch=0;ch<24;ch++)if(ndspChnIsPlaying(ch))n++;
    *out=n;return true;
}
#ifdef MARVEL_JOINT_CAMERA_HERO_BUILD
static bool owns_unused_hero_prerequisites(const void*ctx,const MarvelHeroClassInputs*h)
{
 const MarvelStage01HeroClassLoadPreflight*p=ctx;
 return p&&p==boss_characters&&p->prepared&&!p->passed&&h==&p->inputs&&h->prepared&&!h->failed&&
        h->players.count==0&&!h->players.last_join&&!p->proof.running&&!p->proof.passed&&
        p->proof.phase==MARVEL_HERO_CLASS_PROOF_EMPTY&&!p->proof.actual_bodies&&h->assets.animations==&newspaper_resources->animations;
}
#endif
static bool prepare_boss_audio(void)
{
    size_t n=0;void*m=dataReadFile("manifest/OriginalAudioParameters.mpar",&n);
    if(!m||n!=228)return false;boss_parameter_bytes=(MarvelCookedBytes){m,n};
    boss_audio_ops=(MarvelOriginalAudioParameterOps){.ctx=&boss_audio,.owns_actual_parameter_registry=boss_parameter_registry,
        .reached_original_parameter_set=boss_parameter_reached,.read_actual_source_voice_count=boss_current_voices};
    if(!marvel_original_audio_parameters_admit(&boss_audio,&audio_catalog_proof.catalog,boss_parameter_bytes,
       boss_parameter_package,&boss_audio,&boss_audio_ops))return false;
    boss_audio_bridge=(MarvelStage01JointBossAudio){.ctx=&boss_audio,.set_original_audio_parameter=marvel_stage01_boss_audio_parameter_set};
    return true;
}
#endif
#ifdef MARVEL_JOINT_DUMPSTER_GATE_BUILD
static bool dumpster_digest(MarvelCookedBytes b,const char*hex,size_t expected)
{
 if(!b.data||b.size!=expected||!hex||strlen(hex)!=64)return false;
 uint8_t want[32],actual[32];for(size_t i=0;i<32;i++){unsigned v=0;for(unsigned j=0;j<2;j++){
  const char c=hex[2*i+j];if(c>='0'&&c<='9')v=v*16+(unsigned)(c-'0');else if(c>='a'&&c<='f')v=v*16+(unsigned)(c-'a'+10);else return false;}want[i]=(uint8_t)v;}
 marvel_source_sha256(b.data,b.size,actual);return !memcmp(want,actual,32);
}
static bool dumpster_owned_source(void*ctx,MarvelCookedBytes key,MarvelCookedBytes bytes,uint64_t gen)
{
 if(ctx!=&particle_proof||!bytes.data)return false;
#ifdef MARVEL_JOINT_FULLROOM_GATE_BUILD
 if(marvel_cooked_string_equals(key,"FX\\CosmicCubeSparks"))return gen==dumpster_source_generation&&
     bytes.data==cube_actor.data&&bytes.size==cube_actor.size;
 if(marvel_cooked_string_equals(key,"Particles\\CosmicCubeSparks"))return gen==dumpster_source_generation&&
     bytes.data==cube_project.data&&bytes.size==cube_project.size;
 if(marvel_cooked_string_equals(key,"Animations\\Pickup\\CosmicCube\\Spark\\Spark")||
    marvel_cooked_string_equals(key,"Animations/Pickup/CosmicCube/Spark/Spark")){
   const MarvelRetainedAnimAsset*a=marvel_retained_anim_read(&cube_spark_animations,key);
   return a&&gen==a->source_generation&&bytes.data==spark_source.data&&bytes.size==spark_source.size&&
      a->source_data.data==bytes.data&&a->source_data.size==bytes.size&&marvel_retained_anim_owns(&cube_spark_animations,a);
 }
#endif
 if(marvel_cooked_string_equals(key,"FX\\SpawnDumpster"))return gen==dumpster_source_generation&&
     bytes.data==dumpster_actor.data&&bytes.size==dumpster_actor.size;
 if(marvel_cooked_string_equals(key,"Particles\\SpawnDumpster"))return gen==dumpster_source_generation&&
     bytes.data==dumpster_project.data&&bytes.size==dumpster_project.size;
 if(marvel_cooked_string_equals(key,"Animations\\Particles\\Garbage\\Garbage")){
    MarvelParticleRuntimeOwner*o=particle_proof.owner;MarvelParticleNativeResource resource={0};
    return o&&gen==o->source_generation&&bytes.data==particle_proof.animators[1].data&&bytes.size==particle_proof.animators[1].size&&
       o->assets.rows[1].live&&o->assets.rows[1].actual_source.data==bytes.data&&o->assets.rows[1].actual_source.size==bytes.size&&
       marvel_particle_assets_read(&o->assets,key,&resource)&&marvel_particle_assets_owns(&o->assets,key,&resource);
 }
 return false;
}
static bool prepare_dumpster_source(uint64_t gen)
{
 static const uint8_t a[]="Actor2d/FX/SpawnDumpster",p[]="Particles/SpawnDumpster";
 MarvelXboxOwnedFiles f={.compressed_limit=65536};MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&f);
 if(!gen||dumpster_source_generation||marvel_cooked_open_typed((MarvelCookedBytes){a,sizeof a-1},&ops,path,sizeof path,
      dumpster_actor_storage,sizeof dumpster_actor_storage,read_window,sizeof read_window,&dumpster_actor)!=MARVEL_COOKED_CONTENT_OK||
    marvel_cooked_open_typed((MarvelCookedBytes){p,sizeof p-1},&ops,path,sizeof path,
      dumpster_project_storage,sizeof dumpster_project_storage,read_window,sizeof read_window,&dumpster_project)!=MARVEL_COOKED_CONTENT_OK||
    !dumpster_digest(dumpster_actor,"b8910460e9bab43902e2adf19afa053e10495d392f9878e20dc730eab1bf6e37",256)||
    !dumpster_digest(dumpster_project,"c05a94cd806cb64c9952bb6921a78c1151d7227798e3c5813f082fbe007d8656",10827))return false;
 dumpster_source_generation=gen;return true;
}
#ifdef MARVEL_JOINT_FULLROOM_GATE_BUILD
static bool prepare_cube_source(uint64_t gen)
{
 static const uint8_t a[]="Actor2d/FX/CosmicCubeSparks",p[]="Particles/CosmicCubeSparks",k[]="Animations/Pickup/CosmicCube/Spark/Spark";
 MarvelXboxOwnedFiles f={.compressed_limit=65536};MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&f);
 if(gen!=dumpster_source_generation||marvel_cooked_open_typed((MarvelCookedBytes){a,sizeof a-1},&ops,path,sizeof path,
      cube_actor_storage,sizeof cube_actor_storage,read_window,sizeof read_window,&cube_actor)!=MARVEL_COOKED_CONTENT_OK||
    marvel_cooked_open_typed((MarvelCookedBytes){p,sizeof p-1},&ops,path,sizeof path,
      cube_project_storage,sizeof cube_project_storage,read_window,sizeof read_window,&cube_project)!=MARVEL_COOKED_CONTENT_OK||
    marvel_cooked_open_typed((MarvelCookedBytes){k,sizeof k-1},&ops,path,sizeof path,
      spark_storage,sizeof spark_storage,read_window,sizeof read_window,&spark_source)!=MARVEL_COOKED_CONTENT_OK||
    !dumpster_digest(cube_actor,"a7ee53e4c870d251172611708f2e6b6473e915ea371558c4fd8b99bbc4c515ee",249)||
    !dumpster_digest(cube_project,"ed1c20a379b0b852c8a0a6cf5c54f4a787204920cac51adf140729163e30414a",5496)||
    !dumpster_digest(spark_source,"f34100ccb4475a8195e5b7a7049e29862667960125717ca34c7db5f318953aea",2537))return false;
 size_t n=0;void*m=dataReadFile("manifest/CubeSpark.manb",&n);
 if(!m||!dumpster_digest((MarvelCookedBytes){m,n},"35d6a9fd23c5da14d4327717311ffcfa0f3481283ff3e1e413ec4dfee7cac684",311)){free(m);return false;}
 bool ok=marvel_retained_anim_manifest_read(&cube_spark_animations,(MarvelCookedBytes){m,n});free(m);
 return ok&&cube_spark_animations.count==1&&marvel_retained_anim_load(&cube_spark_animations,(MarvelCookedBytes){k,sizeof k-1},spark_source,gen);
}
#endif
#endif
static bool combined_class_visit(void*owner,const MarvelLevel01VisualPackage*visual,const void*level,size_t extent)
{
    (void)owner;
    const MarvelNativeAttackOwner*attack=marvel_attack_fx_runtime_attack_owner(fx_proof.runtime);
    marvel_smoke_record[COMBINED_CLASS_BASE]=0x43424631u; /* CBF1 actual live pending */
    if(!visual||visual->receipts.profile.header!=level||!attack||!attack->source_generation||!audio_catalog_proof.accepted||!art_proof.target)return false;
#ifdef MARVEL_JOINT_EAGER_EXPANDED_BUILD
    /* Native Basic shell scope already released every physical shell/view.
     * Only Wave's actual retained 16 material records plus Shadow are
     * reached on the next real class path. Release unused diagnostic
     * masters, preserve actual source receipts and native live material
     * references; do not re-admit historical texture residency. */
    if(!basic_shell_proof.accepted||basic_shell_proof.retired!=60||visual->material_count!=16)return false;
#ifdef MARVEL_JOINT_SHARED_MASTER_BUILD
    const size_t old_count=resource_proof.loaded_sets;
    marvel_stage01_native_resource_retire(&resource_proof);
    if(resource_proof.admitted||resource_proof.resident_sheets||resource_proof.texture_bytes)return false;
    marvel_smoke_record[COMBINED_CLASS_BASE+110u]=old_count;
#else
    const char *keep[17];for(unsigned i=0;i<16;i++)keep[i]=visual->materials[i].key;
    keep[16]="anim/Animations/Shadow/Shadow.anm";
    if(!marvel_stage01_native_resource_retain_exact_keys(&resource_proof,keep,17))return false;
    marvel_smoke_record[COMBINED_CLASS_BASE+110u]=resource_proof.partial_retired;
    marvel_smoke_record[COMBINED_CLASS_BASE+111u]=resource_proof.resident_sheets;
    marvel_smoke_record[COMBINED_CLASS_BASE+112u]=resource_proof.texture_bytes;
#endif
#endif
    newspaper_resources=calloc(1,sizeof *newspaper_resources);
    if(!newspaper_resources||
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
#if defined(MARVEL_JOINT_SHARED_MASTER_BUILD)
     !marvel_stage01_shared_master_resource_preflight(newspaper_resources,attack->source_generation,
#ifdef MARVEL_JOINT_FULL_HERO_BUILD
         "cef7c7a6515940619b471b44192af2d6c429fe1847ee14926308e5ab6db99eed",37)
#elif defined(MARVEL_JOINT_REMAINING_GATE_BUILD)
         "159acf798d405e71be639723ff0d8ea9dc4745efd9e55144bdb04ca88503fe49",33)
#elif defined(MARVEL_JOINT_CAMERA_HERO_BUILD)
         "7007211e8526bf9071ceab482abe497fce9577770ea49c87a2341a4fa4ba85fa",25)
#else
         "d6aa17dcec3fbe863d8fb96c7eef711f52289759833a98c551d9c1df2dfe7b26",21)
#endif
#elif defined(MARVEL_WAVE17_POSTRESET_GATE_BUILD)
     !marvel_stage01_wave17_enemy_newspaper_resource_preflight(newspaper_resources,attack->source_generation)
#elif defined(MARVEL_JOINT_EAGER_EXPANDED_BUILD)
     !marvel_stage01_expanded_enemy_newspaper_resource_preflight(newspaper_resources,attack->source_generation,
#ifdef MARVEL_JOINT_EAGER_ALL_BUILD
       true
#else
       false
#endif
     )
#else
     !marvel_stage01_joint_enemy_newspaper_resource_preflight(newspaper_resources,attack->source_generation)
#endif
#else
     !marvel_stage01_newspaper_resource_preflight(newspaper_resources,attack->source_generation)
#endif
    ){
        marvel_smoke_record[COMBINED_CLASS_BASE+1]=2;
        marvel_smoke_record[COMBINED_CLASS_BASE+30]=newspaper_resources?newspaper_resources->step:0;
        return false;
    }
    marvel_smoke_record[COMBINED_CLASS_BASE+30]=newspaper_resources->step;
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
#ifdef MARVEL_JOINT_REMAINING_GATE_BUILD
#ifdef MARVEL_JOINT_FULLROOM_GATE_BUILD
    joint_room=calloc(1,sizeof *joint_room);
    joint_camera=joint_room?&joint_room->camera:NULL;
    joint_boss=joint_camera?&joint_camera->boss:NULL;
    joint_remaining=joint_room?&joint_room->remaining:NULL;
    camera_files.compressed_limit=MARVEL_LIMIT;camera_file_ops=marvel_xbox_owned_file_ops(&camera_files);
#elif defined(MARVEL_JOINT_DUMPSTER_GATE_BUILD)
    joint_dumpster=calloc(1,sizeof *joint_dumpster);joint_remaining=joint_dumpster?&joint_dumpster->remaining:NULL;
#else
    joint_remaining=calloc(1,sizeof *joint_remaining);
#endif
    remaining_characters=calloc(1,sizeof *remaining_characters);
#ifdef MARVEL_JOINT_FULL_HERO_BUILD
    boss_characters=remaining_characters;room_hero_resolver=calloc(1,sizeof *room_hero_resolver);
#endif
    volatile uint32_t *detail=marvel_smoke_record+COMBINED_CLASS_BASE;
    if(remaining_characters)remaining_characters->guest_progress=&detail[116];
    if(!joint_remaining||!remaining_characters||
       #ifdef MARVEL_JOINT_FULL_HERO_BUILD
       !room_hero_resolver||!marvel_stage01_hero_class_prepare_inputs(remaining_characters,&admission,fx_proof.runtime,&newspaper_resources->animations)||
#else
       !marvel_stage01_class_character_catalog_only(remaining_characters,attack->source_generation)||
#endif
       !marvel_stage01_spawn_sequence_preflight(&joint_spawn,&catalog,attack->source_generation)||
#ifdef MARVEL_JOINT_FULLROOM_GATE_BUILD
       !prepare_boss_audio()||!prepare_dumpster_source(attack->source_generation)||!prepare_cube_source(attack->source_generation)||
       !marvel_stage01_joint_room_complete_prepare(joint_room,visual,&joint_spawn,&remaining_characters->inputs.catalog,
        &remaining_characters->inputs.player_ops,&boss_audio_bridge,&camera_file_ops,NULL,
#ifdef MARVEL_JOINT_FULL_HERO_BUILD
        remaining_characters->inputs.serial,
#else
        &combined_serial,
#endif
        dumpster_actor,dumpster_project,cube_actor,cube_project,&cube_spark_animations,&particle_proof,dumpster_owned_source)){
#elif defined(MARVEL_JOINT_DUMPSTER_GATE_BUILD)
       !prepare_dumpster_source(attack->source_generation)||
       !marvel_stage01_joint_dumpster_scope_prepare(joint_dumpster,visual,&joint_spawn,&remaining_characters->inputs.catalog,
         &remaining_characters->inputs.player_ops,&combined_serial,dumpster_actor,dumpster_project,&particle_proof,dumpster_owned_source)){
#else
       !marvel_stage01_joint_remaining_no_custom_scope_prepare(joint_remaining,visual,&joint_spawn,
        &remaining_characters->inputs.catalog,&remaining_characters->inputs.player_ops,&combined_serial)){
#endif
       detail[1]=2;return false;}
#ifdef MARVEL_JOINT_FULLROOM_GATE_BUILD
    joint_room->progress=&detail[81];joint_boss->progress=&detail[80];
#ifdef MARVEL_JOINT_FULL_HERO_BUILD
    if(!marvel_original_damage_counter_init(&hero_damage,attack->source_generation)||
       !marvel_stage01_joint_camera_hero_attach_external(room_hero_resolver,&joint_room->camera,&remaining_characters->inputs,
          remaining_characters,owns_unused_hero_prerequisites,&hero_damage,attack->source_generation,&hero_allocation_serial,&hero_guid_serial)){
        detail[1]=2;return false;}
    joint_camera->joint.hero_progress=&detail[81];
#endif
#ifdef MARVEL_JOINT_FULL_POSTRESET_BUILD
    full_post.progress=&detail[126];
    if(!marvel_stage01_joint_room_enable_post_reset(joint_room,&full_post)){detail[1]=2;return false;}
#ifdef MARVEL_FULL_LAYER_VISIBILITY_BUILD
    if(!marvel_stage01_joint_room_enable_visibility(joint_room)){detail[1]=2;return false;}
#ifdef MARVEL_JOINT_FULL_DRAW_BUILD
    if(!marvel_level01_joint_full_room_draw_enable(&full_room_draw,joint_room,true)){detail[1]=2;return false;}
    joint_camera->joint.extra_draw_progress=&detail[187];
#endif
#ifdef MARVEL_JOINT_FULL_COLLISION_BUILD
    collision_session.progress=&detail[188];
    if(!marvel_stage01_class_collision_configure(&collision_session,joint_room,
#ifdef MARVEL_JOINT_FULL_HERO_COLLISION_BUILD
           remaining_characters->inputs.serial
#else
           &combined_serial
#endif
       )){detail[1]=2;return false;}
    joint_camera->joint.collision_ctx=&collision_session;
    joint_camera->joint.prepare_actual_collision=marvel_stage01_class_collision_prepare;
    joint_camera->joint.finish_actual_collision=marvel_stage01_class_collision_finish;
    joint_camera->joint.record_actual_texture_invalidation=marvel_stage01_class_collision_texture;
#ifdef MARVEL_JOINT_FULL_HERO_COLLISION_BUILD
    joint_camera->joint.bind_actual_attached_hero_collision=marvel_stage01_class_collision_bind_attached_hero;
    joint_camera->joint.tick_actual_collision_with_hero=marvel_stage01_class_collision_tick_with_hero;
#endif
#endif
#endif
#endif
#elif defined(MARVEL_JOINT_DUMPSTER_GATE_BUILD)
    joint_dumpster->progress=&detail[80];
#endif
#elif defined(MARVEL_JOINT_BOSS_GATE_BUILD)
#ifdef MARVEL_JOINT_CAMERA_GATE_BUILD
#ifdef MARVEL_JOINT_CAMERA_HERO_BUILD
    camera_hero=calloc(1,sizeof *camera_hero);joint_camera=camera_hero?&camera_hero->scope:NULL;
#else
    joint_camera=calloc(1,sizeof *joint_camera);
#endif
    joint_boss=joint_camera?&joint_camera->boss:NULL;
    camera_files.compressed_limit=MARVEL_LIMIT;camera_file_ops=marvel_xbox_owned_file_ops(&camera_files);
#else
    joint_boss=calloc(1,sizeof *joint_boss);
#endif
    boss_characters=calloc(1,sizeof *boss_characters);
    volatile uint32_t *detail=marvel_smoke_record+COMBINED_CLASS_BASE;
    if(boss_characters)boss_characters->guest_progress=&detail[116];
    if(!joint_boss||!boss_characters||
#ifdef MARVEL_JOINT_CAMERA_HERO_BUILD
       !marvel_stage01_hero_class_prepare_inputs(boss_characters,&admission,fx_proof.runtime,&newspaper_resources->animations)||
#else
       !marvel_stage01_class_character_catalog_only(boss_characters,attack->source_generation)||
#endif
       !prepare_boss_audio()||!marvel_stage01_spawn_sequence_preflight(&joint_spawn,&catalog,attack->source_generation)||
#ifdef MARVEL_JOINT_CAMERA_GATE_BUILD
       !marvel_stage01_joint_camera_cinematic_scope_prepare(joint_camera,visual,&joint_spawn,
          &boss_characters->inputs.catalog,&boss_characters->inputs.player_ops,&boss_audio_bridge,&camera_file_ops,NULL,
#ifdef MARVEL_JOINT_CAMERA_HERO_BUILD
          boss_characters->inputs.serial)){
#else
          &combined_serial)){
#endif
#else
       !marvel_stage01_joint_boss_scope_prepare(joint_boss,visual,&joint_spawn,
          &boss_characters->inputs.catalog,&boss_characters->inputs.player_ops,&boss_audio_bridge,&combined_serial)){
#endif
        detail[1]=2;return false;}
    joint_boss->progress=&detail[80];
#ifdef MARVEL_JOINT_CAMERA_HERO_BUILD
    if(!marvel_original_damage_counter_init(&hero_damage,attack->source_generation)||
       !marvel_stage01_joint_camera_hero_attach_enable(camera_hero,&boss_characters->inputs,boss_characters,owns_unused_hero_prerequisites,
          &hero_damage,attack->source_generation,&hero_allocation_serial,&hero_guid_serial)){
        detail[1]=2;return false;}
    joint_camera->joint.hero_progress=&detail[81];
#ifdef MARVEL_JOINT_CAMERA_DRAW_BUILD
    if(!marvel_level01_joint_camera_draw_enable(joint_camera,true)){detail[1]=2;return false;}
    joint_camera->joint.extra_draw_progress=&detail[126];
#endif
#endif
#elif defined(MARVEL_WAVE17_POSTRESET_GATE_BUILD)
    wave17=calloc(1,sizeof *wave17);wave17_hero=calloc(1,sizeof *wave17_hero);
    wave17_files.compressed_limit=MARVEL_LIMIT;wave17_ops=marvel_xbox_owned_file_ops(&wave17_files);
    volatile uint32_t *detail=marvel_smoke_record+COMBINED_CLASS_BASE;
    if(wave17_hero)wave17_hero->guest_progress=&detail[114];
    if(!wave17||!wave17_hero||
       !marvel_stage01_hero_class_prepare_inputs(wave17_hero,&admission,fx_proof.runtime,&newspaper_resources->animations)||
       !marvel_stage01_spawn_sequence_preflight(&joint_spawn,&catalog,attack->source_generation)||
       !marvel_stage01_joint_wave17_scope_prepare(wave17,visual,&joint_spawn,&wave17_ops,&wave17_hero->inputs,&combined_serial)){
       detail[1]=2;return false;
    }
#ifdef MARVEL_WAVE17_ENEMY_POSTRESET_BUILD
    wave17->request_enemy_post_reset=true;
#endif
    joint_eager=&wave17->eager;
#else
    joint_eager=calloc(1,sizeof *joint_eager);
    if(!joint_eager||!marvel_stage01_spawn_sequence_preflight(&joint_spawn,&catalog,attack->source_generation)||
#ifdef MARVEL_JOINT_EAGER_EXPANDED_BUILD
       !marvel_stage01_joint_eager_expanded_scope_prepare(joint_eager,visual,&joint_spawn,&combined_serial,
#ifdef MARVEL_JOINT_EAGER_ALL_BUILD
         MARVEL_EAGER_PROFILE_ALL187
#else
         MARVEL_EAGER_PROFILE_PLAIN102
#endif
       )){
#else
       !marvel_stage01_joint_eager_scope_prepare(joint_eager,visual,&joint_spawn,&combined_serial)){
#endif
        marvel_smoke_record[COMBINED_CLASS_BASE+1]=2;return false;
    }
#ifdef MARVEL_JOINT_ALL_ENEMY_POSTRESET_BUILD
    joint_eager->request_enemy_post_reset=true;
#endif
#ifdef MARVEL_JOINT_EAGER_DRAW_BUILD
    if(!marvel_level01_joint_eager_draw_enable(joint_eager))return false;
#endif
#endif
#if !defined(MARVEL_JOINT_BOSS_GATE_BUILD)&&!defined(MARVEL_JOINT_REMAINING_GATE_BUILD)
    joint_eager->blocks.progress=&marvel_smoke_record[COMBINED_CLASS_BASE+80u];
#endif
#endif
    static MarvelStage01BasicClassFrameInput in;
    in=(MarvelStage01BasicClassFrameInput){.stage=&stage_art,.visual=visual,.actual_level_extent=extent,
#ifdef MARVEL_JOINT_SHARED_MASTER_BUILD
        .resources=NULL,.shared_material_owner=true,
#else
        .resources=&resource_proof,
#endif
        .attack_fx=fx_proof.runtime,.particles=&particle_proof,.direct=&direct_particle,.animations=&newspaper_resources->animations,
        .audio=&audio_catalog_proof.catalog,.newspaper_actor=newspaper_resources->actor,.newspaper_project=newspaper_resources->project,
        .asset_ctx=newspaper_resources,.owns_newspaper_asset=marvel_stage01_newspaper_resource_owns,
        #ifdef MARVEL_JOINT_CAMERA_HERO_BUILD
        .durable_serial=boss_characters->inputs.serial,
#else
        .durable_serial=&combined_serial,
#endif
        .target=art_proof.target,.progress=&marvel_smoke_record[COMBINED_CLASS_BASE+2],
        .newspaper_progress=&marvel_smoke_record[COMBINED_CLASS_BASE+64]
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
#ifdef MARVEL_JOINT_FULLROOM_GATE_BUILD
        ,.joint=&joint_camera->joint
#elif defined(MARVEL_JOINT_REMAINING_GATE_BUILD)
        ,.joint=&joint_remaining->joint
#elif defined(MARVEL_JOINT_BOSS_GATE_BUILD)
#ifdef MARVEL_JOINT_CAMERA_GATE_BUILD
        ,.joint=&joint_camera->joint
#else
        ,.joint=&joint_boss->joint
#endif
#elif defined(MARVEL_WAVE17_POSTRESET_GATE_BUILD)
        ,.joint=&wave17->joint
#else
        ,.joint=&joint_eager->joint
#endif
#endif
    };
    const bool ok=marvel_stage01_basic_class_frame_preflight(&combined_classes,&in);
    const MarvelStage01BasicClassFrameRecord *c=&combined_classes;
    volatile uint32_t *record=marvel_smoke_record+COMBINED_CLASS_BASE;
    record[1]=ok?1u:2u;record[2]=c->step;record[4]=c->plain;record[5]=c->basics;record[6]=c->particles;
    record[7]=c->constructed;record[8]=c->initialized;record[9]=c->reset;record[10]=c->dynamic;
    record[11]=c->source_random_draws;record[12]=c->basic_random_draws;record[13]=c->newspaper_pool_members;
    record[14]=c->source_message18_links;record[15]=c->plain_no_draw;record[16]=c->pfx_empty_draw;record[17]=c->shadow_posttick;
    record[18]=c->draw.physical_basics;record[19]=c->draw.active_basics;record[20]=c->draw.drawn_basics;record[21]=c->draw.blob_rows;
    record[22]=c->draw.flat_rows;record[23]=c->draw.other_rows;record[24]=c->draw.source_route_ordinal;
    record[25]=c->draw.static_checksum;record[26]=c->draw.live_checksum;record[27]=c->draw.live_nonclear;
    record[28]=c->actual_class_lifecycle;record[29]=c->retired;record[31]=0; /* not production mount */
    for(unsigned j=0;j<32;j++)memcpy((void*)(record+32u+j),c->failure+4u*j,4);
    record[64]=c->newspaper_asset_stage;record[65]=c->newspaper_spawn_step;record[66]=c->newspaper_member;
    record[67]=c->draw.route_viewpoint_index;record[68]=c->draw.route_intersecting_basics;
    record[69]=float_word(c->draw.route_center_x);record[70]=float_word(c->draw.route_center_y);record[71]=c->draw.drawn&&c->draw.live_changed;
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    record[72]=0x4a4e5431u; /* JNT1 */
#ifdef MARVEL_JOINT_FULLROOM_GATE_BUILD
    record[73]=joint_boss->authored_verified;record[74]=joint_boss->clone_verified;
    record[75]=c->selected_extra;record[76]=joint_camera->finished;
    record[77]=c->retained_joint!=NULL;record[78]=c->actual_class_lifecycle;record[79]=joint_boss->boss.audio_written;
    record[105]=joint_camera->camera.initialized;record[106]=joint_camera->camera.reset;record[107]=joint_camera->finish_step;
    record[108]=joint_room->dynamic_members;record[109]=joint_room->dynamic_links;
    record[118]=joint_remaining->breakable.count;record[119]=joint_remaining->pickup.count;
    record[120]=joint_remaining->spawner.count;record[121]=joint_remaining->animation.count;
    record[122]=joint_boss->eager.factory.character_count;record[123]=joint_camera->controllers_verified;
    record[124]=joint_camera->blocks_verified;record[125]=joint_camera->camera.starting_permission_visits;
#ifdef MARVEL_JOINT_FULL_POSTRESET_BUILD
    const MarvelStage01FullPostResetReceipt*p=&full_post.receipt;
    record[127]=p->physical_visits;record[128]=p->texture_visits;record[129]=p->inherited_empty;
    record[130]=p->characters;record[131]=p->enemies;record[132]=p->bosses;record[133]=p->breakables;
    record[134]=p->camblocks;record[135]=p->waves;record[136]=p->group_member_occurrences;record[137]=p->active_writes;
    record[138]=p->message_visits;record[139]=p->expected_messages;record[140]=p->expected_active_writes;
    record[141]=p->camera_queue_preserved;record[142]=p->complete;record[143]=(uint32_t)p->source_ordinal;
#ifdef MARVEL_FULL_LAYER_VISIBILITY_BUILD
    const MarvelLevel01FullVisibilityRecord*v=&c->original_layer_visibility;
    record[144]=c->original_static_texture_inits;record[145]=c->original_physical_refreshes;
    record[146]=c->original_static_texture_resets;record[147]=c->original_static_texture_invalidations;
    record[148]=v->authored_physical;record[149]=v->authored_textures;record[150]=v->dynamic;
    record[151]=v->visited;record[152]=v->updated;record[153]=v->skipped_inactive;
    record[154]=v->skipped_source_virtual;record[155]=v->visible;record[156]=v->audible;
    record[157]=(uint32_t)v->last_source_ordinal;record[158]=(uint32_t)v->last_physical_index;
    record[159]=v->completed;
    for(unsigned i=0;i<5;++i)record[160+i]=v->textures[i].computed|(v->textures[i].visible<<1)|(v->textures[i].audible<<2);
#ifdef MARVEL_JOINT_FULL_COLLISION_BUILD
    record[165]=collision_session.completed;record[166]=collision_session.source_bodies;record[167]=collision_session.source_active;
    record[168]=collision_session.source_need_test;record[169]=collision_session.logical_pending;record[170]=collision_session.physical_pending;
    record[171]=collision_session.source_direct11_visits;record[172]=collision_session.stats.tests;record[173]=collision_session.stats.contacts;
    for(unsigned i=0;i<MARVEL_SOURCE_COLLISION_TYPE_BITS;++i)record[174+i]=collision_session.source_type[i];
    record[185]=collision_session.diagnostic_stage;record[186]=collision_session.diagnostic_source_ordinal;
    record[187]=collision_session.diagnostic_kind;
#endif
#ifdef MARVEL_JOINT_FULL_HERO_BUILD
    #ifdef MARVEL_JOINT_FULL_HERO_COLLISION_BUILD
    record[196]=c->joint_hero_attached;record[197]=c->hero_initialized;record[198]=c->hero_posttick_visits;
    record[199]=collision_session.hero_bound;record[200]=collision_session.hero_tick_complete;record[201]=(uint32_t)collision_session.tick_visits;
    record[202]=collision_session.tick_active;record[203]=collision_session.tick_need_test;record[204]=collision_session.tick_body_pending;
    record[205]=collision_session.tick_logical_pending;record[206]=float_word(collision_session.scoped_tick_dt);
    record[207]=collision_session.attached_ref.object!=NULL;
    record[208]=collision_session.reset_stats.tests;record[209]=collision_session.reset_stats.contacts;
#else
    record[165]=c->joint_hero_attached;record[166]=c->hero_initialized;record[167]=c->hero_posttick_visits;
#endif
#ifdef MARVEL_JOINT_FULL_DRAW_BUILD
    const MarvelLevel01ActualCameraFrame*f=&c->draw.actual_camera;
    record[168]=f->source_camera;record[169]=f->raw_changed;record[170]=f->hero_compared;record[171]=f->hero_pixels_changed;
    record[172]=f->raw_presented;record[173]=f->black_fader_composited;record[174]=f->static_checksum;
    record[175]=f->raw_checksum;record[176]=f->without_hero_checksum;record[177]=f->final_checksum;
    record[178]=f->raw_nonbackground;record[179]=f->final_nonblack;record[180]=float_word(f->x);
    record[181]=float_word(f->y);record[182]=float_word(f->width);record[183]=float_word(f->height);record[184]=float_word(f->zoom);
    record[185]=full_room_draw.character_visits;record[186]=full_room_draw.camera_control_visits;
#endif
#endif
#endif
#endif
#elif defined(MARVEL_JOINT_REMAINING_GATE_BUILD)
    record[73]=joint_remaining->verified;record[74]=joint_remaining->count;record[75]=c->selected_extra;
    record[76]=joint_remaining->finished;record[77]=c->retained_joint!=NULL;record[78]=c->actual_class_lifecycle;
    record[118]=joint_remaining->breakable.count;record[119]=joint_remaining->pickup.count;
    record[120]=joint_remaining->spawner.count;record[121]=joint_remaining->animation.count;
    record[122]=joint_remaining->eager.factory.character_count;
#ifdef MARVEL_JOINT_DUMPSTER_GATE_BUILD
    record[123]=joint_dumpster->dynamic_members;record[124]=joint_dumpster->dynamic_links;record[125]=joint_dumpster->dumpsters.collisions;
#endif
#elif defined(MARVEL_JOINT_BOSS_GATE_BUILD)
    record[73]=joint_boss->authored_verified;record[74]=joint_boss->clone_verified;
    record[75]=c->selected_extra;record[76]=joint_boss->finished;
    record[77]=c->retained_joint!=NULL;record[78]=c->actual_class_lifecycle;
    record[79]=joint_boss->boss.audio_written;
    record[118]=joint_boss->boss.beam_init;record[119]=joint_boss->boss.enraged_init;
    record[120]=joint_boss->boss.outro_init;record[121]=(uint32_t)boss_audio.serial;
    record[122]=joint_boss->boss.reset;
#ifdef MARVEL_JOINT_CAMERA_GATE_BUILD
    record[123]=joint_camera->controllers_verified;record[124]=joint_camera->blocks_verified;
    record[125]=joint_camera->camera.starting_permission_visits;
    record[105]=joint_camera->camera.initialized;record[106]=joint_camera->camera.reset;record[107]=joint_camera->finish_step;
#ifdef MARVEL_JOINT_CAMERA_HERO_BUILD
    record[108]=c->joint_hero_attached;record[109]=c->hero_initialized;
    record[111]=c->hero_posttick_visits;
#endif
#endif
#else
    record[73]=joint_eager->enemies_verified;record[74]=joint_eager->blocks_verified;
    record[75]=c->selected_extra;record[76]=joint_eager->finished;
    record[77]=c->retained_joint!=NULL;record[78]=c->actual_class_lifecycle;
#ifdef MARVEL_WAVE17_POSTRESET_GATE_BUILD
    record[79]=wave17->post_reset_done;record[116]=wave17_hero->prepared;
    record[117]=wave17_hero->inputs.players.count;record[118]=wave17->cp_verified;
    record[119]=wave17->wave.active_writes;record[120]=wave17->wave.message_visits;
    record[121]=wave17->wave.enemy_messages;record[122]=wave17->wave.cinematic_messages;
    record[123]=wave17->wave.done;record[124]=wave17->finished;record[125]=wave17->enemy_post_reset_visits;
#else
    record[79]=0;/* no CamBlock group PostReset or gameplay */
    record[125]=joint_eager->enemy_post_reset_visits;
#endif
    #endif
    #ifdef MARVEL_JOINT_SHARED_MASTER_BUILD
    record[114]=c->shared_materials;record[115]=c->shared_actor_views;
#endif
    record[113]=c->source_static_sound_id_checks;
    record[82]=c->draw.physical_enemies;record[83]=c->draw.active_enemies;record[84]=c->draw.drawn_enemies;
    record[85]=c->draw.route_intersecting_enemies;record[86]=c->draw.without_enemies_checksum;
    record[87]=c->draw.enemy_comparison;record[88]=c->draw.enemy_pixels_changed;
    record[89]=c->draw.raw_world_before_fader;record[90]=c->draw.fader_unchanged;
    record[91]=c->draw.original_fader_state;record[92]=float_word(c->draw.original_fader_intensity);
    record[93]=c->draw.route_derived_segment;
#ifdef MARVEL_JOINT_CAMERA_DRAW_BUILD
    const MarvelLevel01ActualCameraFrame *f=&c->draw.actual_camera;
    record[127]=f->source_camera;record[128]=f->raw_changed;record[129]=f->hero_compared;record[130]=f->hero_pixels_changed;
    record[131]=f->raw_presented;record[132]=f->black_fader_composited;record[133]=f->static_checksum;
    record[134]=f->raw_checksum;record[135]=f->without_hero_checksum;record[136]=f->final_checksum;
    record[137]=f->raw_nonbackground;record[138]=f->final_nonblack;
    record[139]=float_word(f->x);record[140]=float_word(f->y);record[141]=float_word(f->width);record[142]=float_word(f->height);record[143]=float_word(f->zoom);
#endif
#ifdef MARVEL_JOINT_CAMERA_GATE_BUILD
    const MarvelStage01ClassCinematicCompleteReceipt *cr=&joint_camera->cast_receipt;
    record[82]=cr->failed_check;record[83]=(uint32_t)cr->controller_index;record[84]=(uint32_t)cr->source_controller;
    record[85]=(uint32_t)cr->local_cast;record[86]=cr->cast_kind;record[87]=cr->cast_named_occurrences;
    record[88]=cr->program_flags;record[89]=cr->program_cursor;record[90]=cr->native_state;
    record[91]=cr->native_current;record[92]=cr->native_flags;record[93]=cr->exact_source_complete;
#endif
#ifdef MARVEL_JOINT_EAGER_EXPANDED_BUILD
    MarvelNativeMemorySnapshot memory={0};
    if(marvel_native_memory_snapshot(&memory)){
      record[94]=memory.total_pages;record[95]=memory.available_pages;record[96]=memory.virtual_committed;record[97]=memory.virtual_reserved;
      record[98]=memory.texture_allocated;record[99]=memory.texture_peak;record[100]=memory.render_allocated;
      record[101]=memory.texture_oom;record[102]=memory.texture_invalid;record[103]=memory.td_logical;record[104]=memory.td_resident;
      #if !defined(MARVEL_JOINT_BOSS_GATE_BUILD)&&!defined(MARVEL_JOINT_REMAINING_GATE_BUILD)
      for(unsigned i=0;i<5;i++)record[105+i]=(uint32_t)joint_eager->enemy_type_count[i];
#endif
    }
#endif
    if(ok&&c->retained_joint){
        /* Its actual source/visual/candidate authority is borrowed from
         * this synchronous visit. Retain the real native Scene and all
         * accepted source buffers in place. No stock teardown or mount. */
        #if defined(MARVEL_JOINT_REMAINING_GATE_BUILD)
#ifdef MARVEL_JOINT_FULLROOM_GATE_BUILD
        const size_t expected=412;
#elif defined(MARVEL_JOINT_DUMPSTER_GATE_BUILD)
        const size_t expected=178;
#else
        const size_t expected=170;
#endif
#elif defined(MARVEL_JOINT_BOSS_GATE_BUILD)
#ifdef MARVEL_JOINT_CAMERA_GATE_BUILD
        const size_t expected=175;
#else
        const size_t expected=128;
#endif
#elif defined(MARVEL_WAVE17_POSTRESET_GATE_BUILD)
        const size_t expected=196;
#elif defined(MARVEL_JOINT_EAGER_EXPANDED_BUILD)
        const size_t expected=137+joint_eager->expected_enemies;
#else
        const size_t expected=193;
#endif
        const bool scoped=
#ifdef MARVEL_JOINT_FULLROOM_GATE_BUILD
            joint_room->complete_authored&&joint_camera->finished&&joint_boss->authored_verified==244&&
            joint_boss->clone_verified==100&&joint_camera->controllers_verified==30&&joint_camera->blocks_verified==16&&
            joint_room->dynamic_members==4&&joint_room->dynamic_links==4&&joint_remaining->breakable.count==13&&
            joint_remaining->pickup.count==9&&joint_remaining->spawner.count==11&&
            joint_boss->eager.factory.character_count==224&&boss_audio.serial==1&&
#ifdef MARVEL_JOINT_FULL_POSTRESET_BUILD
            full_post.receipt.complete&&full_post.receipt.physical_visits==412&&full_post.receipt.texture_visits==5&&
#ifdef MARVEL_FULL_LAYER_VISIBILITY_BUILD
            c->original_layer_visibility.completed&&c->original_static_texture_inits==5&&
            c->original_physical_refreshes==412&&c->original_static_texture_resets==5&&
            c->original_static_texture_invalidations==5&&
#ifdef MARVEL_JOINT_FULL_COLLISION_BUILD
            collision_session.completed&&
#ifdef MARVEL_JOINT_FULL_HERO_COLLISION_BUILD
            collision_session.hero_bound&&collision_session.hero_tick_complete&&collision_session.tick_visits==1&&
#endif
#endif
#ifdef MARVEL_JOINT_FULL_HERO_BUILD
            c->joint_hero_attached&&c->hero_initialized==5&&c->hero_posttick_visits==1&&
#ifdef MARVEL_JOINT_FULL_DRAW_BUILD
            c->draw.actual_camera.source_camera&&c->draw.actual_camera.raw_presented&&c->draw.actual_camera.black_fader_composited&&
            !c->draw.actual_camera.final_nonblack&&
#endif
#endif
#endif
#endif
#elif defined(MARVEL_JOINT_REMAINING_GATE_BUILD)
#ifdef MARVEL_JOINT_DUMPSTER_GATE_BUILD
            joint_remaining->finished&&joint_remaining->verified==57&&joint_remaining->breakable.count==12&&
                joint_dumpster->dynamic_members==4&&joint_dumpster->dynamic_links==4&&
                joint_dumpster->dumpsters.collisions==3&&
#else
            joint_remaining->finished&&joint_remaining->verified==49&&joint_remaining->breakable.count==8&&
#endif
                joint_remaining->pickup.count==9&&joint_remaining->spawner.count==11&&joint_remaining->animation.count==20&&
                #ifdef MARVEL_JOINT_DUMPSTER_GATE_BUILD
                joint_remaining->eager.factory.character_count==37&&
#else
                joint_remaining->eager.factory.character_count==29&&
#endif
#elif defined(MARVEL_JOINT_BOSS_GATE_BUILD)
#ifdef MARVEL_JOINT_CAMERA_GATE_BUILD
            joint_camera->finished&&joint_camera->controllers_verified==30&&joint_camera->blocks_verified==16&&
                joint_camera->camera.starting_permission_visits==1&&
#ifdef MARVEL_JOINT_CAMERA_HERO_BUILD
                c->joint_hero_attached&&c->hero_initialized==5&&c->hero_posttick_visits==1&&
#ifdef MARVEL_JOINT_CAMERA_DRAW_BUILD
                c->draw.actual_camera.source_camera&&c->draw.actual_camera.raw_presented&&c->draw.actual_camera.black_fader_composited&&
                !c->draw.actual_camera.final_nonblack&&
#endif
#endif
#endif
            joint_boss->finished&&joint_boss->authored_verified==7&&joint_boss->clone_verified==100&&boss_audio.serial==1&&
#elif defined(MARVEL_WAVE17_POSTRESET_GATE_BUILD)
            wave17->finished&&wave17->post_reset_done&&wave17->wave.done&&wave17->cp_verified==3&&
#else
            joint_eager->finished&&
#endif
            c->constructed==expected&&c->initialized==expected&&c->reset==expected&&
#ifdef MARVEL_JOINT_DUMPSTER_GATE_BUILD
            c->dynamic==5;
#else
            c->dynamic==1;
#endif
        marvel_smoke_record[1]=scoped?SMOKE_OK:SMOKE_BAD;
        for(;;)Sleep(250);
    }
#endif
    /* If actual partial class scope cannot legally retire, the candidate
     * visitor's exact TLVL, visual authority, original bytes and resources
     * all must remain live. Stop diagnostic here without any frame/tick;
     * host sees failure marker and captures actual native scanout. */
    if(!ok&&c->pinned_failure){marvel_smoke_record[1]=SMOKE_BAD;for(;;)Sleep(250);}
    return ok;
}
#endif
#ifdef MARVEL_EAGER_ONE_GATE_BUILD
static MarvelStage01EagerOneResourcePreflight *eager_assets;
static MarvelStage01SpawnSequencePreflight eager_spawn;
static MarvelStage01EagerOneRecord eager_record;
static uint64_t eager_serial;
static bool eager_visit(void*owner,const MarvelLevel01VisualPackage*visual,const void*level,size_t extent)
{
    (void)owner;
    volatile uint32_t *w=marvel_smoke_record+EAGER_BASE;
    w[0]=0x45475231u; /* EGR1 */
    const MarvelNativeAttackOwner*attack=marvel_attack_fx_runtime_attack_owner(fx_proof.runtime);
    if(!visual||visual->receipts.profile.header!=level||!attack||!attack->source_generation||
       !basic_shell_proof.accepted||basic_shell_proof.retired!=60||!direct_particle.accepted){
        w[1]=2;return false;
    }
    marvel_stage01_native_resource_retire(&resource_proof);
    w[2]=100;
    eager_assets=calloc(1,sizeof *eager_assets);
    if(!eager_assets||!marvel_stage01_eager_one_resource_preflight(eager_assets,attack->source_generation)){
        w[3]=eager_assets?eager_assets->step:0;w[1]=2;return false;
    }
    w[3]=eager_assets->step;w[2]=101;
    if(!marvel_stage01_spawn_sequence_preflight(&eager_spawn,&catalog,attack->source_generation)){
        w[4]=eager_spawn.step;w[1]=2;return false;
    }
    w[4]=eager_spawn.step;w[5]=eager_spawn.actors;w[6]=eager_spawn.action_refs;
    static MarvelStage01EagerOneInput in;
    in=(MarvelStage01EagerOneInput){.stage=&stage_art,.visual=visual,.actual_level_extent=extent,
      .attack_fx=fx_proof.runtime,.particles=&particle_proof,.animations=&eager_assets->owner,
      .spawn=&eager_spawn,.durable_serial=&eager_serial,.progress=&w[2]
#ifdef MARVEL_EAGER_MULTI_GATE_BUILD
      ,.full_grounded_bug_scope=true
#endif
    };
    bool ok=marvel_stage01_eager_one_preflight(&eager_record,&in);
    const MarvelStage01EagerOneRecord*c=&eager_record;
    w[1]=ok?1u:2u;w[2]=c->step;w[7]=c->actor.step;w[8]=c->actor.source_ordinal;w[9]=c->actor.emitted;
    w[10]=c->actor.constructed;w[11]=c->actor.initialized;w[12]=c->actor.reset;w[13]=c->actor.verified;
    w[14]=c->actor.attack_rows;w[15]=c->actor.sequence_actions;w[16]=c->physical_actor_bytes;w[17]=c->random_draws;
    w[18]=c->source_message_links;w[19]=c->retired; /* not gameplay */
    for(unsigned j=0;j<40;j++)memcpy((void*)(w+20u+j),c->failure+4u*j,4);
    w[60]=c->common_storage_bytes;w[61]=c->link_storage_bytes;
    if(!ok&&c->pinned_failure){marvel_smoke_record[1]=SMOKE_BAD;for(;;)Sleep(250);}
    return ok;
}
#endif
static bool draw_art(const MarvelStage01SourceAdmission *s)
{
    static const uint8_t key[]="Global/RenderPriorities";
    MarvelXboxOwnedFiles files={.compressed_limit=MARVEL_LIMIT};
    const MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&files);
    MarvelCookedBytes priorities={0};
    const bool read=marvel_cooked_open_typed((MarvelCookedBytes){key,sizeof key-1u},&ops,
        path,sizeof path,render_priorities_bytes,sizeof render_priorities_bytes,read_window,sizeof read_window,
        &priorities)==MARVEL_COOKED_CONTENT_OK;
#ifdef MARVEL_PRODUCT_LEVEL_METADATA_GATE_BUILD
#ifdef MARVEL_BASIC_SHELL_GATE_BUILD
    visual_proof.basic_shell=&basic_shell_proof;
    visual_proof.native_resources=&resource_proof;
#endif
#if defined(MARVEL_PLAIN_CLASS_GATE_BUILD)||defined(MARVEL_COMBINED_CLASS_GATE_BUILD)
    const bool audio_catalog=marvel_stage01_audio_catalog_preflight(&audio_catalog_proof,&audio_catalog_serial,
        read_window,sizeof read_window,path,sizeof path,MARVEL_AUDIO_CATALOG_SHA256_HEX);
#endif
#ifdef MARVEL_COMBINED_CLASS_GATE_BUILD
    /* Initialize actual graphics and independently capture static Stage
     * baseline before the retained class callback. Do not overwrite the
     * later actual live class frame. */
    const bool drawn=read&&s->admitted&&marvel_stage01_draw_native_static_art(&art_proof,&stage_art,&catalog,priorities);
    marvel_smoke_record[ART_BASE]=0x41525431u;
    marvel_smoke_record[ART_BASE+1]=drawn?1u:2u;
    marvel_smoke_record[ART_BASE+17]=art_proof.graphics_initialized;
    if(!drawn||!audio_catalog)return false;
    visual_proof.retained_ctx=&combined_classes;
    visual_proof.visit_retained=combined_class_visit;
#endif
#ifdef MARVEL_EAGER_ONE_GATE_BUILD
    const bool drawn=read&&s->admitted&&marvel_stage01_draw_native_static_art(&art_proof,&stage_art,&catalog,priorities);
    marvel_smoke_record[ART_BASE]=0x41525431u;
    marvel_smoke_record[ART_BASE+1]=drawn?1u:2u;
    marvel_smoke_record[ART_BASE+17]=art_proof.graphics_initialized;
    if(!drawn)return false;
    visual_proof.visit_retained=eager_visit;
#endif
    level_metadata=(MarvelStage01LevelMetadataPreflight){
        .source=s,.catalog=&catalog,.stage=&stage_art,
        .attacks=fx_proof.runtime?&fx_proof.runtime->attack:&attack_proof.original,
        .priorities=priorities,
        .attack_source={attack_bytes,attack_proof.decoded_bytes}
#ifdef MARVEL_VISUAL_PACKAGE_GATE_BUILD
        ,.visual=&visual_proof,.visual_serial=&visual_serial,
        .approved_visual_sha=MARVEL_VISUAL_MVIS_SHA256_HEX,.approved_art_sha=MARVEL_VISUAL_MART_SHA256_HEX
#endif
#ifdef MARVEL_DIRECT_PARTICLE_GATE_BUILD
        ,.direct_particle=&direct_particle,.particle_pool=&particle_proof,.particle_serial=&particle_serial
#endif
#ifdef MARVEL_PLAIN_CLASS_GATE_BUILD
        ,.plain_classes=&plain_classes,.actual_audio_catalog=audio_catalog?&audio_catalog_proof.catalog:NULL
#endif
    };
    const bool metadata=read && marvel_stage01_native_level_metadata_preflight(&level_metadata);
    marvel_smoke_record[LEVEL_BASE]=0x4c564c31u; /* LVL1 */
    marvel_smoke_record[LEVEL_BASE+1]=metadata?1u:2u;
    marvel_smoke_record[LEVEL_BASE+2]=level_metadata.step;
    marvel_smoke_record[LEVEL_BASE+3]=level_metadata.bytes;
    marvel_smoke_record[LEVEL_BASE+4]=level_metadata.version;
    marvel_smoke_record[LEVEL_BASE+5]=level_metadata.sections;
    marvel_smoke_record[LEVEL_BASE+6]=level_metadata.matched_stamps;
    marvel_smoke_record[LEVEL_BASE+7]=level_metadata.matched_joins;
    marvel_smoke_record[LEVEL_BASE+8]=level_metadata.matched_settings;
    marvel_smoke_record[LEVEL_BASE+9]=level_metadata.matched_pool_requests;
    marvel_smoke_record[LEVEL_BASE+10]=level_metadata.native_tables;
    marvel_smoke_record[LEVEL_BASE+11]=level_metadata.source_owner_tables;
    marvel_smoke_record[LEVEL_BASE+12]=level_metadata.no_local_tables;
    marvel_smoke_record[LEVEL_BASE+13]=level_metadata.metadata_only?1u:0u;
    for(unsigned i=0;i<8;++i)memcpy((void *)&marvel_smoke_record[LEVEL_BASE+14u+i],level_metadata.level_sha256+4u*i,4u);
#ifdef MARVEL_VISUAL_PACKAGE_GATE_BUILD
    marvel_smoke_record[VISUAL_BASE]=0x56495331u; /* VIS1 */
    marvel_smoke_record[VISUAL_BASE+1]=visual_proof.accepted?1u:2u;
    marvel_smoke_record[VISUAL_BASE+2]=visual_proof.step;
    marvel_smoke_record[VISUAL_BASE+3]=visual_proof.materials;
    marvel_smoke_record[VISUAL_BASE+4]=visual_proof.appends;
    marvel_smoke_record[VISUAL_BASE+5]=visual_proof.joins;
    marvel_smoke_record[VISUAL_BASE+6]=visual_proof.basics;
    marvel_smoke_record[VISUAL_BASE+7]=visual_proof.static_sheets;
#ifdef MARVEL_DIRECT_PARTICLE_GATE_BUILD
    marvel_smoke_record[DIRECT_PARTICLE_BASE]=0x44504631u; /* DPF1 */
    marvel_smoke_record[DIRECT_PARTICLE_BASE+1]=direct_particle.accepted?1u:2u;
    marvel_smoke_record[DIRECT_PARTICLE_BASE+2]=direct_particle.step;
    marvel_smoke_record[DIRECT_PARTICLE_BASE+3]=direct_particle.matched_rows;
    marvel_smoke_record[DIRECT_PARTICLE_BASE+4]=direct_particle.shells;
    marvel_smoke_record[DIRECT_PARTICLE_BASE+5]=direct_particle.identities;
    marvel_smoke_record[DIRECT_PARTICLE_BASE+6]=direct_particle.inited;
    marvel_smoke_record[DIRECT_PARTICLE_BASE+7]=direct_particle.pending_start;
    marvel_smoke_record[DIRECT_PARTICLE_BASE+8]=direct_particle.retired;
    marvel_smoke_record[DIRECT_PARTICLE_BASE+9]=particle_proof.owner?(uint32_t)particle_proof.owner->direct_count:UINT32_MAX;
#ifdef MARVEL_BASIC_SHELL_GATE_BUILD
    marvel_smoke_record[BASIC_SHELL_BASE]=0x42415331u; /* BAS1 */
    marvel_smoke_record[BASIC_SHELL_BASE+1]=basic_shell_proof.accepted?1u:2u;
    marvel_smoke_record[BASIC_SHELL_BASE+2]=basic_shell_proof.step;
    marvel_smoke_record[BASIC_SHELL_BASE+3]=basic_shell_proof.rows;
    marvel_smoke_record[BASIC_SHELL_BASE+4]=basic_shell_proof.material_keys;
    marvel_smoke_record[BASIC_SHELL_BASE+5]=basic_shell_proof.physical_shells;
    marvel_smoke_record[BASIC_SHELL_BASE+6]=basic_shell_proof.identities;
    marvel_smoke_record[BASIC_SHELL_BASE+7]=basic_shell_proof.exact_views;
    marvel_smoke_record[BASIC_SHELL_BASE+8]=basic_shell_proof.retired;
    marvel_smoke_record[BASIC_SHELL_BASE+9]=basic_shell_proof.source_inits;
#ifdef MARVEL_PLAIN_CLASS_GATE_BUILD
    marvel_smoke_record[PLAIN_CLASS_BASE]=0x504c4e31u; /* PLN1 */
    marvel_smoke_record[PLAIN_CLASS_BASE+1]=plain_classes.accepted?1u:2u;
    marvel_smoke_record[PLAIN_CLASS_BASE+2]=plain_classes.step;
    marvel_smoke_record[PLAIN_CLASS_BASE+3]=audio_catalog_proof.accepted?1u:2u;
    marvel_smoke_record[PLAIN_CLASS_BASE+4]=(uint32_t)audio_catalog_proof.catalog.event_count;
    marvel_smoke_record[PLAIN_CLASS_BASE+5]=plain_classes.plain_count;
    marvel_smoke_record[PLAIN_CLASS_BASE+6]=plain_classes.particles;
    marvel_smoke_record[PLAIN_CLASS_BASE+7]=plain_classes.constructed;
    marvel_smoke_record[PLAIN_CLASS_BASE+8]=plain_classes.initialized;
    marvel_smoke_record[PLAIN_CLASS_BASE+9]=plain_classes.reset;
    marvel_smoke_record[PLAIN_CLASS_BASE+10]=plain_classes.identities;
    marvel_smoke_record[PLAIN_CLASS_BASE+11]=plain_classes.spawn_points;
    marvel_smoke_record[PLAIN_CLASS_BASE+12]=plain_classes.curves;
    marvel_smoke_record[PLAIN_CLASS_BASE+13]=plain_classes.nodes;
#endif
#endif
#endif
#endif
#endif
#if !defined(MARVEL_COMBINED_CLASS_GATE_BUILD)&&!defined(MARVEL_EAGER_ONE_GATE_BUILD)
    const bool drawn=read && s->admitted && marvel_stage01_draw_native_static_art(&art_proof,&stage_art,&catalog,priorities);
#endif
    marvel_smoke_record[ART_BASE]=0x41525431u; /* ART1 */
    marvel_smoke_record[ART_BASE+1]=drawn?1u:2u;
    marvel_smoke_record[ART_BASE+2]=(uint32_t)files.bytes_read;
    marvel_smoke_record[ART_BASE+3]=(uint32_t)priorities.size;
    marvel_smoke_record[ART_BASE+4]=art_proof.camera_source_ordinal;
    marvel_smoke_record[ART_BASE+5]=art_proof.route_source_ordinal;
    marvel_smoke_record[ART_BASE+6]=art_proof.source_priority_count;
    marvel_smoke_record[ART_BASE+7]=art_proof.original_static_count;
    marvel_smoke_record[ART_BASE+8]=art_proof.excluded_live_animations;
    marvel_smoke_record[ART_BASE+9]=float_word(art_proof.authored_camera_x);
    marvel_smoke_record[ART_BASE+10]=float_word(art_proof.authored_camera_y);
    marvel_smoke_record[ART_BASE+11]=float_word(art_proof.first_route_x);
    marvel_smoke_record[ART_BASE+12]=float_word(art_proof.first_route_y);
    marvel_smoke_record[ART_BASE+13]=art_proof.seed_frame_nonclear_pixels;
    marvel_smoke_record[ART_BASE+14]=art_proof.seed_frame_checksum;
    marvel_smoke_record[ART_BASE+15]=art_proof.route_frame_nonclear_pixels;
    marvel_smoke_record[ART_BASE+16]=art_proof.route_frame_checksum;
    marvel_smoke_record[ART_BASE+17]=art_proof.graphics_initialized?1u:0u;
    marvel_smoke_record[ART_BASE+18]=art_proof.seed_frame_drawn?1u:0u;
    marvel_smoke_record[ART_BASE+19]=art_proof.route_frame_drawn?1u:0u;
#ifdef MARVEL_PRODUCT_LEVEL_METADATA_GATE_BUILD
    return drawn && metadata;
#else
    return drawn;
#endif
}
#endif
#ifdef MARVEL_HERO_CLASS_GATE_BUILD
/* A separate transparent class diagnostic display of the actual initialized
 * detached native Animator frame. No source active Scene/placement, hero
 * selection, Tick or playback mutation. Failure leaves HRO1 class status
 * independent of this optional native visual observation. */
static bool draw_hero_class_view(MarvelStage01HeroClassProof*p)
{
    MarvelHeroClassDrawView view={0};volatile uint32_t*rec=marvel_smoke_record+HERO_CLASS_BASE;
    if(!art_proof.target||!marvel_stage01_hero_class_proof_draw_view(p,0,&view))return false;
    rec[61]=view.actual_frame;rec[62]=(uint32_t)view.allocation_generation;
    rec[63]=(uint32_t)view.source_palette_row;rec[64]=(uint32_t)view.native_variant;
    rec[67]=view.source_animator_visible;
    const size_t n=strlen(view.actual_animation_name);
    if(n>=64)return false;
    char name[64]={0};memcpy(name,view.actual_animation_name,n);
    for(unsigned i=0;i<16;i++)memcpy((void*)(rec+68u+i),name+4u*i,4);
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW))return false;
    gfxSet3D(false);C2D_TargetClear(art_proof.target,C2D_Color32(0,0,0,255));C2D_SceneBegin(art_proof.target);
    animDrawFrame(view.actual_anim_set,view.native_variant,view.actual_frame,200.f,120.f,.5f,view.source_flipped);
    C3D_FrameEnd(0);u16 w=0,h=0;const uint8_t*b=gfxGetFramebuffer(GFX_TOP,GFX_LEFT,&w,&h);
    if(!b||w!=240||h!=400||gfxGetScreenFormat(GFX_TOP)!=GSP_BGR8_OES)return false;
    uint32_t hash=2166136261u,pixels=0;for(size_t i=0;i<(size_t)w*h;i++){
        const uint8_t*q=b+3*i;if(q[0]||q[1]||q[2])pixels++;
        for(unsigned j=0;j<3;j++){hash^=q[j];hash*=16777619u;}
    }
    rec[65]=pixels;rec[66]=hash;rec[60]=pixels?1u:2u;return pixels!=0;
}
static bool run_hero_class_after_prior_scopes(void)
{
    /* The actual independent 28-set resource proof and all visual/Basic
     * shell/native metadata scopes completed and retired their member views.
     * Release that unrelated diagnostic cache before allocating the only
     * five actual source hero groups. No active actor refers to these views;
     * previous native residency words describe the prior completed scope. */
    if(!resource_proof.admitted||!basic_shell_proof.accepted||basic_shell_proof.retired!=60||!level_metadata.accepted||
       !direct_particle.accepted||particle_proof.owner->direct_count!=0)return false;
    marvel_stage01_native_resource_retire(&resource_proof);
    if(resource_proof.admitted||resource_proof.resident_sheets)return false;
            marvel_smoke_record[HERO_CLASS_BASE]=0x48524f31u; /* HRO1 live pending */
            hero_class=calloc(1,sizeof *hero_class);
            if(hero_class){hero_class->guest_progress=&marvel_smoke_record[HERO_CLASS_BASE+2];
                    hero_class->proof.diagnostic_progress=&marvel_smoke_record[HERO_CLASS_BASE+16];}
            const bool hero=particle_proof.pool_live&&hero_class&&marvel_stage01_hero_class_load_preflight(hero_class,&admission,fx_proof.runtime,particle_proof.owner,MARVEL_HERO_ROOM_MANIFEST_SHA);
            marvel_smoke_record[HERO_CLASS_BASE]=0x48524f31u; /* HRO1 */
            marvel_smoke_record[HERO_CLASS_BASE+1]=hero?1u:2u;
            if(hero_class){
                const MarvelStage01HeroClassProof *h=&hero_class->proof;
                marvel_smoke_record[HERO_CLASS_BASE+2]=hero_class->step;
                marvel_smoke_record[HERO_CLASS_BASE+3]=(uint32_t)hero_class->folder_count;
                marvel_smoke_record[HERO_CLASS_BASE+4]=hero_class->prepared;
                marvel_smoke_record[HERO_CLASS_BASE+5]=(uint32_t)h->phase;
                marvel_smoke_record[HERO_CLASS_BASE+6]=(uint32_t)h->actual_bodies;
                marvel_smoke_record[HERO_CLASS_BASE+7]=(uint32_t)h->actual_initialized;
                marvel_smoke_record[HERO_CLASS_BASE+8]=(uint32_t)h->actual_disposed;
                marvel_smoke_record[HERO_CLASS_BASE+9]=(uint32_t)h->actual_trails;
                marvel_smoke_record[HERO_CLASS_BASE+10]=(uint32_t)h->actual_rings;
                marvel_smoke_record[HERO_CLASS_BASE+11]=(uint32_t)h->actual_rope_components;
                marvel_smoke_record[HERO_CLASS_BASE+12]=(uint32_t)h->actual_menu_init_visits;
                marvel_smoke_record[HERO_CLASS_BASE+13]=(uint32_t)h->actual_character_pool_visits;
                marvel_smoke_record[HERO_CLASS_BASE+14]=0; /* no selected seat */
                marvel_smoke_record[HERO_CLASS_BASE+15]=0; /* no room or movement */
                /* Preserve actual first source failure text without overlaying the native framebuffer. */
                for(unsigned j=0;j<40;j++)memcpy((void*)&marvel_smoke_record[HERO_CLASS_BASE+20u+j],h->failure+4u*j,4);
                if(hero&&!draw_hero_class_view(&hero_class->proof))marvel_smoke_record[HERO_CLASS_BASE+60]=2;
            }
    return hero;
}
#endif
#ifdef MARVEL_SOURCE_AUDIO_GATE_BUILD
static MarvelStage01AudioCatalogPreflight boot_audio_catalog;
static MarvelStage01SourceAudioGuestRecord boot_audio;
static uint64_t boot_audio_serial;
static bool boot_audio_scope;
static bool owns_boot_audio(void*ctx,const MarvelStage01SourceAdmission*s,const MarvelOriginalAudioCatalog*c)
{
    return boot_audio_scope&&ctx==&boot_audio_catalog&&s==&admission&&s->admitted&&
       c==&boot_audio_catalog.catalog&&boot_audio_catalog.accepted&&c->accepted;
}
static bool wait_audio(void*ctx){if(ctx!=&boot_audio_catalog||!boot_audio_scope)return false;Sleep(10);return true;}
static bool source_audio(void)
{
    volatile uint32_t*w=marvel_smoke_record+AUDIO_BASE;w[0]=0x41554431u;
    if(!marvel_stage01_audio_catalog_preflight(&boot_audio_catalog,&boot_audio_serial,
       read_window,sizeof read_window,path,sizeof path,"1902148a2cf93f38573901e2718d0e658a7202774170d9e2dcd287d7f5a8ebc7")){
       w[1]=2;return false;
    }
    w[3]=boot_audio_catalog.catalog.event_count;
    boot_audio_scope=true;
    static MarvelStage01SourceAudioGuestOps ops;
    ops=(MarvelStage01SourceAudioGuestOps){.ctx=&boot_audio_catalog,.owns_exclusive_boot_audio_scope=owns_boot_audio,.wait_actual_guest=wait_audio,.progress=&w[2],.detail_progress=&w[36]};
    bool ok=marvel_stage01_source_audio_guest_preflight(&boot_audio,&admission,&boot_audio_catalog.catalog,&ops,
      "2a26f245b4a8a48f6de9f57ff9e61b20cdd2a58173e0be4c5dac70c002dd4122",
      "993a7ff8c4476137c9f3d3965fed226120dd85105de7ae940c532c86968fe803",1000);
    const MarvelOriginalAudioGuestProbeRecord*p=&boot_audio.playback;
    w[1]=ok?1u:2u;w[2]=boot_audio.step;w[4]=boot_audio.source_qualified;w[5]=p->step;w[6]=p->polls;
    w[7]=p->voices;w[8]=p->finished;w[9]=p->chosen_laugh;w[10]=(uint32_t)p->source_music_frames;w[11]=(uint32_t)p->source_music_wraps;
    for(unsigned i=0;i<4;i++)w[12+i]=(uint32_t)p->source_layer_frames[i];
    w[16]=(uint32_t)p->actual_output_frames;w[17]=(uint32_t)p->actual_audible_frames;w[18]=p->callbacks;w[19]=p->physical_opens;
    w[20]=p->peak_voices;w[21]=p->diagnostic_only;w[22]=p->actual_native_playback;w[23]=p->scalar_only;w[24]=p->retired;
    w[32]=p->music_stage;w[33]=p->pcm_stage;w[34]=p->layer_stage;w[35]=p->layer_pcm_stage;
    if(p->retired||p->step<2)boot_audio_scope=false;
    return ok;
}
#endif
int main(void)
{
#ifdef MARVEL_STATIC_ART_DRAW_GATE_BUILD
    bool art_ready=false,all_prereqs=false;
#endif
    MarvelXboxOwnedFiles owner={.compressed_limit=MARVEL_LIMIT};
    const MarvelStage01SourceStorage storage={
        .payload={BUFFER(engine_bytes),BUFFER(menu_bytes),BUFFER(game_bytes),
                  BUFFER(stage_bytes),BUFFER(scene_bytes),BUFFER(playfield_bytes)},
        .staging=BUFFER(read_window),.path=path,.path_capacity=sizeof path,.catalog=&catalog,
        .height_rows=height_rows,.height_capacity=COUNT(height_rows)
    };
    marvel_smoke_record[0]=SMOKE_TAG;
    marvel_smoke_record[1]=SMOKE_BOOT;
    marvel_smoke_record[14]=UINT32_MAX;
    XVideoSetMode(640,480,32,REFRESH_DEFAULT);
    debugPrint("Marvel copied TMNT: booted\n");
    const MarvelStage01SourceStatus status=marvel_stage01_source_admit(&owner,&storage,&admission);
    record(&admission,status);
    static const char *const labels[]={"Engine","Menu","Game","StageData","Scene","Playfield"};
    for (size_t i=0;i<MARVEL_SOURCE_VISIT_COUNT;++i) {
        const MarvelStage01SourceVisit *v=admission.visits+i;
        if (v->attempted)
            debugPrint("%s %u/%u B, typed %s\n",labels[i],(unsigned)v->compressed_bytes,
                       (unsigned)v->decoded.size,v->typed?"yes":"no");
    }
    if (status==MARVEL_SOURCE_ADMITTED && admission.admitted) {
        debugPrint("MARVEL STAGE01 ORIGINAL SOURCE ADMITTED\n%u typed objects / %u fields / %u groups\n%u playfield layers / %u source height cells\n",
            (unsigned)admission.typed_objects,(unsigned)admission.typed_fields,
            (unsigned)admission.typed_groups,(unsigned)admission.playfield.accepted_layers,
            (unsigned)admission.original.height_count);
#ifdef MARVEL_PRODUCT_GATE_BUILD
        const MarvelNativeTerrainStatus native=marvel_stage01_product_terrain_preflight(
            &admission,&catalog,(uint8_t *)native_terrain_scratch,sizeof native_terrain_scratch,&terrain_proof);
        record_terrain(&terrain_proof);
        if (native==MARVEL_NATIVE_TERRAIN_COMPLETE) {
            debugPrint("NATIVE TERRAIN PREPARED: %u bytes\n%u original/native floor points compared\nPlayer0Spawn source floor %d flags %u\n",
                (unsigned)terrain_proof.packed_bytes,(unsigned)terrain_proof.compared_points,
                (int)terrain_proof.marker_height,(unsigned)terrain_proof.marker_flags);
#ifdef MARVEL_RESOURCE_GATE_BUILD
            #ifdef MARVEL_ROOM_RESOURCE_GATE_BUILD
            const bool has_catalog=record_stage_catalog(&admission);
            debugPrint("StageData retained catalog: %s (not live selected)\n",has_catalog?"yes":"no");
            #ifdef MARVEL_ATTACK_GATE_BUILD
            const bool attacks=has_catalog && marvel_stage01_attack_preflight(&attack_proof,&admission,
                attack_bytes,sizeof attack_bytes,read_window,sizeof read_window,path,sizeof path);
            marvel_smoke_record[ATTACK_BASE]=0x41544b31u; /* ATK1 */
            marvel_smoke_record[ATTACK_BASE+1]=attacks?1u:2u;
            marvel_smoke_record[ATTACK_BASE+2]=(uint32_t)attack_proof.compressed_bytes;
            marvel_smoke_record[ATTACK_BASE+3]=(uint32_t)attack_proof.decoded_bytes;
            marvel_smoke_record[ATTACK_BASE+4]=(uint32_t)attack_proof.original.bytes;
            marvel_smoke_record[ATTACK_BASE+5]=(uint32_t)attack_proof.exact_lineage_rows;
            for(unsigned i=0;i<5;++i) marvel_smoke_record[ATTACK_BASE+6u+i]=attack_proof.classes[i];
            marvel_smoke_record[ATTACK_BASE+11]=(uint32_t)attack_proof.blank_names;
            marvel_smoke_record[ATTACK_BASE+12]=attack_proof.mounted?1u:0u;
            marvel_smoke_record[ATTACK_BASE+13]=attack_proof.source_init_live?1u:0u;
            debugPrint("ATTACK SOURCE MOUNT: %u/%u rows (Init not live)\n",
                (unsigned)attack_proof.exact_lineage_rows,(unsigned)attack_proof.original.catalog.count);
            #ifdef MARVEL_STAGE_ART_GATE_BUILD
            const bool stage_ok=attacks && marvel_stage01_native_stage_preflight(&stage_art,&admission);
            marvel_smoke_record[STAGE_BASE]=0x53544731u; /* STG1 */
            marvel_smoke_record[STAGE_BASE+1]=stage_ok?1u:2u;
            marvel_smoke_record[STAGE_BASE+2]=(uint32_t)stage_art.admitted_bytes;
            marvel_smoke_record[STAGE_BASE+3]=(uint32_t)stage_art.adopted_bytes;
            marvel_smoke_record[STAGE_BASE+4]=stage_art.static_sheets;
            marvel_smoke_record[STAGE_BASE+5]=stage_art.static_texture_bytes;
            marvel_smoke_record[STAGE_BASE+6]=stage_art.anim_sets;
            marvel_smoke_record[STAGE_BASE+7]=stage_art.anims;
            marvel_smoke_record[STAGE_BASE+8]=stage_art.sprites;
            marvel_smoke_record[STAGE_BASE+9]=stage_art.objects;
            marvel_smoke_record[STAGE_BASE+10]=stage_art.priorities;
            marvel_smoke_record[STAGE_BASE+11]=stage_art.path_count;
            marvel_smoke_record[STAGE_BASE+12]=0; /* not native room mount */
            debugPrint("NATIVE STAGE DATA/STATIC SHEETS: %u bytes / %u sheets\n",
                (unsigned)stage_art.adopted_bytes,stage_art.static_sheets);
            const bool loaded=stage_ok && marvel_stage01_native_resource_preflight(&resource_proof);
#else
            const bool loaded=attacks && marvel_stage01_native_resource_preflight(&resource_proof);
#endif
#else
            const bool loaded=has_catalog && marvel_stage01_native_resource_preflight(&resource_proof);
#endif
#else
            const bool loaded=marvel_stage01_native_resource_preflight(&resource_proof);
#endif
            record_resources(&resource_proof,true);
#ifdef MARVEL_FX_INIT_GATE_BUILD
            const bool fx=attacks && marvel_stage01_fx_init_preflight(&fx_proof,&attack_proof,&admission,
                &fx_source_serial,read_window,sizeof read_window,path,sizeof path);
            marvel_smoke_record[FX_BASE]=0x46584931u; /* FXI1 */
            marvel_smoke_record[FX_BASE+1]=fx?1u:2u;
            marvel_smoke_record[FX_BASE+2]=fx_proof.step;
            marvel_smoke_record[FX_BASE+3]=fx_proof.loaded_resources;
            marvel_smoke_record[FX_BASE+4]=fx_proof.registered_pools;
            marvel_smoke_record[FX_BASE+5]=fx_proof.add_visits;
            marvel_smoke_record[FX_BASE+6]=fx_proof.detached_bodies;
            marvel_smoke_record[FX_BASE+7]=fx_proof.init_live?1u:0u;
            marvel_smoke_record[FX_BASE+8]=(uint32_t)fx_proof.source_generation;
            marvel_smoke_record[FX_BASE+9]=0; /* no FX playback or Scene attachment */
#ifdef MARVEL_CHARACTER_FX_GATE_BUILD
            marvel_smoke_record[CHAR_FX_BASE]=0x43465831u; /* CFX1 */
            marvel_smoke_record[CHAR_FX_BASE+1]=fx_proof.character_pool_live?1u:2u;
            marvel_smoke_record[CHAR_FX_BASE+2]=fx_proof.character_step;
            marvel_smoke_record[CHAR_FX_BASE+3]=fx_proof.character_registered;
            marvel_smoke_record[CHAR_FX_BASE+4]=fx_proof.character_bodies;
            marvel_smoke_record[CHAR_FX_BASE+5]=fx_proof.character_add_visits;
            marvel_smoke_record[CHAR_FX_BASE+6]=fx_proof.add_visits;
            marvel_smoke_record[CHAR_FX_BASE+7]=0; /* no Character/Player Init, no FX playback */
#endif
#ifdef MARVEL_PARTICLE_POOL_GATE_BUILD
#ifdef MARVEL_DIRECT_PARTICLE_GATE_BUILD
            particle_proof.scene_authority=&direct_particle;
            particle_proof.owns_scene_source=marvel_stage01_direct_particle_owns;
#endif
            const bool particles=fx && marvel_stage01_particle_pool_preflight(&particle_proof,&admission,
                &particle_serial,read_window,sizeof read_window,path,sizeof path);
            marvel_smoke_record[PARTICLE_BASE]=0x50465831u; /* PFX1 */
            marvel_smoke_record[PARTICLE_BASE+1]=particles?1u:2u;
            marvel_smoke_record[PARTICLE_BASE+2]=particle_proof.step;
            marvel_smoke_record[PARTICLE_BASE+3]=particle_proof.decoded_projects;
            marvel_smoke_record[PARTICLE_BASE+4]=particle_proof.loaded_animators;
            marvel_smoke_record[PARTICLE_BASE+5]=particle_proof.bound_projects;
            marvel_smoke_record[PARTICLE_BASE+6]=particle_proof.typed_fields;
            marvel_smoke_record[PARTICLE_BASE+7]=particle_proof.patterns;
            marvel_smoke_record[PARTICLE_BASE+8]=particle_proof.bound_pattern_resources;
            marvel_smoke_record[PARTICLE_BASE+9]=particle_proof.detached_bodies;
            marvel_smoke_record[PARTICLE_BASE+10]=particle_proof.pending_start;
            marvel_smoke_record[PARTICLE_BASE+11]=particle_proof.add_visits;
            marvel_smoke_record[PARTICLE_BASE+12]=particle_proof.pool_live?1u:0u;
            marvel_smoke_record[PARTICLE_BASE+13]=0; /* no emitted particles/direct Scene actor */
#endif
            debugPrint("ORIGINAL GLOBAL FX INIT: %u pools / %u bodies / %u AddPool calls\n",
                fx_proof.registered_pools,fx_proof.detached_bodies,fx_proof.add_visits);
#endif
            if (loaded) {
                debugPrint("NATIVE RESOURCES RESIDENT: %u sets / %u sheets\n",
                    resource_proof.loaded_sets,resource_proof.resident_sheets);
#ifdef MARVEL_STATIC_ART_DRAW_GATE_BUILD
                art_ready=stage_ok;
                all_prereqs=loaded
#ifdef MARVEL_FX_INIT_GATE_BUILD
                    && fx
#endif
#ifdef MARVEL_PARTICLE_POOL_GATE_BUILD
                    && particles
#endif
                    ;
#elif defined(MARVEL_FX_INIT_GATE_BUILD)
                marvel_smoke_record[1]=fx?SMOKE_OK:SMOKE_BAD;
#else
                marvel_smoke_record[1]=SMOKE_OK;
#endif
            } else {
                debugPrint("NATIVE RESOURCE PREFLIGHT FAILED: %u\n",resource_proof.failed_set);
                marvel_smoke_record[1]=SMOKE_BAD;
            }
            debugPrint("Handlers and actors NOT attempted.\n");
#else
            marvel_smoke_record[1]=SMOKE_OK;
#endif
        } else {
#ifdef MARVEL_RESOURCE_GATE_BUILD
            record_resources(&resource_proof,false);
#endif
            debugPrint("NATIVE TERRAIN PREFLIGHT FAILED: %u\n",(unsigned)native);
            marvel_smoke_record[1]=SMOKE_BAD;
        }
        debugPrint("Paired Level/Stage and providers required.\nNative mount NOT attempted\n");
#else
#ifdef MARVEL_SOURCE_AUDIO_GATE_BUILD
        marvel_smoke_record[1]=source_audio()?SMOKE_OK:SMOKE_BAD;
#else
        marvel_smoke_record[1]=SMOKE_OK;
#endif
        debugPrint("Native mount NOT attempted\n");
#endif
    } else {
#ifdef MARVEL_PRODUCT_GATE_BUILD
        terrain_proof.marker_ordinal=SIZE_MAX;
        record_terrain(&terrain_proof);
#ifdef MARVEL_RESOURCE_GATE_BUILD
        record_resources(&resource_proof,false);
#endif
#endif
        marvel_smoke_record[1]=SMOKE_BAD;
        debugPrint("SOURCE NOT ADMITTED: step %u / status %u\n",
            (unsigned)admission.step,(unsigned)status);
    }
#ifdef MARVEL_STATIC_ART_DRAW_GATE_BUILD
    /* Finish all diagnostic text before real GPU/scanout art frame. */
    if(art_ready) {
        const bool art=draw_art(&admission);
#ifdef MARVEL_HERO_CLASS_GATE_BUILD
        const bool hero=art&&all_prereqs&&run_hero_class_after_prior_scopes();
        marvel_smoke_record[1]=(art&&all_prereqs&&hero)?SMOKE_OK:SMOKE_BAD;
#else
        marvel_smoke_record[1]=(art&&all_prereqs)?SMOKE_OK:SMOKE_BAD;
#endif
    } else marvel_smoke_record[1]=SMOKE_BAD;
#endif
    for (;;) Sleep(250);
}
