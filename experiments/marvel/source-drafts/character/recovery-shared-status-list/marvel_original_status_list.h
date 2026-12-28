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
    MARVEL_STATUS_LIST_HAS=3884, MARVEL_STATUS_LIST_REMOVE=3886,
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
#endif
