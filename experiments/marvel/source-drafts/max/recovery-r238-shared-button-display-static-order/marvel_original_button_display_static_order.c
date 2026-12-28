#include "marvel_original_button_display_static_order.h"
#define CALL(o,m,...) ((o)->m && (o)->m((o)->ctx,__VA_ARGS__))
/* Original 40-byte FieldRVA #0x3147, signed Int32 MenuButtons values.
 * Not authored data, not enum declaration order, no input dispatch. */
static const int32_t default_order[]={2,4,64,128,256,512,1,8,16,32};
bool marvel_original_button_display_construct_static_order(const MarvelOriginalButtonDisplayStaticOrderOps *o,uint64_t occurrence)
{
    MarvelOriginalAnimatedObjectCall array={0};
    MarvelOriginalAnimatorRef handle=0;
    const int32_t count=(int32_t)(sizeof(default_order)/sizeof(*default_order));
    return o && occurrence && CALL(o,owns_static_constructor,occurrence,14633) &&
        CALL(o,reserve_order_array,occurrence,count,&array) &&
        array.object && array.source_visit && array.source_visit!=occurrence &&
        CALL(o,runtime_field_handle,occurrence,UINT32_C(0x04003147),&handle) && handle &&
        CALL(o,initialize_array,occurrence,&array,handle,default_order,count) &&
        CALL(o,store_default_order_static_field,occurrence,array.object);
}
#undef CALL
