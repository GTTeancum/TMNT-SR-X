#include "marvel_original_attack_list_lookup.h"
#define GET(name,...) do{if(!p->name||!p->name(p->ctx,__VA_ARGS__))return false;}while(0)
bool marvel_original_attack_list_lookup_predicate(const MOOriginalAttackLookupOps*p,const MOAttackLookupPredicateCall*q,MarvelOriginalStandardAttackRef row,bool*out){
 if(!p||!q||!q->closure||!q->source_visit||!out)return false;
 GET(owns_predicate,q,row);if(!row)return false;
 MarvelOriginalStandardAttackRef actual,captured;bool eq;
 GET(attack_name_virtual,q,row,&actual);GET(read_captured_name,q,&captured);GET(string_equality,actual,captured,&eq);*out=eq;return true;
}
bool marvel_original_attack_list_get_attack(const MOOriginalAttackLookupOps*p,const MOAttackLookupCall*q,MarvelOriginalStandardAttackRef name,MarvelOriginalStandardAttackRef*out){
 if(!p||!q||!q->list||!q->source_visit||!out)return false;
 GET(owns_lookup,q,name);
 MarvelOriginalStandardAttackRef closure,items,predicate,row;
 GET(new_display_class,q,&closure);if(!closure)return false;GET(store_captured_name,closure,name);
 GET(items,q,&items);
 GET(new_predicate,q,closure,11059,&predicate);if(!predicate||!items)return false;
 GET(list_find,q,items,predicate,p,&row);
 if(row)GET(attack_init_virtual,q,row);
 *out=row;return true;
}
#undef GET
