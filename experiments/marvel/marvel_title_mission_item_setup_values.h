#ifndef MARVEL_TITLE_MISSION_ITEM_SETUP_VALUES_H
#define MARVEL_TITLE_MISSION_ITEM_SETUP_VALUES_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_MISSION_ITEM_UNOBSERVED,
    MARVEL_MISSION_ITEM_OBSERVED_FALSE,
    MARVEL_MISSION_ITEM_OBSERVED_TRUE
} MarvelMissionItemFact;

typedef struct {
    bool index_observed;
    int32_t authored_stage_index;
    MarvelMissionItemFact has_actual_profile;
    MarvelMissionItemFact actual_stage_unlocked;
    MarvelMissionItemFact actual_stage_completed;
} MarvelMissionItemSetupFacts;

typedef struct {
    bool locked;
    bool completed;
} MarvelMissionItemSetupValues;

/* Value result only for an already-admitted genuine MissionSelectItem.Setup
 * row. The signed index is the row's actual authored StageData.Index, not
 * the list ordinal, selected key or native level number. Any profile and
 * predicate facts come from the original same row and true admitted owner.
 * This does not prescribe getter order, mutate the item, query persistence,
 * authorize launch, or set up replication. Out must be disjoint and is
 * written only for a complete supported result. Unreached operands need
 * not be observed; a missing decisive observation is never known false. */
static inline bool marvel_title_mission_item_setup_values(
    const MarvelMissionItemSetupFacts *facts, MarvelMissionItemSetupValues *out)
{
    if (!facts || !out || !facts->index_observed)
        return false;

    if (facts->authored_stage_index == 0) {
        *out = (MarvelMissionItemSetupValues){false, true};
        return true;
    }
    if (facts->has_actual_profile == MARVEL_MISSION_ITEM_OBSERVED_FALSE) {
        *out = (MarvelMissionItemSetupValues){true, false};
        return true;
    }

    if (facts->has_actual_profile != MARVEL_MISSION_ITEM_OBSERVED_TRUE ||
        (facts->actual_stage_unlocked != MARVEL_MISSION_ITEM_OBSERVED_FALSE &&
         facts->actual_stage_unlocked != MARVEL_MISSION_ITEM_OBSERVED_TRUE) ||
        (facts->actual_stage_completed != MARVEL_MISSION_ITEM_OBSERVED_FALSE &&
         facts->actual_stage_completed != MARVEL_MISSION_ITEM_OBSERVED_TRUE))
        return false;

    *out = (MarvelMissionItemSetupValues){
        facts->actual_stage_unlocked == MARVEL_MISSION_ITEM_OBSERVED_FALSE,
        facts->actual_stage_completed == MARVEL_MISSION_ITEM_OBSERVED_TRUE
    };
    return true;
}

#endif
