#ifndef MARVEL_SOURCE_DIRECTION_INIT_H
#define MARVEL_SOURCE_DIRECTION_INIT_H
#include "marvel_source_direction_actionset_binding.h"

typedef struct MarvelSourceDirectionActionNameArray MarvelSourceDirectionActionNameArray;
typedef struct MarvelSourceDirectionContextManager MarvelSourceDirectionContextManager;
typedef struct MarvelSourceRecordedDirectionData MarvelSourceRecordedDirectionData;
typedef enum MarvelSourceDirectionActionInitBody {
    MARVEL_SOURCE_DIRECTION_ACTION_INIT_BASE=1, /* #11818 */
    MARVEL_SOURCE_DIRECTION_ACTION_INIT_RECORDED=2 /* #11708 */
} MarvelSourceDirectionActionInitBody;

/* Existing genuine axis, ID binding, name and manager owner reused.
 * Constructor callbacks supply actual qualified original returned
 * identities, not fabricated allocations/default IDs or platform tails. */
typedef struct MarvelSourceDirectionInitOps {
    const MarvelSourceDirectionActionSetBindingOps *binding;
    bool (*read_action_names)(void *,const MarvelSourceDirectionAction *,const MarvelSourceDirectionActionNameArray **);
    bool (*get_action_name_at)(void *,const MarvelSourceDirectionActionNameArray *,int32_t,const MarvelSourceInputSetName **);
    bool (*write_action_name_at)(void *,const MarvelSourceDirectionActionNameArray *,int32_t,const MarvelSourceInputSetName *);
    /* Actual newobj whole #11586, same captured source String (or null).
     * This module never implements or invokes a device/platform tail. */
    bool (*construct_scalar_id)(void *,const MarvelSourceInputSetName *,const MarvelSourceDirectionScalarId **);
    bool (*write_axis_id)(void *,const MarvelSourceDirectionAction *,MarvelSourceDirectionAxis,const MarvelSourceDirectionScalarId *);
    bool (*get_context_manager)(void *,const MarvelSourceDirectionContextManager **);
    bool (*get_editor_mode)(void *,const MarvelSourceDirectionContextManager *,bool *);
    bool (*get_serializing)(void *,const MarvelSourceInputActionManager *,bool *);
    /* Original axis property literal, actual notifyPropertyChanged #11755. */
    bool (*notify_axis_property)(void *,const MarvelSourceDirectionAction *,MarvelSourceDirectionAxis);
    bool (*resolve_init_body)(void *,const MarvelSourceDirectionAction *,MarvelSourceDirectionActionInitBody *);
    bool (*construct_recorded_direction)(void *,const MarvelSourceDirectionAction *,const MarvelSourceRecordedDirectionData **);
    bool (*set_recorded_direction)(void *,const MarvelSourceDirectionAction *,const MarvelSourceRecordedDirectionData *);
} MarvelSourceDirectionInitOps;

/* Exact original direct axis setter family, base Init/InitDirectionActions,
 * and actual known recordable override. Failures do not reverse earlier
 * actual source writes; null authored name is original skip only at first
 * array read. Existing #11894 child callback must qualify actual receiver
 * and bind this virtual owner, not fabricate a child or skip constructor. */
bool marvel_source_direction_action_set_axis(const MarvelSourceDirectionInitOps *,const MarvelSourceDirectionAction *,MarvelSourceDirectionAxis,const MarvelSourceDirectionScalarId *);
bool marvel_source_direction_action_init_actions(const MarvelSourceDirectionInitOps *,const MarvelSourceDirectionAction *);
bool marvel_source_direction_action_init_base(const MarvelSourceDirectionInitOps *,const MarvelSourceDirectionAction *);
bool marvel_source_direction_action_init_recorded(const MarvelSourceDirectionInitOps *,const MarvelSourceDirectionAction *);
bool marvel_source_direction_action_virtual_init(const MarvelSourceDirectionInitOps *,const MarvelSourceDirectionAction *);
#endif
