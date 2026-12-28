#ifndef MARVEL_SOURCE_CONTROLLER_ACTIONSET_LIFECYCLE_H
#define MARVEL_SOURCE_CONTROLLER_ACTIONSET_LIFECYCLE_H
#include "marvel_source_input_repeat_lifecycle.h"

/* Exact existing input/action identity types from predecessors are shared.
 * New opaque handles represent other actual original source objects. */
typedef struct MarvelSourceInputManager MarvelSourceInputManager;
typedef struct MarvelSourceInputSetName MarvelSourceInputSetName; /* actual source String or null */
typedef struct MarvelSourceInputPlatformHandleArray MarvelSourceInputPlatformHandleArray;
typedef struct MarvelSourceInputActiveSetArray MarvelSourceInputActiveSetArray;
typedef struct MarvelSourceInputActionManager MarvelSourceInputActionManager;
typedef struct MarvelSourceInputActionSet MarvelSourceInputActionSet;
typedef struct MarvelSourceInputActionSetList MarvelSourceInputActionSetList;
typedef struct MarvelSourceInputActionCollection MarvelSourceInputActionCollection;
typedef struct MarvelSourceInputSetEnumerator MarvelSourceInputSetEnumerator;
typedef struct MarvelSourceInputActionEnumerator MarvelSourceInputActionEnumerator;

typedef enum MarvelSourceInputActivateSetBody {
    MARVEL_SOURCE_INPUT_ACTIVATE_BASE=1,    /* #12066 */
    MARVEL_SOURCE_INPUT_ACTIVATE_STANDARD=2 /* #11631 */
} MarvelSourceInputActivateSetBody;

/* No runtime owner created here. All callbacks use the preceding scalar
 * owner ctx, actual supplied identities, actual source reads/dispatch and
 * successful value out parameters. False status means operation failed, not
 * source false or a legitimate null/empty. */
typedef struct MarvelSourceControllerActionSetOps {
    const MarvelSourceInputRepeatLifecycleOps *lifecycle;
    bool (*set_input_handle)(void *, const MarvelSourceScalarController *, uint64_t);
    bool (*set_input_type)(void *, const MarvelSourceScalarController *, int32_t);
    bool (*get_manager_singleton)(void *, const MarvelSourceInputManager **);
    bool (*get_active_set)(void *, const MarvelSourceScalarController *, const MarvelSourceInputSetName **);
    bool (*get_input_handle)(void *, const MarvelSourceScalarController *, uint64_t *);
    bool (*resolve_activate_set_body)(void *, const MarvelSourceInputManager *, MarvelSourceInputActivateSetBody *);
    bool (*get_manager_initialized)(void *, const MarvelSourceInputManager *, bool *);
    bool (*get_manager_ready)(void *, const MarvelSourceInputManager *, bool *);
    bool (*read_platform_handles)(void *, const MarvelSourceInputManager *, const MarvelSourceInputPlatformHandleArray **);
    bool (*platform_handles_length)(void *, const MarvelSourceInputPlatformHandleArray *, int32_t *);
    /* Exact actual ldelem + explicit handle conversion + original wrapper
     * equality; must not query hardware or replace source equality by guessed
     * Steam handle representation. */
    bool (*platform_handle_equals)(void *, const MarvelSourceInputPlatformHandleArray *, int32_t, uint64_t, bool *);
    bool (*read_active_sets)(void *, const MarvelSourceInputManager *, MarvelSourceInputActiveSetArray **);
    bool (*write_active_set)(void *, MarvelSourceInputActiveSetArray *, int32_t, const MarvelSourceInputSetName *);
    bool (*read_action_sets)(void *, const MarvelSourceInputActionManager *, const MarvelSourceInputActionSetList **);
    bool (*begin_sets)(void *, const MarvelSourceInputActionSetList *, MarvelSourceInputSetEnumerator **);
    bool (*move_next_set)(void *, MarvelSourceInputSetEnumerator *, bool *);
    bool (*current_set)(void *, MarvelSourceInputSetEnumerator *, const MarvelSourceInputActionSet **);
    bool (*dispose_sets)(void *, MarvelSourceInputSetEnumerator *);
    bool (*get_actions)(void *, const MarvelSourceInputActionSet *, const MarvelSourceInputActionCollection **);
    bool (*begin_actions)(void *, const MarvelSourceInputActionCollection *, MarvelSourceInputActionEnumerator **);
    bool (*move_next_action)(void *, MarvelSourceInputActionEnumerator *, bool *);
    bool (*current_action)(void *, MarvelSourceInputActionEnumerator *, const MarvelSourceScalarAction **);
    bool (*dispose_actions)(void *, MarvelSourceInputActionEnumerator *);
} MarvelSourceControllerActionSetOps;

/* Direct method bodies presume actual source method and receiver qualified.
 * Successful legitimate no-op returns true; unavailable/failed owner returns
 * false. Prior actual writes remain committed. No platform input or derived
 * controller Tick/Reset tail is inferred by these base methods. */
bool marvel_source_input_manager_base_activate_set(const MarvelSourceControllerActionSetOps *,const MarvelSourceInputManager *,const MarvelSourceInputSetName *,int32_t,uint64_t);
bool marvel_source_input_manager_standard_activate_set(const MarvelSourceControllerActionSetOps *,const MarvelSourceInputManager *,const MarvelSourceInputSetName *,int32_t,uint64_t);
bool marvel_source_input_manager_virtual_activate_set(const MarvelSourceControllerActionSetOps *,const MarvelSourceInputManager *,const MarvelSourceInputSetName *,int32_t,uint64_t);
bool marvel_source_controller_base_set_input_type(const MarvelSourceControllerActionSetOps *,const MarvelSourceScalarController *,int32_t,uint64_t);
bool marvel_source_controller_base_tick(const MarvelSourceControllerActionSetOps *,const MarvelSourceScalarController *,float);
bool marvel_source_controller_base_reset(const MarvelSourceControllerActionSetOps *,const MarvelSourceScalarController *);
bool marvel_source_input_action_set_tick(const MarvelSourceControllerActionSetOps *,const MarvelSourceInputActionSet *,float);
bool marvel_source_input_action_manager_tick(const MarvelSourceControllerActionSetOps *,const MarvelSourceInputActionManager *,float);
#endif
