#ifndef MARVEL_STAGE01_GRAB_REACTION_MENU_H
#define MARVEL_STAGE01_GRAB_REACTION_MENU_H

#include "cooked_scene_read.h"

typedef struct MarvelStage01OptionalColor {
    uint8_t when_empty[4];
    MarvelCookedBytes named_color;
} MarvelStage01OptionalColor;

/* Scope: actual original Player.Init GrabReaction GameMenu, one exact
 * GroupControl with the exact ButtonToPress MenuTextControl child. Every
 * serialized base/object/derived field is preserved, including empty
 * font/localization/color IDs and original dynamic override markup.
 * This is not generic UI/menu conversion or a fabricated control. */
typedef struct MarvelStage01GrabReactionMenu {
    MarvelCookedBytes exact_key, exact_payload;
    MarvelCookedObjectPrefix group, button;
    int32_t text_case, line_break_size, alignment;
    MarvelStage01OptionalColor drop_shadow, outline, text_color, text_gradient;
    float drop_shadow_offset[2], scale;
    bool keep_in_safe_frame;
    MarvelCookedBytes override_string, localization_id, font_id;
} MarvelStage01GrabReactionMenu;

/* Exact original key and bounded root/group/child extents, full EOF only;
 * source bytes remain retained. Output unchanged on any failure. */
bool marvel_stage01_grab_menu_read(MarvelCookedBytes exact_key,
    MarvelCookedBytes exact_payload, MarvelStage01GrabReactionMenu *);

typedef struct MarvelStage01GrabMenuLoaded {
    uint64_t content_owner, menu_resource, menu_lease;
    uint64_t source_artifact, native_artifact, generation;
    const MarvelStage01GrabReactionMenu *typed_source;
    const void *actual_game_menu;
} MarvelStage01GrabMenuLoaded;
typedef struct MarvelStage01GrabMenuControl {
    uint64_t parent_menu_resource, control_resource, control_lease, generation;
    const void *actual_game_menu, *actual_menu_text_control;
    MarvelCookedGuid authored_control_id;
    MarvelCookedBytes name;
    bool menu_text_control;
} MarvelStage01GrabMenuControl;
typedef struct MarvelStage01GrabMenuLease {
    const MarvelStage01GrabReactionMenu *typed_source;
    MarvelStage01GrabMenuLoaded menu;
    MarvelStage01GrabMenuControl control;
} MarvelStage01GrabMenuLease;

typedef struct MarvelStage01GrabMenuOwnerOps {
    void *ctx;
    /* Actual completed typed content source and native materializer
     * ownership with exact key/payload/conversion provenance, not just a
     * decoded host descriptor or archive membership. */
    bool (*owns_original_source)(void *, const MarvelStage01GrabReactionMenu *);
    /* Observe the actual already-returned original Player.Init
     * ContextManager.LoadContent<GameMenu>(key, global=true,
     * forceReload=false); this function must not repeat the load to
     * manufacture proof or replace a real cached owner with a copy. */
    bool (*observe_loaded_original_menu)(void *, const MarvelStage01GrabReactionMenu *,
        MarvelStage01GrabMenuLoaded *);
    /* Actual same GameMenu.GetMenuObjectByName("ButtonToPress") return,
     * concrete MenuTextControl type, actual native occurrence lineage.
     * No arbitrary label match, fallback control, or separate menu. */
    bool (*observe_original_control)(void *,const MarvelStage01GrabMenuLoaded *,
        MarvelCookedBytes requested_name,MarvelStage01GrabMenuControl *);
    /* Re-check actual live source/native object retention and independent
     * leases/generation; input-binding alone does not prove actual Menu
     * Init/Reset or text/action resolution performed by Player.Init. */
    bool (*owns_live_menu_control)(void *,const MarvelStage01GrabReactionMenu *,
        const MarvelStage01GrabMenuLoaded *,const MarvelStage01GrabMenuControl *);
} MarvelStage01GrabMenuOwnerOps;

/* Retained actual menu/control proof for body resource owner, no native
 * construction, load, text setter, Init/Reset or UI/input side effects. */
bool marvel_stage01_grab_menu_bind(const MarvelStage01GrabReactionMenu *,
    const MarvelStage01GrabMenuOwnerOps *,MarvelStage01GrabMenuLease *);
bool marvel_stage01_grab_menu_lease_matches(const MarvelStage01GrabMenuLease *,
    const MarvelStage01GrabMenuOwnerOps *);

#endif
