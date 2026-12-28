#ifndef MARVEL_ORIGINAL_ATTACK_LIST_LOOKUP_H
#define MARVEL_ORIGINAL_ATTACK_LIST_LOOKUP_H
#include "marvel_original_standard_attack.h"
typedef struct {MarvelOriginalStandardAttackRef list;uint64_t source_visit;} MOAttackLookupCall;
typedef struct {MarvelOriginalStandardAttackRef closure;uint64_t source_visit;} MOAttackLookupPredicateCall;
typedef struct MOOriginalAttackLookupOps MOOriginalAttackLookupOps;
struct MOOriginalAttackLookupOps {
 void*ctx;
 bool (*owns_lookup)(void*,const MOAttackLookupCall*,MarvelOriginalStandardAttackRef name);
 bool (*new_display_class)(void*,const MOAttackLookupCall*,MarvelOriginalStandardAttackRef*);
 bool (*store_captured_name)(void*,MarvelOriginalStandardAttackRef,MarvelOriginalStandardAttackRef);
 bool (*items)(void*,const MOAttackLookupCall*,MarvelOriginalStandardAttackRef*);
 bool (*new_predicate)(void*,const MOAttackLookupCall*,MarvelOriginalStandardAttackRef,unsigned,MarvelOriginalStandardAttackRef*);
 bool (*list_find)(void*,const MOAttackLookupCall*,MarvelOriginalStandardAttackRef,MarvelOriginalStandardAttackRef,const MOOriginalAttackLookupOps*,MarvelOriginalStandardAttackRef*);
 bool (*attack_init_virtual)(void*,const MOAttackLookupCall*,MarvelOriginalStandardAttackRef);
 bool (*owns_predicate)(void*,const MOAttackLookupPredicateCall*,MarvelOriginalStandardAttackRef);
 bool (*attack_name_virtual)(void*,const MOAttackLookupPredicateCall*,MarvelOriginalStandardAttackRef,MarvelOriginalStandardAttackRef*);
 bool (*read_captured_name)(void*,const MOAttackLookupPredicateCall*,MarvelOriginalStandardAttackRef*);
 bool (*string_equality)(void*,MarvelOriginalStandardAttackRef,MarvelOriginalStandardAttackRef,bool*);
};
bool marvel_original_attack_list_lookup_predicate(const MOOriginalAttackLookupOps*,const MOAttackLookupPredicateCall*,MarvelOriginalStandardAttackRef,bool*);
bool marvel_original_attack_list_get_attack(const MOOriginalAttackLookupOps*,const MOAttackLookupCall*,MarvelOriginalStandardAttackRef,MarvelOriginalStandardAttackRef*);
#endif
