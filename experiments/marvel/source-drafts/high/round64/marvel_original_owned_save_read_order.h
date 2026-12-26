#ifndef MARVEL_ORIGINAL_OWNED_SAVE_READ_ORDER_H
#define MARVEL_ORIGINAL_OWNED_SAVE_READ_ORDER_H
#include <stdbool.h>
#include <stdint.h>
static inline bool marvel_original_owned_save_read_player_match(uint8_t stored,unsigned actual){return (unsigned)stored==actual;}
/* #13465 local binary open: FileExists then RequestLoad(false), Read.
 * #432 virtual Reset and PlayerSave.Read #13366; the serialized player byte
 * is compared against THIS source instance. Other actual rows still
 * execute Reset/base prefix, but skip derived tail. #13465 Loaded=result,
 * DoneLoading, final RequestLoad(false) all reached regardless Read result. */
typedef struct MarvelOriginalOwnedSaveReadOrderOps {
 void*ctx;bool(*exists)(void*);bool(*clear_request)(void*);
 bool(*reset)(void*);bool(*base_read)(void*,bool*match);
 bool(*derived_read)(void*);bool(*loaded)(void*,bool);
 bool(*done_loading)(void*);bool(*clear_final)(void*);
} MarvelOriginalOwnedSaveReadOrderOps;
static inline bool marvel_original_owned_save_read_apply(const MarvelOriginalOwnedSaveReadOrderOps*o,bool*result)
{
 if(!o||!o->ctx||!result||!o->reset||!o->base_read||!o->derived_read)return false;
 bool match=false;
 if(!o->reset(o->ctx)||!o->base_read(o->ctx,&match)||(match&&!o->derived_read(o->ctx)))return false;
 *result=match;return true;
}
static inline bool marvel_original_owned_save_read_publish(const MarvelOriginalOwnedSaveReadOrderOps*o,bool result)
{return o&&o->ctx&&o->loaded&&o->done_loading&&o->clear_final&&o->loaded(o->ctx,result)&&o->done_loading(o->ctx)&&o->clear_final(o->ctx);}
static inline bool marvel_original_owned_save_read_order(const MarvelOriginalOwnedSaveReadOrderOps*o,bool*result)
{
 if(!o||!o->ctx||!result||!o->exists||!o->clear_request)return false;
 bool match=false;
 if(!o->exists(o->ctx)||!o->clear_request(o->ctx)||!marvel_original_owned_save_read_apply(o,&match)||
    !marvel_original_owned_save_read_publish(o,match))return false;
 *result=match;return true;
}
#endif
