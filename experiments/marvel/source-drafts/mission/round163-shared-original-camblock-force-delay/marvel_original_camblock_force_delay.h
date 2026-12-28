#ifndef MARVEL_ORIGINAL_CAMBLOCK_FORCE_DELAY_H
#define MARVEL_ORIGINAL_CAMBLOCK_FORCE_DELAY_H
#include "marvel_original_camblock_end.h"
#include "marvel_original_camblock_wave_object.h"
typedef struct MarvelOriginalSourceString MarvelOriginalSourceString;
typedef struct MarvelOriginalCamBlockForceDelayOps {
    MarvelOriginalCamBlockEndOps members;
    MarvelOriginalCamBlockWaveObjectOps wave_object;
    bool (*get_name)(void *, const MarvelOriginalCamBlock *, const MarvelOriginalSourceString **);
    bool (*group_id_is_empty)(void *, const MarvelOriginalGroupId *, bool *);
    bool (*concat_name)(void *, const char *, const MarvelOriginalSourceString *, const MarvelOriginalSourceString **);
    bool (*format_wave_name)(void *, const char *, const MarvelOriginalWaveInfo *, const MarvelOriginalSourceString *, const MarvelOriginalSourceString **);
    bool (*format_wave_group_name)(void *, const char *, const MarvelOriginalWaveInfo *, const MarvelOriginalGroupId *, const MarvelOriginalSourceString *, const MarvelOriginalSourceString **);
    bool (*source_assert)(void *, bool, const MarvelOriginalSourceString *);
} MarvelOriginalCamBlockForceDelayOps;
/* #756 real false vs operational failure; actual original formatting and assertion providers. */
bool marvel_original_camblock_should_force_delay_next(const MarvelOriginalCamBlockForceDelayOps *, void *, const MarvelOriginalCamBlock *, const MarvelOriginalWaveInfo *, bool *);
#endif
