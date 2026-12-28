#ifndef MARVEL_ORIGINAL_CAMBLOCK_FLIGHT_H
#define MARVEL_ORIGINAL_CAMBLOCK_FLIGHT_H
#include <stdbool.h>
#include <stdint.h>
#include "marvel_original_camblock_end.h"
typedef struct MarvelOriginalCamBlock MarvelOriginalCamBlock;
/* Opaque original retained List<int> identity, not a set storage type. */
typedef struct MarvelOriginalInFlightSet MarvelOriginalInFlightSet;
typedef struct MarvelOriginalCamBlockFlightOps {
    bool (*read_allowed_to_fly_timer)(void *,const MarvelOriginalCamBlock *,float *);
    bool (*get_max_in_flight)(void *,const MarvelOriginalCamBlock *,int32_t *);
    bool (*get_in_flight_set)(void *,const MarvelOriginalCamBlock *,const MarvelOriginalInFlightSet **);
    bool (*get_count)(void *,const MarvelOriginalInFlightSet *,int32_t *);
} MarvelOriginalCamBlockFlightOps;
bool marvel_original_camblock_can_enemy_switch_to_flying(const MarvelOriginalCamBlockFlightOps *,void *,const MarvelOriginalCamBlock *,bool *);
typedef struct MarvelOriginalCamBlockFlightLifecycleOps {
    MarvelOriginalCamBlockFlightOps flight;
    bool (*get_object_id)(void *,const MarvelOriginalGameObject2d *,MarvelOriginalWaveMemberGuid *);
    bool (*source_guid_get_hash_code)(void *,MarvelOriginalWaveMemberGuid,int32_t *);
    bool (*list_contains)(void *,const MarvelOriginalInFlightSet *,int32_t,bool *);
    bool (*list_remove)(void *,const MarvelOriginalInFlightSet *,int32_t,bool *);
} MarvelOriginalCamBlockFlightLifecycleOps;
bool marvel_original_camblock_on_enemy_finished_flying(const MarvelOriginalCamBlockFlightLifecycleOps *,void *,const MarvelOriginalCamBlock *,const MarvelOriginalGameObject2d *);
#endif
