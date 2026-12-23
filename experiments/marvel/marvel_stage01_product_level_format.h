#ifndef MARVEL_STAGE01_PRODUCT_LEVEL_FORMAT_H
#define MARVEL_STAGE01_PRODUCT_LEVEL_FORMAT_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "level_format.h"

/* Explicit product-only TLVL dialect. Never accepted by stock TLVL16.
 * Header/table ABI remains native. No LvlSettings at settingsOffset=0;
 * stringsOffset selects this required trailer rather than stock strings.
 * Source-owned original settings are separate retained original assets. */
#ifndef LVL_VERSION_MARVEL
#define LVL_VERSION_MARVEL 0x4D000011u
#endif
#define MARVEL_PRODUCT_TRAILER_MAGIC 0x36564D4Du /* MMV6 */
#define MARVEL_PRODUCT_TRAILER_VERSION 1u
#define MARVEL_SETTING_ENGINE_FIELD 0x80000000u
#define MARVEL_SOURCE_COUNT_EXTERNAL UINT32_MAX
typedef enum MarvelProductSectionMode {
    MARVEL_SECTION_NATIVE=1, /* exact local original metadata table */
    MARVEL_SECTION_SOURCE_OWNER=2, /* actual original external/typed owner, no stock representation */
    MARVEL_SECTION_NO_LOCAL_ROWS=3 /* no direct original placed source row for this table */
} MarvelProductSectionMode;

typedef enum MarvelProductAuthority {
    MARVEL_AUTH_PLACED=1, MARVEL_AUTH_GLOBAL_GAME, MARVEL_AUTH_GLOBAL_ATTACK,
    MARVEL_AUTH_CHARACTER_MANAGER, MARVEL_AUTH_GAME_OBJECT_POOL,
    MARVEL_AUTH_ENEMY, MARVEL_AUTH_BREAKABLE, MARVEL_AUTH_PICKUP, MARVEL_AUTH_ANIMATED_SPAWNER,
    MARVEL_AUTH_PARTICLE_PROJECT, MARVEL_AUTH_STAGE_ART, MARVEL_AUTH_SOURCE_ROOM,
    MARVEL_AUTH_SOURCE_TRIGGER, MARVEL_AUTH_SOURCE_CHARACTER_EQUIPMENT,
    MARVEL_AUTH_STAGE_LIST
} MarvelProductAuthority;
typedef enum MarvelProductTable {
    MARVEL_TABLE_ATTACKS, MARVEL_TABLE_OBJECTS, MARVEL_TABLE_ENEMIES, MARVEL_TABLE_CAMBLOCKS,
    MARVEL_TABLE_WAVES, MARVEL_TABLE_ENDS, MARVEL_TABLE_GROUPS,MARVEL_TABLE_MEMBERS,
    MARVEL_TABLE_SETTINGS,MARVEL_TABLE_PLAYERS,MARVEL_TABLE_POOLS,MARVEL_TABLE_SPAWNERS,
    MARVEL_TABLE_EQUIP,MARVEL_TABLE_PROJECTILES,MARVEL_TABLE_BREAKABLES,MARVEL_TABLE_TRIGGERS,
    MARVEL_TABLE_FX,MARVEL_TABLE_PARTICLE_FX,MARVEL_TABLE_PARTICLE_PROJECTS,MARVEL_TABLE_EMITTER_INSTANCES,
    MARVEL_TABLE_EMITTER_PATTERNS,MARVEL_TABLE_PARTICLE_INSTANCES,MARVEL_TABLE_PARTICLE_PATTERNS,
    MARVEL_TABLE_BASICS,MARVEL_TABLE_CUTSCENES,MARVEL_TABLE_CASTS,MARVEL_TABLE_ACTIONS,
    MARVEL_TABLE_CONTROLLERS,MARVEL_TABLE_BOSSES,MARVEL_TABLE_PICKUPS,MARVEL_TABLE_VOS,
    MARVEL_TABLE_COORDINATORS,MARVEL_TABLE_HAZARDS,MARVEL_TABLE_AUTOSCROLL,MARVEL_TABLE_SEQUENCERS,
    MARVEL_TABLE_ARRANGEMENTS,MARVEL_TABLE_VEHICLE_SPAWNERS,MARVEL_TABLE_STATIC_HAZARDS,
    MARVEL_TABLE_ROOMS,MARVEL_TABLE_EXITS,MARVEL_TABLE_EXOTICS,MARVEL_TABLE_TEXTURES,
    MARVEL_TABLE_HOWTOPLAY,MARVEL_TABLE_SURVIVAL_PORTALS,MARVEL_TABLE_SURVIVAL,
    MARVEL_TABLE_COUNT
} MarvelProductTable;
typedef enum MarvelProductSourceKind {
    MARVEL_PRODUCT_SOURCE_ENGINE_SETTINGS=1,MARVEL_PRODUCT_SOURCE_GAME_SETTINGS,MARVEL_PRODUCT_SOURCE_STAGE_DATA,
    MARVEL_PRODUCT_SOURCE_SCENE,MARVEL_PRODUCT_SOURCE_PLAYFIELD,MARVEL_PRODUCT_SOURCE_PRIORITIES,MARVEL_PRODUCT_SOURCE_ATTACK_LIST,
    MARVEL_PRODUCT_SOURCE_NATIVE_STAGE,MARVEL_PRODUCT_SOURCE_COUNT=8
} MarvelProductSourceKind;
typedef struct MarvelProductSourceStamp {
    uint32_t kind,byte_extent;
    uint8_t sha256[32];
} MarvelProductSourceStamp;
_Static_assert(sizeof(MarvelProductSourceStamp)==40,"source stamp ABI");
typedef struct MarvelProductSectionDisposition {
    uint32_t table,mode,authority,native_offset,native_count,source_count;
} MarvelProductSectionDisposition;
_Static_assert(sizeof(MarvelProductSectionDisposition)==24,"section ABI");
typedef struct MarvelProductActorJoin {
    uint32_t source_ordinal,emitted_index,native_kind,packed_kind;
    int32_t packed_data;
    uint32_t field_count,source_type;
    uint8_t guid[16];
} MarvelProductActorJoin;
_Static_assert(sizeof(MarvelProductActorJoin)==44,"actor join ABI");
/* Exact original same-named representable globals only; records are
 * explicit native member byte offsets/size and original typed visitor
 * ordinal. No value for any unsupported/absent legacy member. */
typedef struct MarvelProductSharedSetting {
    uint32_t native_offset,byte_count,source_field,typed_kind;
    uint8_t value[16];
} MarvelProductSharedSetting;
_Static_assert(sizeof(MarvelProductSharedSetting)==32,"setting entry ABI");
typedef struct MarvelProductAttackPoolRequest {
    uint32_t attack_ordinal,damage_ordinal,request_kind;
    int32_t size;
    uint32_t persistent;
    char source_key[96];
} MarvelProductAttackPoolRequest;
_Static_assert(sizeof(MarvelProductAttackPoolRequest)==116,"attack pool request ABI");
typedef struct MarvelProductTrailer {
    uint32_t magic,version,extent;
    uint32_t section_count,source_count,join_count,setting_count;
    uint32_t sections_offset,sources_offset,joins_offset,settings_offset;
    uint32_t stage_ordinal,raw_room_ordinal,original_row_count,original_group_count;
    uint32_t metadata_only; /* 1: source data authority only, not runtime admission */
    uint32_t attack_pool_count,attack_pools_offset,unique_attack_pool_keys,reserved;
} MarvelProductTrailer;
_Static_assert(sizeof(MarvelProductTrailer)==80,"trailer ABI");
typedef struct MarvelProductLevelView {
    const LvlHeader *header;
    const MarvelProductTrailer *trailer;
    const MarvelProductSectionDisposition *sections;
    const MarvelProductSourceStamp *sources;
    const MarvelProductActorJoin *joins;
    const MarvelProductSharedSetting *settings;
    const MarvelProductAttackPoolRequest *attack_pools;
} MarvelProductLevelView;
/* Bounded native structural parse of exact distinct TLVL dialect. Does
 * NOT qualify actual original source stamps, assets or runtime providers. */
bool marvel_product_level_profile_parse(const void *,size_t,MarvelProductLevelView *);
void marvel_product_sha256(const void *,size_t,uint8_t out[32]);
bool marvel_product_level_match_source_stamp(const MarvelProductLevelView *,MarvelProductSourceKind,
                                             const void *,size_t);
#endif
