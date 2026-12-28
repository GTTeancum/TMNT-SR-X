#include "marvel_original_damage_type_id_lookup.h"
#define GET(name,...) do{if(!p->name||!p->name(p->ctx,__VA_ARGS__))return false;}while(0)
static bool get_list(const MOOriginalDamageTypeLookupOps*p,MarvelOriginalRepresentativeRef*out){MarvelOriginalRepresentativeRef s;GET(game_settings,&s);if(!marvel_original_representative_valid(s))return false;GET(damage_types,s,out);return marvel_original_representative_nullable(*out);}
bool marvel_original_damage_type_id_get(const MOOriginalDamageTypeLookupOps*p,MarvelOriginalRepresentativeRef id,uint64_t visit,MarvelOriginalRepresentativeRef*out){
 if(!p||!p->empty||p->empty->ctx!=p->ctx||!marvel_original_representative_valid(id)||!visit||!out)return false;
 GET(owns_lookup,id,visit);GET(claim_is_empty,id,visit,p->empty);
 bool empty;if(marvel_original_collection_id_is_empty(id,p->empty,&empty)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)return false;
 if(empty){*out=(MarvelOriginalRepresentativeRef){0};return true;}
 int32_t index;GET(read_index,id,&index);
 if(index==-1){for(int32_t i=0;;++i){
  MarvelOriginalRepresentativeRef list,row,name,want;int32_t n;bool eq;
  if(!get_list(p,&list)||!list.object)return false;
  GET(list_count,list,&n);if(n<0)return false;if(i>=n)break;
  if(!get_list(p,&list)||!list.object)return false;
  GET(list_item,list,i,&row);if(!marvel_original_representative_valid(row))return false;
  GET(damage_type_name,row,&name);if(!marvel_original_representative_nullable(name))return false;
  GET(virtual_get_id,id,&want);if(!marvel_original_representative_nullable(want))return false;
  GET(string_equality,name,want,&eq);if(eq)GET(write_index,id,i);
 }}
 GET(read_index,id,&index);if(index==-1){*out=(MarvelOriginalRepresentativeRef){0};return true;}
 MarvelOriginalRepresentativeRef list,row;
 if(!get_list(p,&list))return false;
 GET(read_index,id,&index);if(!list.object)return false;
 GET(list_item,list,index,&row);if(!marvel_original_representative_nullable(row))return false;
 *out=row;return true;
}
#undef GET
