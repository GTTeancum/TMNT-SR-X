#ifndef MARVEL_ORIGINAL_DAMAGE_TYPE_ID_LOOKUP_H
#define MARVEL_ORIGINAL_DAMAGE_TYPE_ID_LOOKUP_H
#include "marvel_original_collection_id.h"
typedef struct {
 void*ctx;
 const MarvelOriginalCollectionIdEmptyOps*empty;
 bool (*owns_lookup)(void*,MarvelOriginalRepresentativeRef,uint64_t);
 bool (*claim_is_empty)(void*,MarvelOriginalRepresentativeRef,uint64_t,const MarvelOriginalCollectionIdEmptyOps*);
 bool (*read_index)(void*,MarvelOriginalRepresentativeRef,int32_t*);
 bool (*write_index)(void*,MarvelOriginalRepresentativeRef,int32_t);
 bool (*game_settings)(void*,MarvelOriginalRepresentativeRef*);
 bool (*damage_types)(void*,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
 bool (*list_count)(void*,MarvelOriginalRepresentativeRef,int32_t*);
 bool (*list_item)(void*,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef*);
 bool (*damage_type_name)(void*,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
 bool (*virtual_get_id)(void*,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
 bool (*string_equality)(void*,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool*);
} MOOriginalDamageTypeLookupOps;
bool marvel_original_damage_type_id_get(const MOOriginalDamageTypeLookupOps*,MarvelOriginalRepresentativeRef,uint64_t,MarvelOriginalRepresentativeRef*);
#endif
