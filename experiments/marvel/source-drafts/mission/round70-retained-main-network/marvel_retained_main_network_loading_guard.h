#ifndef MARVEL_RETAINED_MAIN_NETWORK_LOADING_GUARD_H
#define MARVEL_RETAINED_MAIN_NETWORK_LOADING_GUARD_H
#include <stdbool.h>
/* Original ParisEngine #20019 get_Loading. Source snapshot must match
 * this exact computed property; stable Main-only is one narrow case. */
static inline bool marvel_original_context_loading_value(bool just_done,bool worker_alive,unsigned state)
{return just_done||worker_alive||(state!=5&&state!=3);}
static inline bool marvel_retained_main_network_loading_guard(bool handed_off,bool postboot_bound,
 bool loaded,bool worker,bool worker_alive,bool just_done,unsigned state,bool reported,bool*out)
{
 if(!out||!handed_off||!postboot_bound||!loaded||worker||worker_alive||just_done||state!=5||
    reported!=marvel_original_context_loading_value(just_done,worker_alive,state))return false;
 *out=reported;return true;
}
#endif
