#include "marvel_original_camblock_role.h"
#include "marvel_original_geometry.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalCamBlock{int token;};static MarvelOriginalCamBlock self={1};
struct MarvelOriginalNetworkManager{int token;};static const MarvelOriginalNetworkManager managers[2]={{1},{2}};
struct MarvelOriginalSourceFSM{int token;};static MarvelOriginalSourceFSM fsm={1};
typedef struct F{char trace[16];size_t n,fail;unsigned reads;bool connected,host,null_first,null_second,idle,null_fsm;int32_t base_role;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
static bool manager(void*v,const MarvelOriginalNetworkManager**out){F*f=v;if(!visit(f,'M'))return false;assert(f->reads<2);unsigned i=f->reads++;*out=(i==0?f->null_first:f->null_second)?NULL:&managers[i];return true;}
static bool host(void*v,const MarvelOriginalNetworkManager*p,bool*out){F*f=v;assert(p==&managers[f->reads-1]);if(!visit(f,'H'))return false;*out=f->host;return true;}
static bool connected(void*v,const MarvelOriginalNetworkManager*p,bool*out){F*f=v;assert(p==&managers[0]&&f->reads==1);if(!visit(f,'C'))return false;*out=f->connected;return true;}
static bool base(void*v,const MarvelOriginalCamBlock*s,int32_t*out){F*f=v;assert(s==&self);if(!visit(f,'B'))return false;*out=f->base_role;return true;}
static bool get_fsm(void*v,MarvelOriginalCamBlock*s,MarvelOriginalSourceFSM**out){F*f=v;assert(s==&self);if(!visit(f,'F'))return false;*out=f->null_fsm?NULL:&fsm;return true;}
static bool state(void*v,MarvelOriginalSourceFSM*p,int32_t i,bool*out){F*f=v;assert(p==&fsm&&i==0);if(!visit(f,'S'))return false;*out=f->idle;return true;}
static const MarvelOriginalCamBlockRoleOps role_ops={manager,host,connected,base};
static const MarvelOriginalCamBlockDoneOps crash_ops={.get_fsm=get_fsm,.fsm_is_in_state=state};
static unsigned checks;
static void role_expect(F f,bool remote,const char*trace,bool ok,int32_t expected){int32_t out=-999;bool got=remote?marvel_original_camblock_get_remote_role(&role_ops,&f,&self,&out):marvel_original_camblock_get_role(&role_ops,&f,&self,&out);assert(got==ok&&!strcmp(f.trace,trace)&&out==expected);++checks;}
static void crash_expect(F f,const char*trace,bool ok,bool initial,bool expected){bool out=initial;assert(marvel_original_camblock_should_log_crash_info(&crash_ops,&f,&self,&out)==ok);assert(!strcmp(f.trace,trace)&&out==expected);++checks;}
int main(void){
    role_expect((F){.host=true},false,"MH",true,1);
    role_expect((F){.connected=true},false,"MH",true,2);
    role_expect((F){.connected=true,.host=true},true,"MCMH",true,2);
    role_expect((F){.connected=true},true,"MCMH",true,1);
    role_expect((F){.base_role=37},true,"MCB",true,37);
    role_expect((F){.null_first=true},true,"M",false,-999);
    role_expect((F){.connected=true,.null_second=true},true,"MCM",false,-999);
    const char*traces[]={"MH","MCMH","MCB"};
    for(unsigned j=0;j<3;++j)for(size_t i=1;i<=strlen(traces[j]);++i){char p[16]={0};memcpy(p,traces[j],i);role_expect((F){.connected=j==1,.fail=i},j!=0,p,false,-999);}
    crash_expect((F){0},"FS",true,false,true);
    crash_expect((F){.idle=true},"FS",true,true,false);
    crash_expect((F){.null_fsm=true},"F",false,true,true);
    for(size_t i=1;i<=2;++i){char p[16]={0};memcpy(p,"FS",i);crash_expect((F){.fail=i},p,false,true,true);crash_expect((F){.fail=i},p,false,false,false);}
    printf("PASS %u shared camera-block role/crash queries\n",checks);return 0;
}
