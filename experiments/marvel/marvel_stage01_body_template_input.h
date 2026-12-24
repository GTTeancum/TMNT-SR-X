#ifndef MARVEL_STAGE01_BODY_TEMPLATE_INPUT_H
#define MARVEL_STAGE01_BODY_TEMPLATE_INPUT_H

#include "cooked_stage01_roles.h"
#include <stdint.h>

typedef enum MarvelStage01BodyClass {
    MARVEL_BODY_TEMPLATE_NOVA=0, MARVEL_BODY_TEMPLATE_SPIDERMAN=1,
    MARVEL_BODY_TEMPLATE_BETA_RAY_BILL, MARVEL_BODY_TEMPLATE_BLACK_PANTHER,
    MARVEL_BODY_TEMPLATE_CAPTAIN_AMERICA, MARVEL_BODY_TEMPLATE_COSMIC_GHOST_RIDER,
    MARVEL_BODY_TEMPLATE_IRONMAN, MARVEL_BODY_TEMPLATE_PHOENIX,
    MARVEL_BODY_TEMPLATE_PHYLA_VELL, MARVEL_BODY_TEMPLATE_ROCKET_RACOON,
    MARVEL_BODY_TEMPLATE_SHE_HULK, MARVEL_BODY_TEMPLATE_SILVER_SURFER,
    MARVEL_BODY_TEMPLATE_STORM, MARVEL_BODY_TEMPLATE_VENOM,
    MARVEL_BODY_TEMPLATE_WOLVERINE, MARVEL_BODY_TEMPLATE_CLASS_COUNT
} MarvelStage01BodyClass;

/* Original CharacterInfo/template-content owner observation. Identity
 * tokens are retained product identities, never pointer casts or filenames.
 * A CharacterInfo row can be preloaded before any participant selects it;
 * the later participant/pool owner verifies actual selected slot identity. */
typedef struct MarvelStage01BodySource {
    uint64_t character_info, template_id, content_owner;
    MarvelCookedBytes actor_template_key, character_animator_key, payload;
} MarvelStage01BodySource;

enum { MARVEL_STAGE01_CHARACTER_INIT_CLIPS = 16, MARVEL_STAGE01_BODY_RESOURCES = 40 };
typedef struct MarvelStage01BodyInput {
    MarvelStage01BodySource source;
    MarvelStage01BodyClass type;
    MarvelCookedObjectPrefix prefix;
    MarvelCookedRoleField *fields;
    size_t field_count;
    MarvelCookedBytes animator_key, equipment_key, blob_clip, regen_fx, stagger_fx;
    MarvelCookedBytes character_clips[MARVEL_STAGE01_CHARACTER_INIT_CLIPS];
    MarvelCookedBytes web_rope_key, web_grazed_clip, web_idle_clip;
    MarvelCookedBytes rocket_attached_fx,rocket_detached_fx;
    int32_t collision_box[4], camera_offset_horizontal, camera_offset_vertical, shadow_type;
    float walk_speed, walk_acceleration, run_speed, run_acceleration;
    bool face_right_on_start, animation_messages_on_start, has_shadow, web_pull_can_activate;
    bool is_web_using,has_web_rope; /* exact source concrete/inherited class */
    bool decoded;
} MarvelStage01BodyInput;

/* Only full, exact cooked templates for all fifteen authenticated original
 * CharacterInfo paths. Caller-owned staging storage may be touched on
 * failure; output commits only at full exact EOF. This validates source
 * fields, not content-owner authority, native allocation or live leases.
 * CharacterInfo path and AnimationSetPath must be genuine independent
 * decoded observations from the caller; no hardcoded roster or fallback. */
bool marvel_stage01_body_input_decode(const MarvelStage01BodySource *,
    MarvelCookedRoleField *staging, size_t capacity, MarvelStage01BodyInput *);

typedef enum MarvelStage01BodyResourceRole {
    MARVEL_BODY_RES_PRIMARY_DATA,
    MARVEL_BODY_RES_PRIMARY_CLIP,
    MARVEL_BODY_RES_SILHOUETTE_PALETTE,
    MARVEL_BODY_RES_SPECIAL_HUD_DATA,
    MARVEL_BODY_RES_PLAYERS_HUD_DATA,
    MARVEL_BODY_RES_SWAP_DATA,
    MARVEL_BODY_RES_SWAP_CLIP,
    MARVEL_BODY_RES_GRAB_MENU,
    MARVEL_BODY_RES_GRAB_CONTROL,
    MARVEL_BODY_RES_THROWN_ATTACK,
    MARVEL_BODY_RES_GRAB_DETECTION_ATTACK, /* Reset permits genuine null */
    MARVEL_BODY_RES_SHADOW_DATA,
    MARVEL_BODY_RES_SHADOW_CLIP,
    MARVEL_BODY_RES_WEB_ROPE_DATA,
    MARVEL_BODY_RES_WEB_ROPE_CLIP
} MarvelStage01BodyResourceRole;

typedef struct MarvelStage01BodyGlobals {
    uint64_t game_settings_owner;
    MarvelCookedBytes special_hud_key;
    int32_t effective_shadow_type; /* actual ShadowRenderer rule */
    bool ordinary_non_editor;
} MarvelStage01BodyGlobals;
typedef struct MarvelStage01BodyDependency {
    MarvelStage01BodyResourceRole role;
    MarvelCookedBytes requested_key;
    uint64_t parent_resource; /* data owner for child clip/palette/control */
    uint64_t resource, retained_lease; /* grab-detection Reset alone permits observed null resource */
    int32_t palette_index; /* for actual PaletteNames.IndexOf only */
} MarvelStage01BodyDependency;

typedef struct MarvelStage01BodyResourceOps {
    void *ctx;
    /* Verify exact CharacterInfo row/template key/retained typed payload,
     * full decoded fields and content-owner lifetime, not just name or
     * pointer equality. Host file receipts cannot satisfy it. */
    bool (*owns_source)(void *, const MarvelStage01BodyInput *);
    bool (*read_original_globals)(void *, const MarvelStage01BodyInput *, MarvelStage01BodyGlobals *);
    /* Actual loaded/retained resource or child lookup on the same data
     * owner; preserve original requested key and real resolver comparison,
     * including case behavior. Return real identity/independent live lease.
     * Do NOT create substitute clips, materials, scenes, or fake owners. */
    bool (*read_resource)(void *, const MarvelStage01BodyInput *,
        MarvelStage01BodyResourceRole, MarvelCookedBytes, uint64_t parent_resource,
        MarvelStage01BodyDependency *);
    /* The template materializer's independent retained resource lease
     * verifies every listed original dependency plus complete actual
     * typed field/native-resource readiness (including source dependencies
     * not enumerated here), through the real content/asset owners. A
     * successful disk/host typed decode alone cannot satisfy this. */
    bool (*owns_live_template_lease)(void *, const MarvelStage01BodyInput *,
        const MarvelStage01BodyGlobals *, const MarvelStage01BodyDependency *, size_t,
        uint64_t template_lease);
} MarvelStage01BodyResourceOps;
typedef struct MarvelStage01BodyLease {
    const MarvelStage01BodyInput *input;
    const MarvelStage01BodyResourceOps *ops;
    MarvelStage01BodyGlobals globals;
    MarvelStage01BodyDependency dependencies[MARVEL_STAGE01_BODY_RESOURCES];
    size_t dependency_count;
    uint64_t template_lease;
} MarvelStage01BodyLease;

/* Read-only materializer input gate, not native Player allocation/Init.
 * Providers supply actual live ownership/leases before publication.
 * A new lease is not minted here, does not own Scene or pool/body lifetime,
 * and must be revalidated through use. */
bool marvel_stage01_body_input_bind_lease(const MarvelStage01BodyInput *,
    const MarvelStage01BodyResourceOps *, uint64_t actual_template_lease,
    MarvelStage01BodyLease *);
/* Fits an actual Asset-owner adapter to High's owns_template_input
 * registry gate. The registry passes its retained input pointer/id/key
 * and independent current lease. Recheck actual live owners, including
 * current resolver and child associations; never accept file hashes alone. */
bool marvel_stage01_body_input_lease_matches(const MarvelStage01BodyLease *,
    const void *typed_input, uint64_t template_id, uint64_t template_lease,
    MarvelCookedBytes original_key);

#endif
