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
typedef struct MarvelOriginalSourceRandom MarvelOriginalSourceRandom;
typedef struct MarvelOriginalCamBlockFlightStartOps {
    MarvelOriginalCamBlockFlightLifecycleOps lifecycle;
    bool (*list_add)(void *,const MarvelOriginalInFlightSet *,int32_t);
    bool (*get_max_flight_delay)(void *,const MarvelOriginalCamBlock *,float *);
    bool (*get_min_flight_delay)(void *,const MarvelOriginalCamBlock *,float *);
    bool (*new_source_random)(void *,const MarvelOriginalSourceRandom **);
    bool (*source_random_next_double)(void *,const MarvelOriginalSourceRandom *,double *);
    /* Actual source IL0074–0077 internal-F arithmetic; no C approximation. */
    bool (*source_delay_scale)(void *,double,float,float,float *);
    bool (*write_allowed_to_fly_timer)(void *,const MarvelOriginalCamBlock *,float);
} MarvelOriginalCamBlockFlightStartOps;
bool marvel_original_camblock_on_enemy_started_flying(const MarvelOriginalCamBlockFlightStartOps *,void *,const MarvelOriginalCamBlock *,const MarvelOriginalGameObject2d *);
typedef struct MarvelOriginalSourceFSM MarvelOriginalSourceFSM;
typedef struct MarvelOriginalCamBlockTickOps {
    MarvelOriginalCamBlockFlightOps flight;
    bool (*base_game_object_tick)(void *,MarvelOriginalCamBlock *,float);
    /* Original #749 IL001c–001d sub/stfld float, genuine precision owner. */
    bool (*source_subtract_single_store)(void *,float,float,float *);
    bool (*write_allowed_to_fly_timer)(void *,MarvelOriginalCamBlock *,float);
    bool (*get_fsm)(void *,MarvelOriginalCamBlock *,MarvelOriginalSourceFSM **);
    bool (*fsm_tick)(void *,MarvelOriginalSourceFSM *,float);
} MarvelOriginalCamBlockTickOps;
bool marvel_original_camblock_tick(const MarvelOriginalCamBlockTickOps *,void *,MarvelOriginalCamBlock *,float);
#endif
