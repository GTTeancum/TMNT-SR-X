#ifndef MARVEL_STAGE01_REPEAT_COMMON_ACTIVE_H
#define MARVEL_STAGE01_REPEAT_COMMON_ACTIVE_H
#include "marvel_stage01_product_common_owner.h"
/* Original successive Scene2d.Reset prefix (after genuine context switch):
 * clear AnimationMessagesDisabled; same actual static Active write, before
 * original Registry.ClearAll + current full source object SetScene pass.
 * Explicit source lifecycle authority is mandatory for every repeat. */
bool marvel_stage01_product_common_repeat_reset_active(MarvelStage01ProductCommonOwner*,MarvelStage01RoomOwner*,uint64_t actual_reset_visit,
 void*,bool(*owns_reached_prefix)(void*,const MarvelStage01RoomOwner*,uint64_t));
#endif
