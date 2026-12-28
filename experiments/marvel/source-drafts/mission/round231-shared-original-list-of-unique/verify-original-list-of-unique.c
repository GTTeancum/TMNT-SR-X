#include "marvel_original_list_of_unique.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[24];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char log[32];size_t n,fail,lose;bool own,contains,remove_result,add_result,bad_item;int lists,presents,add_calls,remove_calls;int32_t index;}F;
static F reset(void){F f={0};f.own=true;return f;}
static bool step(F*f,char c){f->log[f->n++]=c;if(f->n==f->lose)f->own=false;return f->n!=f->fail;}
static bool owned(void*p,const MarvelOriginalListOfUniqueRef*r){return ((F*)p)->own&&same(r->collection,R(0))&&same(r->element_type,R(1));}
static bool own_ctor(void*p,const MarvelOriginalListOfUniqueRef*r,MarvelOriginalRepresentativeRef occ){return owned(p,r)&&same(occ,R(2));}
static bool own_value(void*p,const MarvelOriginalListOfUniqueRef*r,MarvelOriginalCollectionValue v){return owned(p,r)&&(same(v.token,R(3))||same(v.token,R(4)));}
static bool newlist(void*p,MarvelOriginalRepresentativeRef t,MarvelOriginalRepresentativeRef*out){assert(same(t,R(1)));*out=R(5);return step(p,'l');}
static bool newset(void*p,MarvelOriginalRepresentativeRef t,MarvelOriginalRepresentativeRef*out){assert(same(t,R(1)));*out=R(6);return step(p,'h');}
static bool wlist(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(same(r,R(0))&&same(v,R(5)));return step(p,'L');}
static bool wset(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(same(r,R(0))&&same(v,R(6)));return step(p,'H');}
static bool base(void*p,MarvelOriginalRepresentativeRef r){assert(same(r,R(0)));return step(p,'B');}
static bool list(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(same(r,R(0)));*out=R(7+f->lists++);return step(p,'l');}
static bool present(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(same(r,R(0)));*out=R(11+f->presents++);return step(p,'p');}
static bool item(void*p,MarvelOriginalRepresentativeRef r,int32_t i,MarvelOriginalCollectionValue*out){F*f=p;assert(same(r,R(6+f->lists)));f->index=i;out->token=R(f->bad_item?9:4);return step(p,'I')&&i>=0;}
static bool count(void*p,MarvelOriginalRepresentativeRef r,int32_t*out){F*f=p;assert(same(r,R(6+f->lists)));*out=7;return step(p,'C');}
static bool lclear(void*p,MarvelOriginalRepresentativeRef r){F*f=p;assert(same(r,R(6+f->lists)));return step(p,'X');}
static bool pclear(void*p,MarvelOriginalRepresentativeRef r){F*f=p;assert(same(r,R(10+f->presents)));return step(p,'Y');}
static bool contains(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalCollectionValue v,bool*out){F*f=p;assert(same(r,R(10+f->presents))&&(same(v.token,R(3))||same(v.token,R(4))));*out=f->contains;return step(p,'?');}
static bool add(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalCollectionValue v){F*f=p;assert(same(r,R(6+f->lists))&&(same(v.token,R(3))||same(v.token,R(4))));++f->add_calls;return step(p,'A');}
static bool insert(void*p,MarvelOriginalRepresentativeRef r,int32_t i,MarvelOriginalCollectionValue v){F*f=p;assert(same(r,R(6+f->lists))&&i==0&&(same(v.token,R(3))||same(v.token,R(4))));++f->add_calls;return step(p,'I');}
static bool listremove(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalCollectionValue v,bool*out){F*f=p;assert(same(r,R(6+f->lists))&&(same(v.token,R(3))||same(v.token,R(4))));*out=f->remove_result;++f->remove_calls;return step(p,'R');}
static bool padd(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalCollectionValue v,bool*out){F*f=p;assert(same(r,R(10+f->presents))&&(same(v.token,R(3))||same(v.token,R(4))));*out=f->add_result;return step(p,'+');}
static bool premove(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalCollectionValue v,bool*out){F*f=p;assert(same(r,R(10+f->presents))&&(same(v.token,R(3))||same(v.token,R(4))));*out=f->remove_result;return step(p,'-');}
int main(void){
 F f=reset();MarvelOriginalListOfUniqueRef r={R(0),R(1)};MarvelOriginalListOfUniqueCtorOps c={&f,own_ctor,newlist,wlist,newset,wset,base};
 T(marvel_original_list_of_unique_construct(&r,R(2),&c)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"lLhHB"));
 for(size_t i=1;i<=5;i++){f=reset();f.fail=i;T(marvel_original_list_of_unique_construct(&r,R(2),&c)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);f=reset();f.lose=i;T(marvel_original_list_of_unique_construct(&r,R(2),&c)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);}
 MarvelOriginalListOfUniqueOps o={&f,owned,own_value,list,present,item,count,lclear,pclear,contains,add,insert,listremove,padd,premove};
 MarvelOriginalCollectionValue v={R(3)},typed_null={R(4)},out={R(23)};int32_t n=0;
 f=reset();T(marvel_original_list_of_unique_get_item(&r,&o,5,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&same(out.token,R(4))&&f.index==5&&!strcmp(f.log,"lI"));
 f=reset();out.token=R(23);T(marvel_original_list_of_unique_get_item(&r,&o,-1,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&same(out.token,R(23))&&f.index==-1&&!strcmp(f.log,"lI"));
 f=reset();f.bad_item=true;T(marvel_original_list_of_unique_get_item(&r,&o,0,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&same(out.token,R(23)));
 f=reset();T(marvel_original_list_of_unique_get_count(&r,&o,&n)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&n==7&&!strcmp(f.log,"lC"));
 f=reset();T(marvel_original_list_of_unique_clear(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"lXpY"));
 f=reset();T(marvel_original_list_of_unique_add(&r,&o,v)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"p?lAp+")&&f.add_calls==1&&f.presents==2);
 f=reset();f.contains=true;T(marvel_original_list_of_unique_add(&r,&o,v)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"p?")&&!f.add_calls);
 f=reset();T(marvel_original_list_of_unique_add(&r,&o,typed_null)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"p?lAp+"));
 f=reset();T(marvel_original_list_of_unique_remove(&r,&o,v)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"p?")&&!f.remove_calls);
 f=reset();f.contains=true;T(marvel_original_list_of_unique_remove(&r,&o,v)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"p?lRp-")&&f.remove_calls==1);
 f=reset();T(marvel_original_list_of_unique_push_front(&r,&o,v)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"p?lIp+"));
 f=reset();f.contains=true;const char*full="p?lRp-lIp+";T(marvel_original_list_of_unique_push_front(&r,&o,v)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,full)&&f.remove_calls==1&&f.add_calls==1&&f.lists==2&&f.presents==3);
 for(size_t i=1;i<=strlen(full);i++){f=reset();f.contains=true;f.fail=i;T(marvel_original_list_of_unique_push_front(&r,&o,v)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i&&!strncmp(f.log,full,i));f=reset();f.contains=true;f.lose=i;T(marvel_original_list_of_unique_push_front(&r,&o,v)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i&&!strncmp(f.log,full,i));}
 for(size_t i=1;i<=4;i++){f=reset();f.fail=i;T(marvel_original_list_of_unique_clear(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);}
 f=reset();v.token=R(23);T(marvel_original_list_of_unique_add(&r,&o,v)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 f=reset();r.element_type.lifetime++;T(marvel_original_list_of_unique_get_count(&r,&o,&n)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);r.element_type=R(1);
 f=reset();T(marvel_original_list_of_unique_construct(&r,R(3),&c)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 printf("PASS %u original generic ListOfUnique source checks\n",checks);
}
