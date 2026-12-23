#ifndef MARVEL_ROOM_EXIT_DELAYS_H
#define MARVEL_ROOM_EXIT_DELAYS_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "random.h"

/* #13756: generate all configured entries before publication. Storage
 * belongs to the synchronous sender. Read MaxPlayers after the global
 * seed draw, as retail does. A nonpositive live configuration is outside
 * this supported path; do not synthesize an entry. Caller retains a real
 * writable out span and disjoint written output. No lookup/dispatch here. */
static inline bool marvel_room_exit_delay_array(int32_t seed, int32_t max_players,
                                               float *out, size_t capacity,
                                               size_t *written)
{
    if (!out || !written || max_players <= 0 ||
        (uintmax_t)max_players > SIZE_MAX / sizeof *out)
        return false;
    const size_t n = (size_t)max_players;
    if (capacity < n) return false;
    Random local;
    randomSeed(&local, (int)seed);
    for (size_t i = 0; i < n; ++i)
        out[i] = (float)randomDouble(&local);
    *written = n;
    return true;
}

/* Present retained room-exit delay array only. An absent array follows a different
 * source path and is not represented here. No current-seat substitution. */
static inline bool marvel_room_exit_present_delay_at(const float *values,
    size_t count,uint8_t player_id,int32_t max_players,float *out)
{
    if (!values || !out || max_players<=0)
        return false;
    const size_t index = (size_t)player_id % (size_t)max_players;
    if (index>=count)
        return false;
    *out=values[index];
    return true;
}

#endif
