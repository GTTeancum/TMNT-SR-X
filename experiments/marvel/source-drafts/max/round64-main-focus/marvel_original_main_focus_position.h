#ifndef MARVEL_ORIGINAL_MAIN_FOCUS_POSITION_H
#define MARVEL_ORIGINAL_MAIN_FOCUS_POSITION_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* #15442 actual non-dropdown and no-scroll-art source branch.
 * Current source items copied in actual original list order; no selection
 * is advanced, accepted, reset or synthesized. */
enum {MARVEL_MAIN_FOCUS_MAX_ITEMS=30};
typedef struct MarvelOriginalMainFocusPosition {
 float items[MARVEL_MAIN_FOCUS_MAX_ITEMS][2],arrow_down[2],arrow_up[2],cursor[2];
} MarvelOriginalMainFocusPosition;
bool marvel_original_main_focus_position(const bool*,size_t,int32_t,int32_t,int32_t,const float[2],const float[2],const float[2],const float[2],MarvelOriginalMainFocusPosition*);
#endif
