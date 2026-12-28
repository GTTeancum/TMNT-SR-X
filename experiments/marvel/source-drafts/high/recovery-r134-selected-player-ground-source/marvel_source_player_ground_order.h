#ifndef MARVEL_SOURCE_PLAYER_GROUND_ORDER_H
#define MARVEL_SOURCE_PLAYER_GROUND_ORDER_H
#include <stdbool.h>
/* Original fictional Player.get_IsOnGround #9438:
   base getter first; only when its actual result is false, obtain
   original Player.get_IsFlying #9497. False function return denotes
   unavailable original operation, not a genuine false getter result. */
typedef bool (*MarvelSourcePlayerGroundRead)(void*,bool*);
static inline bool marvel_source_player_ground_order(void*ctx,
    MarvelSourcePlayerGroundRead base,MarvelSourcePlayerGroundRead flying,bool*out){
 bool value=false;
 if(!out||!base||!base(ctx,&value))return false;
 if(!value&&(!flying||!flying(ctx,&value)))return false;
 *out=value;return true;
}
#endif
