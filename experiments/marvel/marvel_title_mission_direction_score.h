#ifndef MARVEL_TITLE_MISSION_DIRECTION_SCORE_H
#define MARVEL_TITLE_MISSION_DIRECTION_SCORE_H

#include <stdbool.h>

/* Score comparison only for a genuine already-reached ordinary host
 * MissionSelect movement candidate. The actual candidate is already
 * noncurrent, unlocked and source-range-qualified. Supply its original
 * dot and the actual retained winning threshold/score as losslessly
 * observed floats. No synthetic initial score, scan order, selection,
 * normalization, range, input policy or default for unavailable facts.
 * Use ordered comparisons; an equal score does not replace the winner. */
static inline bool marvel_title_mission_direction_score_preferred(
    float actual_candidate_dot, float actual_incumbent_dot)
{
    return actual_candidate_dot > 0.5f &&
           actual_candidate_dot > actual_incumbent_dot;
}

#endif
