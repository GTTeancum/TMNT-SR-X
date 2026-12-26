#ifndef MARVEL_SCENE_CONSTRUCTOR_ACTIVE_RECEIPT_H
#define MARVEL_SCENE_CONSTRUCTOR_ACTIVE_RECEIPT_H
#include <stdint.h>
#include <stdbool.h>
/* Host-testable value part only; source owner additionally proves same
 * actual room, genuine reader-constructor scope and no fallback. */
static inline bool marvel_scene_constructor_active_receipt(unsigned stores,uint64_t receipt_generation,
    const void*active,const void*room_scene,uint64_t room_generation)
{
 return stores==1&&room_generation&&receipt_generation==room_generation&&room_scene&&active==room_scene;
}
#endif
