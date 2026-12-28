#include "marvel_original_camblock_flight.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalCamBlock{int token;};static const MarvelOriginalCamBlock self={1};
struct MarvelOriginalGameObject2d{int token;};static const MarvelOriginalGameObject2d obj={1};
struct MarvelOriginalInFlightSet{int token;};static const MarvelOriginalInFlightSet list={1};
typedef struct F{char trace[32];size_t n,fail;int32_t first_hash,actual_hash,expected_hash;unsigned ids,hashes,removed,reads;bool contains,remove_result,null_list;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
static bool id(void*v,const MarvelOriginalGameObject2d*p,MarvelOriginalWaveMemberGuid*out){F*f=v;assert(p==&obj);if(!visit(f,'i'))return false;memset(out,0,sizeof *out);out->bytes[0]=(uint8_t)++f->ids;return true;}
static bool hash(void*v,MarvelOriginalWaveMemberGuid id,int32_t*out){F*f=v;assert(id.bytes[0]==f->hashes+2);if(!visit(f,'h'))return false;*out=f->hashes++?f->actual_hash:f->first_hash;return true;}
static bool get_list(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalInFlightSet**out){F*f=v;assert(s==&self);if(!visit(f,'l'))return false;++f->reads;*out=f->null_list?NULL:&list;return true;}
static bool contains(void*v,const MarvelOriginalInFlightSet*l,int32_t key,bool*out){F*f=v;assert(l==&list&&key==f->expected_hash&&f->reads==1);if(!visit(f,'c'))return false;*out=f->contains;return true;}
static bool remove_item(void*v,const MarvelOriginalInFlightSet*l,int32_t key,bool*out){F*f=v;assert(l==&list&&key==f->expected_hash&&f->reads==2);if(!visit(f,'r'))return false;++f->removed;*out=f->remove_result;return true;}
static const MarvelOriginalCamBlockFlightLifecycleOps ops={.flight={.get_in_flight_set=get_list},.get_object_id=id,.source_guid_get_hash_code=hash,.list_contains=contains,.list_remove=remove_item};
static unsigned checks;
static void expect(F f,const MarvelOriginalGameObject2d*p,const char*trace,bool ok,unsigned removed){assert(marvel_original_camblock_on_enemy_finished_flying(&ops,&f,&self,p)==ok);assert(!strcmp(f.trace,trace)&&f.removed==removed);++checks;}
int main(void){
    const char*full="iihihlclr";
    F f={.first_hash=7,.actual_hash=-31,.expected_hash=-31,.contains=true,.remove_result=true};
    expect(f,&obj,full,true,1);
    f.remove_result=false;expect(f,&obj,full,true,1);
    f.actual_hash=f.expected_hash=0;expect(f,&obj,full,true,1);
    expect(f,NULL,"",true,0);
    f.contains=false;expect(f,&obj,"iihihlc",true,0);
    f.first_hash=0;expect(f,&obj,"iih",true,0);
    f.first_hash=-1;f.null_list=true;expect(f,&obj,"iihihl",false,0);
    f.null_list=false;f.contains=true;
    for(size_t i=1;i<=strlen(full);++i){char p[32]={0};memcpy(p,full,i);f.fail=i;expect(f,&obj,p,false,0);}
    assert(marvel_original_camblock_on_enemy_finished_flying(NULL,NULL,&self,NULL));++checks;
    printf("PASS %u shared finished-flying checks\n",checks);return 0;
}
