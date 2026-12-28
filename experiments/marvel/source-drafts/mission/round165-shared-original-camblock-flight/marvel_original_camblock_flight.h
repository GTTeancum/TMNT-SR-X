#ifndef MARVEL_ORIGINAL_CAMBLOCK_FLIGHT_H
#define MARVEL_ORIGINAL_CAMBLOCK_FLIGHT_H
#include <stdbool.h>
#include <stdint.h>
typedef struct MarvelOriginalCamBlock MarvelOriginalCamBlock;
typedef struct MarvelOriginalInFlightSet MarvelOriginalInFlightSet;
typedef struct MarvelOriginalCamBlockFlightOps {
    bool (*read_allowed_to_fly_timer)(void *,const MarvelOriginalCamBlock *,float *);
    bool (*get_max_in_flight)(void *,const MarvelOriginalCamBlock *,int32_t *);
    bool (*get_in_flight_set)(void *,const MarvelOriginalCamBlock *,const MarvelOriginalInFlightSet **);
    bool (*get_count)(void *,const MarvelOriginalInFlightSet *,int32_t *);
} MarvelOriginalCamBlockFlightOps;
bool marvel_original_camblock_can_enemy_switch_to_flying(const MarvelOriginalCamBlockFlightOps *,void *,const MarvelOriginalCamBlock *,bool *);
#endif
