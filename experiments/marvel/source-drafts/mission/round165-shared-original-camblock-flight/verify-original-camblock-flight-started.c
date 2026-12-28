#include "marvel_original_camblock_flight.h"
#include <assert.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define O(T,n) struct T{int token;};static const T n={1}
O(MarvelOriginalCamBlock,self);O(MarvelOriginalGameObject2d,obj);O(MarvelOriginalInFlightSet,list);O(MarvelOriginalSourceRandom,rng);
typedef struct F{char trace[64];size_t n,fail;int32_t first_hash,actual_hash;float first_max,first_min,second_max,second_min,scaled;unsigned ids,hashes,reads,maxes,mins,added,writes;bool contains,null_random;float written;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
static bool id(void*v,const MarvelOriginalGameObject2d*p,MarvelOriginalWaveMemberGuid*out){F*f=v;assert(p==&obj);if(!visit(f,'i'))return false;memset(out,0,sizeof *out);out->bytes[0]=(uint8_t)++f->ids;return true;}
static bool hash(void*v,MarvelOriginalWaveMemberGuid id,int32_t*out){F*f=v;assert(id.bytes[0]==f->hashes+2);if(!visit(f,'h'))return false;*out=f->hashes++?f->actual_hash:f->first_hash;return true;}
static bool get_list(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalInFlightSet**out){F*f=v;assert(s==&self);if(!visit(f,'l'))return false;++f->reads;*out=&list;return true;}
static bool contains(void*v,const MarvelOriginalInFlightSet*l,int32_t key,bool*out){F*f=v;assert(l==&list&&key==f->actual_hash&&f->reads==1);if(!visit(f,'c'))return false;*out=f->contains;return true;}
static bool add(void*v,const MarvelOriginalInFlightSet*l,int32_t key){F*f=v;assert(l==&list&&key==f->actual_hash&&f->reads==2);if(!visit(f,'A'))return false;++f->added;return true;}
static bool get_max(void*v,const MarvelOriginalCamBlock*s,float*out){F*f=v;assert(s==&self);if(!visit(f,'M'))return false;*out=f->maxes++?f->second_max:f->first_max;return true;}
static bool get_min(void*v,const MarvelOriginalCamBlock*s,float*out){F*f=v;assert(s==&self);if(!visit(f,'m'))return false;*out=f->mins++?f->second_min:f->first_min;return true;}
static bool new_random(void*v,const MarvelOriginalSourceRandom**out){F*f=v;if(!visit(f,'R'))return false;*out=f->null_random?NULL:&rng;return true;}
static bool next_double(void*v,const MarvelOriginalSourceRandom*r,double*out){F*f=v;assert(r==&rng);if(!visit(f,'d'))return false;*out=0.25;return true;}
static bool scale(void*v,double sample,float max,float min,float*out){F*f=v;assert(sample==0.25&&max==f->second_max&&min==f->second_min);if(!visit(f,'S'))return false;*out=f->scaled;return true;}
static bool write_timer(void*v,const MarvelOriginalCamBlock*s,float timer){F*f=v;assert(s==&self);if(!visit(f,'W'))return false;++f->writes;f->written=timer;return true;}
static const MarvelOriginalCamBlockFlightStartOps ops={.lifecycle={.flight={.get_in_flight_set=get_list},.get_object_id=id,.source_guid_get_hash_code=hash,.list_contains=contains},.list_add=add,.get_max_flight_delay=get_max,.get_min_flight_delay=get_min,.new_source_random=new_random,.source_random_next_double=next_double,.source_delay_scale=scale,.write_allowed_to_fly_timer=write_timer};
static unsigned checks;
static void expect(F f,const MarvelOriginalGameObject2d*p,const char*trace,bool ok,unsigned add_count,unsigned writes,float written){assert(marvel_original_camblock_on_enemy_started_flying(&ops,&f,&self,p)==ok);assert(!strcmp(f.trace,trace)&&f.added==add_count&&f.writes==writes);if(writes)assert(f.written==written);++checks;}
int main(void){
    const char*full="iihihlclAMmRdMmSW";
    F f={.first_hash=7,.actual_hash=0,.first_max=5.0f,.first_min=4.0f,.second_max=12.0f,.second_min=2.0f,.scaled=2.5f};
    expect(f,&obj,full,true,1,1,2.5f);
    f.first_max=4.0f;expect(f,&obj,"iihihlclAMmMW",true,1,1,12.0f);
    f.first_max=NAN;expect(f,&obj,"iihihlclAMmMW",true,1,1,12.0f);
    f.first_max=5.0f;f.first_min=NAN;expect(f,&obj,"iihihlclAMmMW",true,1,1,12.0f);
    f.first_min=4.0f;f.contains=true;expect(f,&obj,"iihihlc",true,0,0,0);
    f.contains=false;f.first_hash=0;expect(f,&obj,"iih",true,0,0,0);
    expect(f,NULL,"",true,0,0,0);
    f.first_hash=7;f.null_random=true;expect(f,&obj,"iihihlclAMmR",false,1,0,0);
    f.null_random=false;
    for(size_t i=1;i<=strlen(full);++i){char p[64]={0};memcpy(p,full,i);f.fail=i;unsigned n=0;for(size_t j=0;j+1<i;++j)n+=full[j]=='A';expect(f,&obj,p,false,n,0,0);}
    assert(marvel_original_camblock_on_enemy_started_flying(NULL,NULL,&self,NULL));++checks;
    printf("PASS %u shared started-flying checks\n",checks);return 0;
}
