#ifndef MARVEL_ORIGINAL_STAGE_LIST_SETUP_H
#define MARVEL_ORIGINAL_STAGE_LIST_SETUP_H
#include "marvel_original_stage_list_lookup.h"
#include "marvel_original_stage_metadata.h"
#include "marvel_original_game_stage_data_lifecycle.h"
typedef struct MarvelOriginalStageListSetupOps {
    MarvelOriginalStageListLookupOps lookup;
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*get_is_debug_only)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*remove_at)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*stage_init)(void *,MarvelOriginalRepresentativeRef);
    bool (*stage_setup)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalStageListSetupOps;
typedef struct MarvelOriginalStageListRowCalls {
    void *ctx;
    bool (*get_is_debug_only)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*stage_init)(void *,MarvelOriginalRepresentativeRef);
    bool (*stage_setup)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalStageListRowCalls;
#define MSLS_CALL(op,...) (o->op&&o->op(o->lookup.ctx,__VA_ARGS__)&&marvel_original_stage_list_owned(owner,&o->lookup))
#define MSLS_LOOK(op,...) (o->lookup.op&&o->lookup.op(o->lookup.ctx,__VA_ARGS__)&&marvel_original_stage_list_owned(owner,&o->lookup))
#define MSLS_ROW(op,...) (calls->op&&calls->op(calls->ctx,__VA_ARGS__)&&marvel_original_stage_list_owned(owner,&o->lookup))
static inline bool marvel_original_stage_list_setup_items(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListSetupOps *o,MarvelOriginalRepresentativeRef *list)
{
    *list=(MarvelOriginalRepresentativeRef){0};return MSLS_LOOK(get_items,owner,list)&&marvel_original_representative_valid(*list);
}
static inline bool marvel_original_stage_list_setup_count(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListSetupOps *o,int32_t *count)
{
    MarvelOriginalRepresentativeRef list={0};return marvel_original_stage_list_setup_items(owner,o,&list)&&MSLS_CALL(get_count,list,count)&&*count>=0;
}
static inline bool marvel_original_stage_list_setup_item(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListSetupOps *o,int32_t index,MarvelOriginalRepresentativeRef *stage)
{
    MarvelOriginalRepresentativeRef list={0};return marvel_original_stage_list_setup_items(owner,o,&list)&&MSLS_CALL(get_item,list,index,stage)&&marvel_original_representative_valid(*stage);
}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_list_setup_source(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListSetupOps *o,const MarvelOriginalStageListRowCalls *calls)
{
    if(!o||!calls||!marvel_original_stage_list_owned(owner,&o->lookup))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    int32_t count;
    if(!marvel_original_stage_list_setup_count(owner,o,&count))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(int32_t i=count-1;i>=0;--i){
        MarvelOriginalRepresentativeRef stage={0};bool debug;
        if(!marvel_original_stage_list_setup_item(owner,o,i,&stage)||!MSLS_ROW(get_is_debug_only,stage,&debug))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(debug){MarvelOriginalRepresentativeRef list={0};if(!marvel_original_stage_list_setup_items(owner,o,&list)||!MSLS_CALL(remove_at,list,i))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;}
    }
    MarvelOriginalRepresentativeRef list={0},e={0};bool complete=false;
    if(!marvel_original_stage_list_setup_items(owner,o,&list)||!o->lookup.dispose||!MSLS_LOOK(get_enumerator,list,&e)||!marvel_original_representative_valid(e))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(;;){
        bool more;MarvelOriginalRepresentativeRef stage={0};
        if(!MSLS_LOOK(move_next,e,&more))break;
        if(!more){complete=true;break;}
        if(!MSLS_LOOK(get_current,e,&stage)||!marvel_original_representative_valid(stage)||!MSLS_ROW(stage_init,stage))break;
    }
    if(!marvel_original_stage_list_owned(owner,&o->lookup)||!MSLS_LOOK(dispose,e)||!complete)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(int32_t i=0;;++i){
        MarvelOriginalRepresentativeRef stage={0};
        if(!marvel_original_stage_list_setup_count(owner,o,&count))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(i>=count)break;
        if(!marvel_original_stage_list_setup_item(owner,o,i,&stage)||!MSLS_ROW(stage_setup,stage))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_list_setup(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListSetupOps *o)
{
    if(!o)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalStageListRowCalls calls={o->lookup.ctx,o->get_is_debug_only,o->stage_init,o->stage_setup};
    return marvel_original_stage_list_setup_source(owner,o,&calls);
}
typedef enum MarvelOriginalStageRowTarget {MARVEL_ORIGINAL_STAGE_ROW_BASE,MARVEL_ORIGINAL_STAGE_ROW_GAME} MarvelOriginalStageRowTarget;
typedef struct MarvelOriginalStageListVirtualRowsOps {
    const MarvelOriginalStageMetadataOps *metadata;
    const MarvelOriginalGameStageDataLifecycleOps *derived;
    bool (*resolve_init_target)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalStageRowTarget *);
    bool (*resolve_setup_target)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalStageRowTarget *);
} MarvelOriginalStageListVirtualRowsOps;
static inline bool marvel_original_stage_list_row_debug(void *v,MarvelOriginalRepresentativeRef stage,bool *out)
{
    const MarvelOriginalStageListVirtualRowsOps *r=v;
    return marvel_original_stage_data_is_debug_only(stage,r->metadata,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline bool marvel_original_stage_list_row_init(void *v,MarvelOriginalRepresentativeRef stage)
{
    const MarvelOriginalStageListVirtualRowsOps *r=v;const MarvelOriginalStageDataLifecycleOps *base=&r->metadata->lifecycle;MarvelOriginalStageRowTarget target;
    if(!marvel_original_stage_data_owned(stage,base)||!r->resolve_init_target||!r->resolve_init_target(base->ctx,stage,&target)||!marvel_original_stage_data_owned(stage,base))return false;
    if(target==MARVEL_ORIGINAL_STAGE_ROW_BASE)return marvel_original_stage_data_init(stage,base)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    if(target==MARVEL_ORIGINAL_STAGE_ROW_GAME&&r->derived&&r->derived->base==base)return marvel_original_game_stage_data_init(stage,r->derived)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    return false;
}
static inline bool marvel_original_stage_list_row_setup(void *v,MarvelOriginalRepresentativeRef stage)
{
    const MarvelOriginalStageListVirtualRowsOps *r=v;const MarvelOriginalStageDataLifecycleOps *base=&r->metadata->lifecycle;MarvelOriginalStageRowTarget target;
    if(!marvel_original_stage_data_owned(stage,base)||!r->resolve_setup_target||!r->resolve_setup_target(base->ctx,stage,&target)||!marvel_original_stage_data_owned(stage,base))return false;
    if(target==MARVEL_ORIGINAL_STAGE_ROW_BASE)return marvel_original_stage_data_setup(stage,base)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    if(target==MARVEL_ORIGINAL_STAGE_ROW_GAME&&r->derived&&r->derived->base==base)return marvel_original_game_stage_data_setup(stage,r->derived)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    return false;
}
static inline MarvelOriginalRepresentativeResult marvel_original_stage_list_setup_composed(MarvelOriginalRepresentativeRef owner,const MarvelOriginalStageListSetupOps *o,const MarvelOriginalStageListVirtualRowsOps *rows)
{
    if(!o||!rows||!rows->metadata||o->lookup.ctx!=rows->metadata->lifecycle.ctx||!rows->metadata->lifecycle.owns_stage||!rows->resolve_init_target||!rows->resolve_setup_target||!marvel_original_stage_list_owned(owner,&o->lookup))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(rows->derived&&rows->derived->base!=&rows->metadata->lifecycle)return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const MarvelOriginalStageListRowCalls calls={(void*)rows,marvel_original_stage_list_row_debug,marvel_original_stage_list_row_init,marvel_original_stage_list_row_setup};
    return marvel_original_stage_list_setup_source(owner,o,&calls);
}
#undef MSLS_ROW
#undef MSLS_LOOK
#undef MSLS_CALL
#endif
