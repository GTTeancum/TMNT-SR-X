#ifndef MARVEL_COOKED_STAGE01_ROLES_H
#define MARVEL_COOKED_STAGE01_ROLES_H

#include "cooked_scene_read.h"

typedef enum MarvelCookedStageType {
    MARVEL_COOKED_STAGE_UNSUPPORTED, MARVEL_COOKED_STAGE_ENEMY,
    MARVEL_COOKED_STAGE_CUTSCENE_PLAYER, MARVEL_COOKED_STAGE_CAMERA_BLOCK,
    MARVEL_COOKED_STAGE_BEATEMUP_CAMERA, MARVEL_COOKED_STAGE_WAYPOINTS,
    MARVEL_COOKED_STAGE_CUTSCENE_NODE, MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT,
    MARVEL_COOKED_STAGE_ROOM_ENTRANCE,
    MARVEL_COOKED_STAGE_BASIC_ANIMATED, MARVEL_COOKED_STAGE_BASIC_SHADOW,
    MARVEL_COOKED_STAGE_CURVE, MARVEL_COOKED_STAGE_BREAKABLE,
    MARVEL_COOKED_STAGE_ENEMY_RUSHER, MARVEL_COOKED_STAGE_TROOPER_SHIELD,
    MARVEL_COOKED_STAGE_HEALTH_PICKUP, MARVEL_COOKED_STAGE_ENERGY_PICKUP,
    MARVEL_COOKED_STAGE_CUBE_PICKUP, MARVEL_COOKED_STAGE_CUBE_BREAKABLE,
    MARVEL_COOKED_STAGE_SOUND_TRIGGER, MARVEL_COOKED_STAGE_ANIMATED_SPAWNER,
    MARVEL_COOKED_STAGE_PARTICLE_FX, MARVEL_COOKED_STAGE_BEETLE, MARVEL_COOKED_STAGE_ROOM_EXIT
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    ,MARVEL_COOKED_STAGE_BREAKABLE_SPAWNER
    ,MARVEL_COOKED_STAGE_ENEMY_GRABBER
#endif
} MarvelCookedStageType;

typedef enum MarvelCookedRoleValueKind {
    MARVEL_ROLE_BOOL, MARVEL_ROLE_I32, MARVEL_ROLE_F32, MARVEL_ROLE_RGBA,
    MARVEL_ROLE_STRING, MARVEL_ROLE_GUID, MARVEL_ROLE_LIST_COUNT,
    MARVEL_ROLE_NESTED_OBJECT
} MarvelCookedRoleValueKind;

typedef struct MarvelCookedRoleField {
    const char *owner, *name;
    /* Path is outermost first; names and indices identify actual source list
     * instances, e.g. MeleeAttacks[2].AttackList[0]. Ordinary fields depth=0. */
    const char *list[2];
    size_t index[2], depth, width;
    MarvelCookedRoleValueKind kind;
    /* Typed ID wrapper tag, if any. This disambiguates AnimationID/SoundID,
     * AttackID, Derived<MeleeAttackStats>, SpawnSequenceID, etc. */
    MarvelCookedBytes wire_type;
    union {
        bool flag;
        int32_t intv[4];
        float floatv[3];
        uint8_t rgba[4];
        size_t count;
        MarvelCookedBytes text[2];
        MarvelCookedGuid guid[3];
    } value;
} MarvelCookedRoleField;

typedef bool (*MarvelCookedRoleFieldFn)(void *, const MarvelCookedRoleField *);

MarvelCookedStageType marvel_cooked_stage01_role_type(MarvelCookedBytes reader_name);

/* Bounded typed object payload after root cooked scene's common GObject2d
 * prefix. Calls visitor in serialized order; no field is blindly skipped.
 * On failure keep old cursor, discard any staged sink updates. On success
 * tail cursor reaches its exact row end. The caller still owns construction,
 * asset resolution and complete-object publication/registry identity. */
bool marvel_cooked_stage01_role_read(MarvelCookedReader *, MarvelCookedStageType,
                                     MarvelCookedRoleFieldFn, void *);

/* Actual loose FallenHero source: exact complete GObject2d, AnimatedGameObject,
 * Actor2d and concrete Int32 ShaderPaletteIndex, committed at exact EOF.
 * No native allocation/Init/Reset or source pool readiness implied. */
bool marvel_cooked_fallen_hero_template_read(MarvelCookedBytes,MarvelCookedObjectPrefix *,
    MarvelCookedRoleFieldFn,void *);

/* Decode only the inline shared Player prefix of a concrete hero payload.
 * Enter after the authenticated outer type and GObject2d prefix. There is
 * no nested Character or Player tag here. On failure leave the cursor
 * unchanged and discard staged visitor output. On success the cursor is
 * at the concrete subtype suffix, not necessarily EOF. The caller must
 * verify the complete typed object before publishing any visitor output. */
bool marvel_cooked_player_base_read(MarvelCookedReader *,
                                    MarvelCookedRoleFieldFn, void *);

/* Read the complete direct CosmicGhostRider cooked object. The enclosing
 * asset must have already been decompressed and selected by its real owner.
 * No GameObjectData wrapper or trailing template key is accepted. Prefix
 * is written only after exact EOF. Discard staged visitor events on failure. */
bool marvel_cooked_cosmic_ghost_rider_template_read(MarvelCookedBytes,
                                                    MarvelCookedObjectPrefix *,
                                                    MarvelCookedRoleFieldFn, void *);

/* Complete exact concrete Nova / Spiderman loose object readers.
 * Only these two authenticated outer types are accepted. Visitor events
 * include the inherited typed Player fields and every concrete field
 * (including ordered NovaForceAttacks and WebUsingPlayer fields).
 * No trailing bytes accepted. Prefix commits only at exact EOF; discard
 * staged sink updates on any failure. Input ownership, actual selected
 * CharacterInfo, content resolver and native pool admission remain caller work. */
bool marvel_cooked_nova_template_read(MarvelCookedBytes, MarvelCookedObjectPrefix *,
                                      MarvelCookedRoleFieldFn, void *);
bool marvel_cooked_spiderman_template_read(MarvelCookedBytes, MarvelCookedObjectPrefix *,
                                           MarvelCookedRoleFieldFn, void *);

/* Exact all fifteen original concrete loose Actor2d/Player serializers,
 * full original typed fields and EOF. No class native Init/Reset or pool
 * or original player selection claim. */
bool marvel_cooked_player_template_read(MarvelCookedBytes,MarvelCookedObjectPrefix *,MarvelCookedRoleFieldFn,void *);

typedef struct {
    int32_t x, y, width, height; /* authored local Trigger.Zone, not ZoneAtWorldPos */
    bool trigger_once;
    size_t target_count;
} MarvelCookedRoomExitTrigger;

typedef struct {
    /* Retail retains Index as the handle ID. Value is consumed from
     * the row but does not overwrite that retained handle. Preserve both
     * fields; neither field alone proves a live registry resolution. */
    MarvelCookedGuid serialized_index, serialized_value;
} MarvelCookedRoomExitTarget;

/* prefix and tail must come from the same authenticated loaded object row.
 * Stages local box, once flag and target count through the full typed payload. Does
 * not infer a live pose from the packed Level or register a body. */
bool marvel_cooked_room_exit_trigger_read(const MarvelCookedObjectPrefix *prefix,
                                          MarvelCookedReader *tail,
                                          MarvelCookedRoomExitTrigger *);


/* Optional full ordered Targets projection from the very same typed row.
 * The two GUIDs are cooked fields, not an already resolved scene handle.
 * Supply caller-owned staging storage; discard it on any failure. Zero
 * count is valid and can use NULL storage. The routine never allocates or
 * resolves a live target. Cursor and main output commit only at exact EOF. */
bool marvel_cooked_room_exit_trigger_read_targets(const MarvelCookedObjectPrefix *prefix,
    MarvelCookedReader *tail, MarvelCookedRoomExitTrigger *out,
    MarvelCookedRoomExitTarget *staged_targets, size_t staged_capacity);

typedef struct {
    MarvelCookedRoomExitTrigger trigger;
    MarvelCookedBytes target_entrance, target_scene_path;
} MarvelCookedRoomExitAuthored;

/* Borrow both encoded strings from the retained exact row through any use.
 * Empty is serialized data, not an active Scene or registry result.
 * Supply disjoint cursor, output, target scratch and live input storage.
 * Target scratch may change on failure; output and cursor do not. */
bool marvel_cooked_room_exit_read_authored(const MarvelCookedObjectPrefix *prefix,
    MarvelCookedReader *tail, MarvelCookedRoomExitAuthored *out,
    MarvelCookedRoomExitTarget *staged_targets, size_t staged_capacity);

#endif
