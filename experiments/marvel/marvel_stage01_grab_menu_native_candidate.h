#ifndef MARVEL_STAGE01_GRAB_MENU_NATIVE_CANDIDATE_H
#define MARVEL_STAGE01_GRAB_MENU_NATIVE_CANDIDATE_H
#include "marvel_stage01_grab_reaction_menu.h"
#include "menu.h"

/* Scoped stock TMNU/TMNX data representation candidate for the exact
 * accepted original menu. Retain the full typed source descriptor (GUID,
 * InstanceProperties, logical key, typed defaults) alongside output; the
 * stock records do not carry that ownership. No live menu content owner,
 * Init/Reset, action-markup resolution, default font or drawing implied. */
enum { MARVEL_GRAB_MENU_NATIVE_SIZE = 8 + 2*252 + 4 + 2*424 };
bool marvel_stage01_grab_menu_native_candidate(const MarvelStage01GrabReactionMenu *,
    uint8_t *stage_bytes,size_t capacity,size_t *written);

#endif
