#ifndef MARVEL_COOKED_ATTACK_LIST_H
#define MARVEL_COOKED_ATTACK_LIST_H
#include "cooked_scene_read.h"

typedef enum MarvelCookedAttackClass {
    MARVEL_ATTACK_PLAIN, MARVEL_ATTACK_MELEE, MARVEL_ATTACK_ENEMY,
    MARVEL_ATTACK_PLAYER, MARVEL_ATTACK_PROJECTILE
} MarvelCookedAttackClass;
typedef enum MarvelCookedAttackGroupIndex {
    MARVEL_ATTACK_AERIAL, MARVEL_ATTACK_AERIAL_ALT, MARVEL_ATTACK_MOVING,
    MARVEL_ATTACK_MOVING_ALT, MARVEL_ATTACK_NORMAL, MARVEL_ATTACK_NORMAL_ALT,
    MARVEL_ATTACK_GROUP_COUNT
} MarvelCookedAttackGroupIndex;
typedef struct MarvelCookedAttackGroup {
    MarvelCookedBytes loop,recovery,start;
    float loop_seconds;
    int32_t repeat_count,loop_setting;
} MarvelCookedAttackGroup;
typedef struct MarvelCookedAttackReference {
    MarvelCookedGuid indexed,id;
} MarvelCookedAttackReference;
typedef struct MarvelCookedProjectileStep {
    float direction[3],offset[3];
    MarvelCookedGuid indexed,id,derived_id;
    int32_t range_adjustment;
} MarvelCookedProjectileStep;
typedef struct MarvelCookedAttackRow {
    MarvelCookedAttackClass kind;
    MarvelCookedGuid id;
    MarvelCookedBytes name;
    int32_t attacker_effect,damage_properties,energy_drain,hit_direction,multi_hit_count,reaction;
    float attacker_hspeed_on_hit,attacker_vimpulse_on_hit;
    float shake_seconds,shake_xy[2],cosmic_hold_seconds;
    float damage,damage_player,depth[2],multi_hit_delay;
    MarvelCookedBytes damage_type_indexed,damage_type,knockdown_type_indexed,knockdown_type;
    bool grab_detection,multi_hit_boss_only,multi_hit_infinite;

    /* Present for the three typed melee classes. */
    MarvelCookedAttackGroup group[MARVEL_ATTACK_GROUP_COUNT];
    float vertical_gravity_factor,vertical_antic_speed; /* AttackerVerticalSpeedZ: shared by enabled antic and delivery. */
    bool enable_vertical_antic,enable_vertical_delivery,reach_adds_projectile,reach_override_enabled;
    int32_t reach_rect[4];
    bool bypass_ground_for_displacement,stop_displacement_on_impact,displace_while_stationary;
    bool hard_stop_on_start,keep_antic_speed,keep_speed_if_combo;
    float homing_length,homing_radius,horizontal_impulse[2],vertical_impulse[2];
    MarvelCookedBytes projectile_steps; /* exact bounded element payload, no count prefix */
    size_t projectile_count;

    union {
        struct { bool can_initiate_grab,retarget,face; float minimum_grab_seconds; } enemy;
        struct { int32_t ammo,energy; bool cancelable,jump_cancelable; float vacuum_force,vacuum_radius; } player;
        struct {
            float acceleration[3],gravity_factor,max_speed[3],speed[3];
            bool apply_game_gravity,can_friendly_fire,can_hurt_owner,direction_from_max_speed,reuse_damage_id;
            MarvelCookedBytes path;
            int32_t pool_size,reach;
        } projectile;
    } tail;
} MarvelCookedAttackRow;

typedef struct MarvelCookedAttackLookup {
    MarvelCookedGuid id;
    MarvelCookedAttackClass required_class;
} MarvelCookedAttackLookup;

/* Parses the entire cooked table in declared row order. Five content classes
 * and the owned typed projectile step reference are consumed field-by-field.
 * No search/prefix heuristics and no owned IDs embedded in the executable.
 * The same buffers must not alias. On false discard all output, including
 * otherwise resolved rows written before a malformed/unsupported later row. */
bool marvel_cooked_attack_list_find(MarvelCookedBytes,const MarvelCookedAttackLookup *,
                                   size_t count,MarvelCookedAttackRow *);
bool marvel_cooked_attack_list_validate(MarvelCookedBytes);
typedef struct MarvelCookedAttackOccurrence {
    size_t source_ordinal;
    MarvelCookedAttackRow row; /* borrows the immutable cooked catalog */
} MarvelCookedAttackOccurrence;

typedef struct MarvelCookedAttackCatalog {
    MarvelCookedBytes source;
    const MarvelCookedAttackOccurrence *occurrences;
    size_t count;
} MarvelCookedAttackCatalog;

/* Export preparation: reuse the actual typed parser, without name-keying.
 * Preserve every serialized occurrence (including duplicate names and IDs).
 * Caller storage must not alias bytes or out. It and source bytes stay
 * immutable and live while the accepted view is used. Failure publishes
 * no view and clears only rows written by this call. This is not TATK. */
bool marvel_cooked_attack_catalog_read(MarvelCookedBytes,
    MarvelCookedAttackOccurrence *storage,size_t capacity,MarvelCookedAttackCatalog *out);

typedef enum MarvelCookedAttackOccurrenceResult {
    MARVEL_ATTACK_OCCURRENCE_FOUND,
    MARVEL_ATTACK_OCCURRENCE_EMPTY,
    MARVEL_ATTACK_OCCURRENCE_MISSING,
    MARVEL_ATTACK_OCCURRENCE_UNAVAILABLE
} MarvelCookedAttackOccurrenceResult;

/* The first GUID match wins before any caller-side class check. Never use
 * a later row to fix a class mismatch. Empty ID does not read the table;
 * other lookups publish only after a supported full parse reaches exact EOF.
 * Except on FOUND, out is unchanged. It must not alias the input bytes.
 * This is an authored occurrence, not a native emitted ordinal. */
MarvelCookedAttackOccurrenceResult marvel_cooked_attack_list_first_guid(
    MarvelCookedBytes,MarvelCookedGuid final_id,MarvelCookedAttackOccurrence *);

typedef enum MarvelCookedPlayerAttackCostResult {
    MARVEL_PLAYER_ATTACK_COST_FOUND,
    MARVEL_PLAYER_ATTACK_COST_EMPTY,
    MARVEL_PLAYER_ATTACK_COST_MISSING,
    MARVEL_PLAYER_ATTACK_COST_WRONG_CLASS,
    MARVEL_PLAYER_ATTACK_COST_UNAVAILABLE
} MarvelCookedPlayerAttackCostResult;

typedef struct MarvelCookedPlayerAttackCost {
    size_t source_ordinal;
    int32_t energy;
} MarvelCookedPlayerAttackCost;

/* Source-side only: use the fixed hero's already decoded final AttackID.
 * The first GUID occurrence must be a Player attack; zero and negative
 * authored costs are data. Only FOUND writes out. The returned ordinal
 * is not a native attack index and does not authorize charging a body. */
MarvelCookedPlayerAttackCostResult marvel_cooked_player_attack_cost(
    MarvelCookedBytes,MarvelCookedGuid final_id,MarvelCookedPlayerAttackCost *);

/* Read one exact plain tagged AttackID at an already validated property
 * cursor. The second GUID is final; an empty final GUID is a valid decoded
 * value, not a resolved attack. Other tags fail without moving the cursor
 * or modifying out. Cursor and out must not alias. */
bool marvel_cooked_plain_attack_id(MarvelCookedReader *,MarvelCookedAttackReference *);

/* Parse exactly the next typed CharacterAttackInfo at a validated actor
 * reader position; supplied source ID (not the debug name) does the lookup. */
bool marvel_cooked_character_attack_ref(MarvelCookedReader *,MarvelCookedAttackReference *);
/* Read one typed projectile child; use a cursor bounded to row.projectile_steps. */
bool marvel_cooked_attack_projectile_step(MarvelCookedReader *,MarvelCookedProjectileStep *);
#endif
