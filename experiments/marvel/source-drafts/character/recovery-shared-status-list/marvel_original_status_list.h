#ifndef MARVEL_ORIGINAL_STATUS_LIST_H
#define MARVEL_ORIGINAL_STATUS_LIST_H
#include <stdbool.h>
#include <stdint.h>
typedef struct MarvelOriginalStatusList MarvelOriginalStatusList;
typedef struct MarvelOriginalStatusRow MarvelOriginalStatusRow;
typedef struct MarvelOriginalStatusOwner MarvelOriginalStatusOwner;
typedef struct MarvelOriginalStatusExclusions MarvelOriginalStatusExclusions;
typedef enum MarvelStatusListMethod {
    MARVEL_STATUS_LIST_RESET=3881, MARVEL_STATUS_LIST_FIND=3883,
    MARVEL_STATUS_LIST_HAS=3884, MARVEL_STATUS_LIST_ADD=3885, MARVEL_STATUS_LIST_REMOVE=3886,
    MARVEL_STATUS_LIST_CLEAR=3887, MARVEL_STATUS_LIST_TICK=3888
} MarvelStatusListMethod;
typedef enum MarvelStatusListResult {
    MARVEL_STATUS_LIST_NOT_STARTED, MARVEL_STATUS_LIST_INCOMPLETE,
    MARVEL_STATUS_LIST_COMPLETE
} MarvelStatusListResult;
typedef struct MarvelStatusListOps {
    bool (*qualify)(void *, MarvelOriginalStatusList *, MarvelStatusListMethod);
    bool (*count)(void *, MarvelOriginalStatusList *, int32_t *);
    bool (*item)(void *, MarvelOriginalStatusList *, int32_t, MarvelOriginalStatusRow **);
    bool (*virtual_type)(void *, MarvelOriginalStatusRow *, int32_t *);
    bool (*owner)(void *, MarvelOriginalStatusList *, MarvelOriginalStatusOwner **);
    bool (*virtual_on_ended)(void *, MarvelOriginalStatusOwner *, MarvelOriginalStatusRow *);
    bool (*remove)(void *, MarvelOriginalStatusList *, MarvelOriginalStatusRow *, bool *);
    bool (*clear_storage)(void *, MarvelOriginalStatusList *);
    bool (*contains)(void *, const MarvelOriginalStatusExclusions *, int32_t, bool *);
    bool (*virtual_tick)(void *, MarvelOriginalStatusRow *, float);
} MarvelStatusListOps;
MarvelStatusListResult marvel_original_status_list_reset(const MarvelStatusListOps *, void *, MarvelOriginalStatusList *);
MarvelStatusListResult marvel_original_status_list_find(const MarvelStatusListOps *, void *, MarvelOriginalStatusList *, int32_t, MarvelOriginalStatusRow **);
MarvelStatusListResult marvel_original_status_list_has(const MarvelStatusListOps *, void *, MarvelOriginalStatusList *, int32_t, bool *);
MarvelStatusListResult marvel_original_status_list_remove(const MarvelStatusListOps *, void *, MarvelOriginalStatusList *, int32_t, bool *);
MarvelStatusListResult marvel_original_status_list_clear(const MarvelStatusListOps *, void *, MarvelOriginalStatusList *, const MarvelOriginalStatusExclusions *);
MarvelStatusListResult marvel_original_status_list_tick(const MarvelStatusListOps *, void *, MarvelOriginalStatusList *, float);
/* Out values published only COMPLETE; partial original effects never replayed. */
typedef struct MarvelStatusNullableTime { bool has_value; float value; } MarvelStatusNullableTime;
typedef struct MarvelStatusListAddOps {
    bool (*virtual_is_in_state_ko)(void *, MarvelOriginalStatusOwner *, bool *);
    bool (*virtual_is_exiting_state_ko)(void *, MarvelOriginalStatusOwner *, bool *);
    bool (*virtual_is_dead)(void *, MarvelOriginalStatusOwner *, bool *);
    bool (*virtual_time_remaining)(void *, MarvelOriginalStatusRow *, MarvelStatusNullableTime *);
    bool (*virtual_set_time_remaining)(void *, MarvelOriginalStatusRow *, MarvelStatusNullableTime);
    bool (*system_math_max_single)(void *, float, float, float *);
    bool (*construct_status_effect)(void *, MarvelOriginalStatusRow **);
    bool (*virtual_set_parent)(void *, MarvelOriginalStatusRow *, MarvelOriginalStatusList *);
    bool (*virtual_set_type)(void *, MarvelOriginalStatusRow *, int32_t);
    bool (*append)(void *, MarvelOriginalStatusList *, MarvelOriginalStatusRow *);
    bool (*virtual_on_started)(void *, MarvelOriginalStatusOwner *, MarvelOriginalStatusRow *);
} MarvelStatusListAddOps;
MarvelStatusListResult marvel_original_status_list_add(const MarvelStatusListOps *, const MarvelStatusListAddOps *, void *, MarvelOriginalStatusList *, int32_t, MarvelStatusNullableTime);
/* Original StatusEffect.Tick #3876. Actual row and each fresh Parent field. */
typedef struct MarvelStatusRowTickOps {
    bool (*qualify_tick)(void *, MarvelOriginalStatusRow *);
    bool (*parent)(void *, MarvelOriginalStatusRow *, MarvelOriginalStatusList **);
    bool (*virtual_can_update)(void *, MarvelOriginalStatusOwner *, MarvelOriginalStatusRow *, bool *);
    bool (*virtual_on_update)(void *, MarvelOriginalStatusOwner *, MarvelOriginalStatusRow *, float);
    bool (*time_remaining)(void *, MarvelOriginalStatusRow *, MarvelStatusNullableTime *);
    bool (*set_time_remaining)(void *, MarvelOriginalStatusRow *, MarvelStatusNullableTime);
} MarvelStatusRowTickOps;
MarvelStatusListResult marvel_original_status_effect_tick(const MarvelStatusListOps *, const MarvelStatusRowTickOps *, void *, MarvelOriginalStatusRow *, float);
#endif
