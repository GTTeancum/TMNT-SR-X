#ifndef MARVEL_GRAB_MENU_RUNTIME_H
#define MARVEL_GRAB_MENU_RUNTIME_H
#include "marvel_stage01_grab_menu_native_candidate.h"
#include "marvel_stage01_body_native_resources.h"
#include "scene.h"
typedef struct MarvelGrabRuntimeControl {
    SceneObject object; /* actual non-body GameObject2d identity */
    const MenuControlData *native_record;
    const MenuControlExt *native_ext;
    MarvelCookedGuid authored_id;
    struct MarvelGrabRuntimeControl *parent;
    const MarvelCookedObjectPrefix *source;
    MarvelCookedBytes override_text;
    float render_offset[2];
    int32_t max_lines,first_line;
    uint32_t forced_text_color;
    bool has_focus,disable_button_flashing,has_forced_text_color,activate_by_visibility,
         force_network_sync,overridden_render_priority,dirty;
    int32_t link_type;
} MarvelGrabRuntimeControl;
typedef struct MarvelGrabMenuSceneOps {
    void *ctx;
    /* Real source active Scene visibility-group dictionary by authored
     * GUID, not native UI hierarchy or a guessed null. */
    bool (*visibility_member)(void *,const Scene *,MarvelCookedGuid,bool *);
    bool (*owns_active_scene)(void *,const Scene *);
} MarvelGrabMenuSceneOps;
typedef struct MarvelGrabMenuRuntime {
    MarvelStage01GrabReactionMenu source;
    Menu menu;
    MarvelGrabRuntimeControl group,button;
    MarvelStage01GrabMenuOwnerOps proof;
    uint64_t content_owner,source_artifact,native_artifact,generation,
        menu_resource,menu_lease,control_resource,control_lease;
    uint64_t init_visits,reset_visits;
    bool loaded;
} MarvelGrabMenuRuntime;
/* Actual original global cached menu object. Runtime emits exact original
 * source typed data into native TMNU/TMNX, consumes with native parser.
 * No lifetime side effects or text rendering until actual Player.Init. */
bool marvel_grab_menu_runtime_load(MarvelGrabMenuRuntime *,MarvelCookedBytes exact_key,
    MarvelCookedBytes source,uint64_t actual_content_owner);
const MarvelGrabMenuRuntime *marvel_grab_menu_runtime_get(MarvelGrabMenuRuntime *,MarvelCookedBytes exact_key,uint64_t actual_content_owner);
bool marvel_grab_menu_runtime_bind(MarvelGrabMenuRuntime *,MarvelStage01GrabMenuLease *);
/* Original Player.Init calls GetMenuObjectByName before GameMenu.Init
 * and Reset; exact root group/child order, actual native control identity.
 * Source no active Scene may be represented by NULL only if actual caller
 * knows it; otherwise explicit actual membership/invalidation. */
bool marvel_grab_menu_runtime_init_reset(MarvelGrabMenuRuntime *,Scene *actual_scene,const MarvelGrabMenuSceneOps *);
bool marvel_grab_menu_runtime_live(const MarvelGrabMenuRuntime *,bool require_initialized);
bool marvel_grab_menu_runtime_body_publish(MarvelGrabMenuRuntime *,MarvelStage01BodyNativeRegistry *);
bool marvel_grab_menu_runtime_owns_body_view(const MarvelGrabMenuRuntime *,const MarvelStage01BodyNativeResourceView *);
void marvel_grab_menu_runtime_release(MarvelGrabMenuRuntime *);
#endif
