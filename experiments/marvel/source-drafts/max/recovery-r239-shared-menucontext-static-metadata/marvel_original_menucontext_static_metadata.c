#include "marvel_original_menucontext_static_metadata.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
bool marvel_original_menu_context_construct_static_metadata(const MarvelOriginalMenuContextStaticMetadataOps *o,uint64_t visit)
{
    MarvelOriginalAnimatorRef logger=0;
    return o && visit && CALL(o,owns_static_constructor,visit,13954) &&
        CALL(o,get_current_class_logger,visit,&logger) &&
        CALL(o,store_logger_static_field,visit,logger) &&
        CALL(o,store_empty_pixel_static_field,visit,0);
}
#undef CALL
