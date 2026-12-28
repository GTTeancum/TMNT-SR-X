#ifndef MARVEL_ORIGINAL_MENUCONTEXT_STATIC_METADATA_H
#define MARVEL_ORIGINAL_MENUCONTEXT_STATIC_METADATA_H
#include "marvel_original_animator_play_request.h"

/* Actual original #13954 MenuContext class static constructor logical
 * references only. No logger I/O, asset/texture creation, UI or native. */
typedef struct MarvelOriginalMenuContextStaticMetadataOps {
    void *ctx;
    bool (*owns_static_constructor)(void *,uint64_t,unsigned);
    /* Actual NLog.LogManager.GetCurrentClassLogger source call in this
     * declaring class/occurrence. Do not infer logger name or fabricate
     * a logger; genuine returned typed ref (nullable) from provider. */
    bool (*get_current_class_logger)(void *,uint64_t,MarvelOriginalAnimatorRef *);
    bool (*store_logger_static_field)(void *,uint64_t,MarvelOriginalAnimatorRef);
    bool (*store_empty_pixel_static_field)(void *,uint64_t,MarvelOriginalAnimatorRef);
} MarvelOriginalMenuContextStaticMetadataOps;
bool marvel_original_menu_context_construct_static_metadata(const MarvelOriginalMenuContextStaticMetadataOps *,uint64_t);
#endif
