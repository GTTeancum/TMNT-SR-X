#ifndef MARVEL_JUMP_HELD_LATCH_H
#define MARVEL_JUMP_HELD_LATCH_H

#include "marvel_player_action_policy.h"

/* Use only at the authored StateJump construction or normal Tick visit.
 * The actor, already selected genuine Jump action and retained latch
 * cell come from that same Player. Retain the actor/cell through the
 * held query. Do not borrow native isFullJump, the raw held mask, the
 * seat's other body, or the retained Jump back buffer. No implicit
 * phase change, action selection, frame acquisition, or movement.
 *
 * Each call makes one ordinary Player held query. A false return
 * leaves the latch alone (query effects, if any, are not replayable).
 * A true return on Tick need not write: a still-held observation
 * does not restore a previously cleared latch. A skipped Tick has
 * no effect, including when a pause prevents StateJump from ticking. */
bool marvel_jump_held_construct(const MarvelPlayerActionOps *,
    MarvelPlayerActionActor, MarvelGameplayActionRef, bool *retained_latch);
bool marvel_jump_held_tick(const MarvelPlayerActionOps *,
    MarvelPlayerActionActor, MarvelGameplayActionRef, bool *retained_latch);

#endif
