#ifndef MARVEL_LOGO_RETIREMENT_FRAME_SCOPE_H
#define MARVEL_LOGO_RETIREMENT_FRAME_SCOPE_H
#include <stdbool.h>
#include <stdint.h>
static inline bool marvel_logo_retirement_frame_scope(uint64_t old,uint64_t frame,uint64_t completed,uint64_t completed_context,uint64_t last,uint64_t last_context,bool actual_worker,bool open_frame,bool outer_lock){
 return old&&frame&&frame==completed&&completed_context==old&&last&&last<=frame&&last_context==old&&actual_worker&&!open_frame&&!outer_lock;
}
#endif
