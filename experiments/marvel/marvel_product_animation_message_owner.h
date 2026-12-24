#ifndef MARVEL_PRODUCT_ANIMATION_MESSAGE_OWNER_H
#define MARVEL_PRODUCT_ANIMATION_MESSAGE_OWNER_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct MarvelProductAnimationMessageClass {int32_t source_type;const char *source_class; } MarvelProductAnimationMessageClass;
typedef struct MarvelProductAnimationMessageOwnerOps {
 void *ctx;
 bool (*owns_actual_init_visit)(void*,uint64_t);
 bool (*register_original_factory)(void*,uint64_t,const MarvelProductAnimationMessageClass*,uint64_t*);
 bool (*owns_original_factory)(void*,uint64_t,const MarvelProductAnimationMessageClass*,uint64_t);
 bool (*lock_actual_cache)(void*,uint64_t);
 bool (*unlock_actual_cache)(void*,uint64_t);
 /* Actual native typed class Parse(value.Split(':')), independent caller
  * stable source data carrier. Getter returns actual retained references.
  * No parse stub or string-to-event shortcut for unsupported source data. */
 bool (*construct_parse)(void*,uint64_t,const MarvelProductAnimationMessageClass*,uint64_t,const char*,void**);
 bool (*retain_actual_value)(void*,void*);
 void (*release_actual_value)(void*,void*);
} MarvelProductAnimationMessageOwnerOps;
typedef struct MarvelProductAnimationMessageEntry {int32_t type;char *value;void *data;} MarvelProductAnimationMessageEntry;
typedef struct MarvelProductAnimationMessageOwner {
 const MarvelProductAnimationMessageOwnerOps *ops;
 uint64_t singleton,factory[8];
 MarvelProductAnimationMessageEntry *cache;
 size_t count,capacity;
 bool initialized,failed;
} MarvelProductAnimationMessageOwner;
bool marvel_product_animation_message_init(MarvelProductAnimationMessageOwner*,const MarvelProductAnimationMessageOwnerOps*,uint64_t);
bool marvel_product_animation_message_owns(const MarvelProductAnimationMessageOwner*);
bool marvel_product_animation_message_get(MarvelProductAnimationMessageOwner*,int32_t,const char*,void**);
bool marvel_product_animation_message_clear(MarvelProductAnimationMessageOwner*);
#endif
