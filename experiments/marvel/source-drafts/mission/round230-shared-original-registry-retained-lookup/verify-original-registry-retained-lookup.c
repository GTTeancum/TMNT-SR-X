#include "marvel_original_registry_retained_lookup.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[12];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
static MarvelOriginalGroupGuid g1={0x12345678,23,45,{1,2,3,4,5,6,7,8}},g2={0x87654321,67,89,{8,7,6,5,4,3,2,1}},gzero={0};
static bool sameguid(MarvelOriginalGroupGuid a,MarvelOriginalGroupGuid b){return a.a==b.a&&a.b==b.b&&a.c==b.c&&!memcmp(a.d,b.d,8);}
typedef struct F{char log[32];size_t n,fail,lose;bool own,found,nullactor,nullmap,wrongcast,castnull,nullscene,removed;unsigned writes;MarvelOriginalGroupGuid written;MarvelOriginalRegistryMetadataOps registry;}F;
static bool step(F*f,char c){f->log[f->n++]=c;if(f->n==f->lose)f->own=false;return f->n!=f->fail;}
static bool ownreg(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&eq(r,R(0));}
static bool ownactor(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&eq(r,R(2));}
static bool map(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(0)));*out=f->nullmap?(MarvelOriginalRepresentativeRef){0}:R(1);return step(p,'M');}
static bool count(void*p,MarvelOriginalRepresentativeRef m,int32_t*out){assert(eq(m,R(1)));*out=12;return step(p,'C');}
static bool get(void*p,MarvelOriginalRepresentativeRef m,MarvelOriginalGroupGuid id,bool*found,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(m,R(1))&&sameguid(id,g1));*found=f->found;*out=f->nullactor?(MarvelOriginalRepresentativeRef){0}:R(2);return step(p,'G');}
static bool id(void*p,MarvelOriginalRepresentativeRef a,MarvelOriginalGroupGuid*out){assert(eq(a,R(2)));*out=g1;return step(p,'I');}
static bool remove_key(void*p,MarvelOriginalRepresentativeRef m,MarvelOriginalGroupGuid id,bool*removed,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(m,R(1))&&sameguid(id,g1));*removed=f->removed;*out=R(7);return step(p,'D');}
static bool cast(void*p,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef t,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(t,R(3)));*out=f->wrongcast?R(4):f->castnull?(MarvelOriginalRepresentativeRef){0}:a;return step(p,'T');}
static bool writeid(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalGroupGuid v){F*f=p;assert(eq(r,R(2)));++f->writes;f->written=v;return step(p,'W');}
static bool scene(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(2)));*out=f->nullscene?(MarvelOriginalRepresentativeRef){0}:R(5);return step(p,'S');}
static bool reg(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(eq(r,R(5)));*out=R(0);return step(p,'R');}
static bool register_id(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef a,MarvelOriginalGroupGuid*id){F*f=p;assert(eq(r,R(0))&&eq(a,R(2))&&sameguid(*id,g1)&&sameguid(f->written,g1));*id=g2;return step(p,'A');}
static bool bind(void*p,MarvelOriginalRepresentativeRef r,const MarvelOriginalRegistryMetadataOps**out){F*f=p;assert(eq(r,R(0)));*out=&f->registry;return step(p,'B');}
static bool empty(void*p,MarvelOriginalGroupGuid*out){*out=gzero;return step(p,'E');}
static void reset(F*f){memset(f,0,sizeof *f);f->own=true;f->found=true;f->registry=(MarvelOriginalRegistryMetadataOps){f,ownreg,map,count,get,id,remove_key,cast};}
int main(void){
 F f;reset(&f);MarvelOriginalRepresentativeRef out=R(9),null={0};int32_t n=-1;
 T(marvel_original_registry_object_count(R(0),&f.registry,&n)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&n==12&&!strcmp(f.log,"MC"));
 reset(&f);T(marvel_original_registry_resolve(R(0),&f.registry,g1,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,R(2))&&!strcmp(f.log,"MG"));
 reset(&f);f.found=false;T(marvel_original_registry_resolve(R(0),&f.registry,g1,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,null)&&!strcmp(f.log,"MG"));
 reset(&f);f.nullactor=true;T(marvel_original_registry_resolve(R(0),&f.registry,g1,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,null));
 reset(&f);T(marvel_original_registry_resolve_as(R(0),&f.registry,g1,R(3),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,R(2))&&!strcmp(f.log,"MGT"));
 reset(&f);f.castnull=true;T(marvel_original_registry_resolve_as(R(0),&f.registry,g1,R(3),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,null));
 reset(&f);f.found=false;T(marvel_original_registry_resolve_as(R(0),&f.registry,g1,R(3),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,null)&&!strcmp(f.log,"MGT"));
 reset(&f);f.wrongcast=true;out=R(9);T(marvel_original_registry_resolve_as(R(0),&f.registry,g1,R(3),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&eq(out,R(9)));
 reset(&f);T(marvel_original_registry_unregister(R(0),&f.registry,R(2))==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"MID"));
 reset(&f);f.removed=true;T(marvel_original_registry_unregister(R(0),&f.registry,R(2))==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"MID"));
 reset(&f);f.nullmap=true;T(marvel_original_registry_unregister(R(0),&f.registry,R(2))==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"MI"));
 reset(&f);T(marvel_original_registry_unregister(R(0),&f.registry,null)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"M"));
 MarvelOriginalGameObjectRegistryOps o={&f,ownactor,writeid,scene,reg,register_id,bind,empty};
 reset(&f);T(marvel_original_game_object_register(R(2),&o,g1)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"WSRAW")&&f.writes==2&&sameguid(f.written,g2));
 reset(&f);f.nullscene=true;T(marvel_original_game_object_register(R(2),&o,g1)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"WSW")&&f.writes==2&&sameguid(f.written,g1));
 for(size_t i=1;i<=5;i++){reset(&f);f.fail=i;T(marvel_original_game_object_register(R(2),&o,g1)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);reset(&f);f.lose=i;T(marvel_original_game_object_register(R(2),&o,g1)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);}
 reset(&f);T(marvel_original_game_object_unregister(R(2),&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"SRBMIDEW")&&f.writes==1&&sameguid(f.written,gzero));
 reset(&f);T(marvel_original_game_object_unregister(R(2),&o,false)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"SRBMID")&&!f.writes);
 reset(&f);f.nullscene=true;T(marvel_original_game_object_unregister(R(2),&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"SEW")&&sameguid(f.written,gzero));
 for(size_t i=1;i<=8;i++){reset(&f);f.fail=i;T(marvel_original_game_object_unregister(R(2),&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);reset(&f);f.lose=i;T(marvel_original_game_object_unregister(R(2),&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);}
 reset(&f);f.registry.ctx=NULL;T(marvel_original_game_object_unregister(R(2),&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"SRB"));
 reset(&f);T(marvel_original_game_object_register(R(3),&o,g1)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 printf("PASS %u original retained registry source checks\n",checks);
}
