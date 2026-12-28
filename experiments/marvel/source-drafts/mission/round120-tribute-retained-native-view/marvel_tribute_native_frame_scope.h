#ifndef MARVEL_TRIBUTE_NATIVE_FRAME_SCOPE_H
#define MARVEL_TRIBUTE_NATIVE_FRAME_SCOPE_H
#include <stdbool.h>
#include <stdint.h>
/* Native scalar frame mapping, after independent actual derived source proof. */
static inline bool marvel_tribute_native_frame_scope(unsigned clips,unsigned count,unsigned messages,unsigned first,unsigned clip_count,int source_frame,uint32_t*out){
 if(!out||clips!=1||count!=21||messages||first||clip_count!=21||source_frame<0||source_frame>=21)return false;
 *out=(uint32_t)source_frame;return true;
}
#endif
