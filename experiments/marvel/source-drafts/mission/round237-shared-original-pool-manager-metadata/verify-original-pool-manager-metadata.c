#include "marvel_original_pool_manager_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[24];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char log[64];size_t n,fail,lose;int contexts,locks,enters,exits,index,disposed_at;bool owned,first_editor,second_editor,found,contains,null_first,null_list,null_actor;}F;
static F reset(void){F f={0};f.owned=true;f.found=true;f.contains=true;f.index=-1;f.disposed_at=1;return f;}
static bool step(F*f,char c){f->log[f->n++]=c;if(f->n==f->lose)f->owned=false;return f->n!=f->fail;}
static bool own(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->owned&&eq(r,R(0));}
static bool context(void*p,MarvelOriginalRepresentativeRef*out){F*f=p;*out=R(1+f->contexts++);return step(f,'C');}
static bool editor(void*p,MarvelOriginalRepresentativeRef r,bool*out){F*f=p;assert(eq(r,R(f->contexts)));*out=f->contexts==1?f->first_editor:f->second_editor;return step(f,'E');}
static bool lock(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(0)));*out=R(3+f->locks++);return step(f,'L');}
static bool enter(void*p,MarvelOriginalRepresentativeRef r){F*f=p;assert(eq(r,R(3)));++f->enters;return step(f,'+');}
static bool exitlock(void*p,MarvelOriginalRepresentativeRef r){F*f=p;assert(eq(r,R(2+f->locks)));++f->exits;return step(f,'-');}
static bool pools(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(eq(r,R(0)));*out=R(5);return step(p,'P');}
static bool contains(void*p,MarvelOriginalRepresentativeRef map,MarvelOriginalRepresentativeRef n,bool*out){F*f=p;assert(eq(map,R(5))&&(eq(n,R(6))||!n.object));*out=f->contains;return step(f,'H');}
static bool get(void*p,MarvelOriginalRepresentativeRef map,MarvelOriginalRepresentativeRef n,bool*out,MarvelOriginalRepresentativeRef*list){F*f=p;assert(eq(map,R(5))&&(eq(n,R(6))||!n.object));*out=f->found;*list=f->null_list?(MarvelOriginalRepresentativeRef){0}:R(7);return step(f,'G');}
static bool first(void*p,MarvelOriginalRepresentativeRef list,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(list,R(7)));*out=f->null_first?(MarvelOriginalRepresentativeRef){0}:R(8);return step(f,'F');}
static bool en(void*p,MarvelOriginalRepresentativeRef list,MarvelOriginalRepresentativeRef*out){assert(eq(list,R(7)));*out=R(9);return step(p,'N');}
static bool next(void*p,MarvelOriginalRepresentativeRef r,bool*out){F*f=p;assert(eq(r,R(9)));*out=++f->index<2;return step(f,'n');}
static bool current(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(9))&&f->index>=0&&f->index<2);*out=R(10+f->index);return step(f,'I');}
static bool dispose(void*p,MarvelOriginalRepresentativeRef r){assert(eq(r,R(9)));return step(p,'D');}
static bool actor(void*p,MarvelOriginalRepresentativeRef d,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(d,R(10+f->index)));*out=f->null_actor?(MarvelOriginalRepresentativeRef){0}:R(12+f->index);return step(f,'A');}
static bool disposed(void*p,MarvelOriginalRepresentativeRef r,bool*out){F*f=p;assert(eq(r,R(12+f->index)));*out=f->index==f->disposed_at;return step(f,'d');}
int main(void){
 F f=reset();MarvelOriginalPoolManagerMetadataOps o={&f,own,context,editor,lock,enter,exitlock,pools,contains,get,first,en,next,current,dispose,actor,disposed};bool b=false;MarvelOriginalRepresentativeRef out=R(20),null={0};
 T(marvel_original_pool_manager_has_pool(R(0),&o,R(6),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.log,"PH"));
 f=reset();f.contains=false;T(marvel_original_pool_manager_has_pool(R(0),&o,null,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!b&&!strcmp(f.log,"PH"));
 f=reset();T(marvel_original_pool_manager_peak_object(R(0),&o,R(6),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,R(8))&&!strcmp(f.log,"PGF"));
 f=reset();f.found=false;T(marvel_original_pool_manager_peak_object(R(0),&o,R(6),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,null)&&!strcmp(f.log,"PG"));
 f=reset();f.null_first=true;T(marvel_original_pool_manager_peak_object(R(0),&o,R(6),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,null));
 f=reset();b=true;T(marvel_original_pool_manager_is_pool_object(R(0),&o,R(12),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!b&&!f.n);
 const char*trace="CEL+PGNnIAdnIAdDCEL-";
 f=reset();T(marvel_original_pool_manager_object_available(R(0),&o,R(6),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.log,trace)&&f.enters==1&&f.exits==1&&f.locks==2);
 for(size_t i=1;i<=strlen(trace);i++){f=reset();f.fail=i;b=true;T(marvel_original_pool_manager_object_available(R(0),&o,R(6),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&b&&!strncmp(f.log,trace,i));if(i>7&&i<16)T(f.log[f.n-1]=='D'&&!f.exits);else T(f.n==i);f=reset();f.lose=i;T(marvel_original_pool_manager_object_available(R(0),&o,R(6),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&b&&f.n==i);}
 f=reset();f.found=false;T(marvel_original_pool_manager_object_available(R(0),&o,R(6),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!b&&!strcmp(f.log,"CEL+PGCEL-"));
 f=reset();f.disposed_at=0;T(marvel_original_pool_manager_object_available(R(0),&o,R(6),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.log,"CEL+PGNnIAdDCEL-"));
 f=reset();f.disposed_at=-1;T(marvel_original_pool_manager_object_available(R(0),&o,R(6),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!b&&!strcmp(f.log,"CEL+PGNnIAdnIAdnDCEL-"));
 f=reset();f.first_editor=true;f.second_editor=true;T(marvel_original_pool_manager_object_available(R(0),&o,R(6),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.log,"CEPGNnIAdnIAdDCE")&&!f.locks);
 f=reset();f.first_editor=false;f.second_editor=true;T(marvel_original_pool_manager_object_available(R(0),&o,R(6),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.log,"CEL+PGNnIAdnIAdDCE")&&f.enters==1&&!f.exits);
 f=reset();f.first_editor=true;f.second_editor=false;T(marvel_original_pool_manager_object_available(R(0),&o,R(6),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.log,"CEPGNnIAdnIAdDCEL-")&&!f.enters&&f.exits==1);
 f=reset();f.null_list=true;T(marvel_original_pool_manager_object_available(R(0),&o,R(6),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"CEL+PG")&&!f.exits);
 f=reset();f.null_actor=true;T(marvel_original_pool_manager_object_available(R(0),&o,R(6),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"CEL+PGNnIAD")&&!f.exits);
 f=reset();T(marvel_original_pool_manager_object_available(R(4),&o,R(6),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 printf("PASS %u original pool manager logical metadata checks\n",checks);
}
