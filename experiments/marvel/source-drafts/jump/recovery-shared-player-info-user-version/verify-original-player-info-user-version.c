#include "marvel_original_player_info_user_version.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct{char trace[40];unsigned n,fail;bool local,null_entry,null_version,wrong_child;int32_t stored,revision;} F;
static bool hit(F*f,char ch){assert(f->n<sizeof(f->trace)-1);f->trace[f->n++]=ch;return f->n!=f->fail;}
static bool ownplayer(void*v,const MOOriginalPlayerInfoLifecycleCall*c,unsigned m){F*f=v;assert(c->info==7);if(c->source_visit==10){assert(m==10261);return hit(f,'Q');}assert(c->source_visit==11&&m==10263);return hit(f,'l');}
static bool claimlocal(void*v,const MOOriginalPlayerInfoLifecycleCall*c,unsigned il,unsigned m,MOOriginalPlayerInfoLifecycleCall*out){F*f=v;assert(c->info==7&&c->source_visit==10&&il==1&&m==10263);*out=(MOOriginalPlayerInfoLifecycleCall){7,11};return hit(f,'C');}
static bool local(void*v,const MOOriginalPlayerInfoLifecycleCall*c,bool*out){F*f=v;assert(c->info==7&&c->source_visit==11);*out=f->local;return hit(f,'L');}
static bool readstored(void*v,const MOOriginalPlayerInfoLifecycleCall*c,int32_t*out){F*f=v;assert(c->info==7&&c->source_visit==10);*out=f->stored;return hit(f,'R');}
static bool entry(void*v,const MOOriginalPlayerInfoLifecycleCall*c,MOOriginalAssemblyMetadataRef*out){F*f=v;assert(c->info==7&&c->source_visit==10);*out=f->null_entry?0:31;return hit(f,'E');}
static bool claimrevision(void*v,const MOOriginalPlayerInfoLifecycleCall*c,MOOriginalAssemblyMetadataRef a,unsigned il,unsigned m,MOOriginalAssemblyMetadataCall*out){F*f=v;assert(c->info==7&&c->source_visit==10&&a==31&&il==0xd&&m==9908);*out=(MOOriginalAssemblyMetadataCall){31,12};return hit(f,'K');}
static bool ownasm(void*v,const MOOriginalAssemblyMetadataCall*c,unsigned m){F*f=v;assert(c->assembly==31);if(c->source_visit==12){assert(m==9908);return hit(f,'A');}assert(c->source_visit==13&&m==9903);return hit(f,'a');}
static bool claimversion(void*v,const MOOriginalAssemblyMetadataCall*c,unsigned il,unsigned m,MOOriginalAssemblyMetadataCall*out){F*f=v;assert(c->assembly==31&&c->source_visit==12&&il==1&&m==9903);*out=(MOOriginalAssemblyMetadataCall){f->wrong_child?99:31,13};return hit(f,'B');}
static bool name(void*v,const MOOriginalAssemblyMetadataCall*c,MOOriginalAssemblyMetadataRef*out){F*f=v;assert(c->assembly==31&&c->source_visit==13);*out=32;return hit(f,'N');}
static bool version(void*v,MOOriginalAssemblyMetadataRef r,MOOriginalAssemblyMetadataRef*out){F*f=v;assert(r==32);*out=f->null_version?0:33;return hit(f,'V');}
static bool revision(void*v,MOOriginalAssemblyMetadataRef r,int32_t*out){F*f=v;assert(r==33);*out=f->revision;return hit(f,'R');}
static bool tostring(void*v,int32_t x,MOOriginalAssemblyMetadataRef*out){F*f=v;assert(x==f->revision);*out=34;return hit(f,'T');}
static bool convert(void*v,MOOriginalAssemblyMetadataRef x,int32_t*out){F*f=v;assert(x==34);*out=f->revision;return hit(f,'I');}
static MOOriginalAssemblyVersionOps asmops(F*f){return (MOOriginalAssemblyVersionOps){f,ownasm,claimversion,name,version,revision,tostring};}
static bool run(F*f,int32_t*out){MOOriginalPlayerInfoLifecycleOps l={.ctx=f,.owns_body=ownplayer};MOOriginalPlayerInfoCtorPrefixOps p={.life=&l,.read_local_field=local};MOOriginalAssemblyVersionOps a=asmops(f);MOOriginalPlayerInfoUserVersionOps o={&p,&a,claimlocal,readstored,entry,claimrevision,convert};const MOOriginalPlayerInfoLifecycleCall c={7,10};return mo_original_player_info_get_user_version(&o,&c,out);}
int main(void){F f={.stored=INT32_MIN};int32_t n=77;assert(run(&f,&n)&&n==INT32_MIN&&!strcmp(f.trace,"QClLR"));for(unsigned i=1;i<=5;i++){f=(F){.stored=1,.fail=i};n=77;assert(!run(&f,&n)&&n==77&&f.n==i&&!strncmp(f.trace,"QClLR",i));}const F b={.local=true,.stored=99,.revision=-1};const char*t="QClLEKABaNVRTI";f=b;assert(run(&f,&n)&&n==-1&&!strcmp(f.trace,t));for(unsigned i=1;i<=strlen(t);i++){f=b;f.fail=i;n=77;assert(!run(&f,&n)&&n==77&&f.n==i&&!strncmp(f.trace,t,i));}f=b;f.revision=INT32_MAX;assert(run(&f,&n)&&n==INT32_MAX);f=b;f.null_entry=true;n=77;assert(!run(&f,&n)&&n==77&&!strcmp(f.trace,"QClLE"));f=b;f.null_version=true;assert(!run(&f,&n)&&n==77&&!strcmp(f.trace,"QClLEKABaNV"));f=b;f.wrong_child=true;assert(!run(&f,&n)&&n==77&&!strcmp(f.trace,"QClLEKAB"));
 f=(F){.null_version=true};MOOriginalAssemblyVersionOps a=asmops(&f);const MOOriginalAssemblyMetadataCall c={31,13};MOOriginalAssemblyMetadataRef r=77;assert(mo_original_assembly_info_version(&a,&c,&r)&&!r&&!strcmp(f.trace,"aNV"));puts("PASS 26 original shared AssemblyInfo.Version/VersionRevision and PlayerInfo.UserVersion query cases (abstract only)");return 0;}
