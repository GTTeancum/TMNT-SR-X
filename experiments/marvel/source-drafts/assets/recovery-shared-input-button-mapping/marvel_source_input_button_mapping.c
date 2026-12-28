#include "marvel_source_input_button_mapping.h"

/* #12072/#12073 exact inverse switch cases; same static enum relation,
 * original directional virtual/composite buttons 25..27 are not mapped. */
static const int32_t fna_by_paris[]={
    4096,8192,16384,32768,16,32,256,512,8388608,4194304,64,128,
    2048,268435456,536870912,2097152,1073741824,16777216,33554432,
    134217728,67108864,1,2,4,8
};
int32_t marvel_source_fna_button_to_paris(int32_t button)
{
    for (unsigned i=0;i<sizeof fna_by_paris/sizeof fna_by_paris[0];++i)
        if (button==fna_by_paris[i]) return (int32_t)i;
    return 28;
}
int32_t marvel_source_paris_button_to_fna(int32_t button)
{
    if (button<0 || (unsigned)button>=sizeof fna_by_paris/sizeof fna_by_paris[0]) return 0;
    return fna_by_paris[button];
}
/* #12074, #11792, #12077/#12078 original source enum comparisons. */
bool marvel_source_paris_is_directional_button(int32_t b) {return b>=25&&b<=27;}
bool marvel_source_paris_is_axis(int32_t b) {return (b>=8&&b<=9)||(b>=13&&b<=20);}
bool marvel_source_input_type_is_controller(int32_t t) {return t>=0&&t<=5;}

static const MarvelSourceInputScalarOps *scalar_ops(const MarvelSourceInputButtonMappingOps *ops)
{
    if (!ops || !ops->bindings || !ops->bindings->owner || !ops->bindings->owner->lifecycle)
        return 0;
    return ops->bindings->owner->lifecycle->scalar;
}

/* #12075: GetButtonType on actual Singleton, IsJapanese on original receiver
 * (not necessarily same ref). Always visits Japanese getter even on styles
 * that swap independently of its setting. */
bool marvel_source_input_manager_should_swap(const MarvelSourceInputButtonMappingOps *ops,
                                             const MarvelSourceInputManager *manager,
                                             int32_t type,bool *out)
{
    const MarvelSourceInputScalarOps *s=scalar_ops(ops);
    const MarvelSourceInputManager *singleton=0;
    int32_t button_type;
    bool japanese;
    if (!s||!manager||!out||!ops->bindings->owner->get_manager_singleton||
        !ops->bindings->owner->get_manager_singleton(s->ctx,&singleton)||!singleton||
        !ops->bindings->get_button_type||
        !ops->bindings->get_button_type(s->ctx,singleton,type,&button_type)||
        !ops->get_is_japanese||!ops->get_is_japanese(s->ctx,manager,&japanese))
        return false;
    *out=(japanese&&(button_type>=1&&button_type<=3))||(button_type>=5&&button_type<=8);
    return true;
}

/* #12076 always visits ShouldSwap before testing exact Paris A0/B1. */
bool marvel_source_input_manager_apply_swap(const MarvelSourceInputButtonMappingOps *ops,
                                            const MarvelSourceInputManager *manager,
                                            int32_t type,int32_t id,int32_t *out)
{
    bool swap;
    if (!out||!marvel_source_input_manager_should_swap(ops,manager,type,&swap))return false;
    *out=swap&&(id==0||id==1)?1-id:id;
    return true;
}

/* #11956 original row InputID then SwapAandB then (if true) first singleton
 * as ApplySwap receiver; ShouldSwap inside reads a second singleton. This
 * is metadata/enum mapping only; no input query or action dispatch. */
bool marvel_source_input_data_get_preswapped_id(const MarvelSourceInputButtonMappingOps *ops,
                                               const MarvelSourceDirectionInputData *data,
                                               int32_t type,int32_t *out)
{
    const MarvelSourceInputScalarOps *s=scalar_ops(ops);
    const MarvelSourceInputManager *manager=0;
    int32_t id;
    bool swap;
    if (!s||!data||!out||!ops->edges||ops->edges->owner!=ops->bindings->owner||
        !ops->edges->get_input_id||!ops->edges->get_input_id(s->ctx,data,&id)||
        !ops->get_swap_a_and_b||!ops->get_swap_a_and_b(s->ctx,data,&swap))
        return false;
    if (!swap) {*out=id;return true;}
    if (!ops->bindings->owner->get_manager_singleton||
        !ops->bindings->owner->get_manager_singleton(s->ctx,&manager)||!manager)
        return false;
    return marvel_source_input_manager_apply_swap(ops,manager,type,id,out);
}
