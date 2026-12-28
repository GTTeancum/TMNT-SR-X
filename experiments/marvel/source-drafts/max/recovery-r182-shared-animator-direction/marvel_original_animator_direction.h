#ifndef MARVEL_ORIGINAL_ANIMATOR_DIRECTION_H
#define MARVEL_ORIGINAL_ANIMATOR_DIRECTION_H
#include "marvel_original_animator_setters.h"

/* Logical source state utility, not actual playback, Tick, renderer or
 * output. Reuses R176/R177/R178 genuine source callback contracts. */
bool marvel_original_animator_play_reversed_request(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *);
bool marvel_original_animator_play_forward_request(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *);
bool marvel_original_animator_stop_request(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *);
bool marvel_original_animator_resume_request(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *);
bool marvel_original_animator_get_is_playing_reversed(const MarvelOriginalAnimatorSetterOps *,const MarvelOriginalAnimatorCall *,bool *);
#endif
