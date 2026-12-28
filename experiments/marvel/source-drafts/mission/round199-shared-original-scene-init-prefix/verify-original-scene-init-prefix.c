#include "marvel_original_scene_init_prefix.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int id[32];bool own,enabled,contains,base_earlier,duplicate,enter_failed_acquired,enter_failed_unacquired;float delay;
 int32_t requests,count;unsigned list_reads,locks,unlocks,open_reads,adds,active_writes,inits,removes,kept,removed,used,fail;bool stored_enabled;
 char trace[180];int data[3];
} F;
static Ref ref(F*f,int n){return(Ref){&f->id[n],(uint64_t)n+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns_scene(void*v,Ref s){F*f=v;return f->own&&eq(s,ref(f,0));}
static bool owns_init(void*v,const MarvelOriginalSceneInitPrefixRef*r){F*f=v;return owns_scene(v,r->scene)&&eq(r->actual_init_occurrence,ref(f,1));}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool started(void*v,Ref s,bool x){assert(owns_scene(v,s)&&!x);return visit(v,'S');}
static bool owns_spawn(void*v,const MarvelOriginalSpawnLockRef*r){F*f=v;return f->own&&r->scene==ref(f,0).object&&r->scene_lifetime==ref(f,0).lifetime&&r->requests==ref(f,2).object;}
static bool get_enabled(void*v,const MarvelOriginalSpawnLockRef*r,bool*out){F*f=v;assert(owns_spawn(v,r));*out=f->enabled;return visit(f,'e');}
static bool count_requests(void*v,const MarvelOriginalSpawnLockRef*r,int32_t*out){F*f=v;assert(owns_spawn(v,r));*out=f->requests;return visit(f,'c');}
static bool delay(void*v,const MarvelOriginalSpawnLockRef*r,float*out){F*f=v;assert(owns_spawn(v,r));*out=f->delay;return visit(f,'d');}
static bool enabled_on_start(void*v,Ref s,bool x){F*f=v;assert(owns_scene(v,s));if(!visit(f,'B'))return false;f->stored_enabled=x;return true;}
static bool open_field(void*v,Ref*out){F*f=v;assert(f->open_reads<3);*out=ref(f,3+(int)f->open_reads++);return visit(f,'L');}
static bool enter(void*v,Ref l,bool*out){F*f=v;assert(eq(l,ref(f,3)));bool ok=visit(f,'E');*out=f->enter_failed_acquired||(!f->enter_failed_unacquired&&ok);if(*out)f->locks++;return ok&&!f->enter_failed_acquired&&!f->enter_failed_unacquired;}
static bool exit_lock(void*v,Ref l){F*f=v;assert(eq(l,ref(f,3)));f->unlocks++;return visit(f,'X');}
static bool contains(void*v,Ref l,Ref s,bool*out){F*f=v;assert(eq(l,ref(f,4))&&owns_scene(v,s));*out=f->contains;return visit(f,'C');}
static bool add(void*v,Ref l,Ref s){F*f=v;assert(eq(l,ref(f,5))&&owns_scene(v,s));if(!visit(f,'A'))return false;f->adds++;return true;}
static bool active(void*v,Ref s){F*f=v;assert(owns_scene(v,s));if(!visit(f,'Z'))return false;f->active_writes++;return true;}
static bool list(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));f->list_reads++;*out=ref(f,6);return visit(f,'l');}
static bool count(void*v,Ref l,int32_t*out){F*f=v;assert(eq(l,ref(f,6)));*out=f->count;return visit(f,'N');}
static bool item(void*v,Ref l,int32_t i,Ref*out){F*f=v;assert(eq(l,ref(f,6))&&i>=0);if(!visit(f,'I'))return false;if(i>=f->count)return false;*out=ref(f,7+f->data[i]);return true;}
static bool object(void*v,Ref d,Ref*out){F*f=v;for(int i=0;i<3;i++)if(eq(d,ref(f,7+i))){*out=ref(f,10+i);return visit(f,'O');}assert(false);return false;}
static int actor_index(F*f,Ref a){for(int i=0;i<3;i++)if(eq(a,ref(f,10+i)))return i;assert(false);return -1;}
static bool id(void*v,Ref a,MarvelOriginalGroupGuid*out){F*f=v;int i=actor_index(f,a);*out=(MarvelOriginalGroupGuid){.a=f->duplicate&&i<2?1u:(uint32_t)(i+1)};return visit(f,'g');}
static bool equal(void*v,MarvelOriginalGroupGuid a,MarvelOriginalGroupGuid b,bool*out){*out=a.a==b.a;return visit(v,'=');}
static bool base(void*v,Ref a,bool*out){F*f=v;assert(actor_index(f,a)==0);*out=f->base_earlier;return visit(f,'b');}
static bool props(void*v,Ref a,bool x,bool y,Ref*out){F*f=v;int i=actor_index(f,a);assert(x&&y&&i==(f->base_earlier?1:0));*out=ref(f,13+i);return visit(f,'P');}
static bool initprops(void*v,Ref a,Ref p,bool b){F*f=v;int i=actor_index(f,a);assert(!b&&i==(f->base_earlier?0:1)&&eq(p,ref(f,13+(f->base_earlier?1:0))));return visit(f,'p');}
static bool init(void*v,Ref a){F*f=v;int i=actor_index(f,a);assert(i==(f->base_earlier?0:1));if(!visit(f,'J'))return false;f->kept=(unsigned)i;f->inits++;return true;}
static bool removeat(void*v,Ref l,int32_t i){F*f=v;assert(eq(l,ref(f,6))&&i==(f->base_earlier?1:0));if(!visit(f,'R'))return false;f->removed=(unsigned)f->data[i];for(int j=i+1;j<f->count;j++)f->data[j-1]=f->data[j];f->count--;f->removes++;return true;}
static MarvelOriginalFlattenBaseScenesOps flatten(F*f){return (MarvelOriginalFlattenBaseScenesOps){f,owns_scene,list,count,item,object,id,equal,base,props,initprops,init,removeat};}
static MarvelOriginalSceneInitPrefixOps initops(F*f){return (MarvelOriginalSceneInitPrefixOps){f,owns_init,started,enabled_on_start,open_field,enter,exit_lock,contains,add,active};}
static MarvelOriginalSceneInitPrefixResult run(F*f){
 for(int i=0;i<3;i++)f->data[i]=i;
 MarvelOriginalSceneInitPrefixOps o=initops(f);MarvelOriginalFlattenBaseScenesOps flat=flatten(f);
 MarvelOriginalSceneInitPrefixRef r={ref(f,0),ref(f,1)};
 MarvelOriginalSpawnLockRef s={ref(f,0).object,ref(f,0).lifetime,ref(f,2).object,ref(f,2).lifetime,ref(f,20).object,ref(f,21).object};
 MarvelOriginalSpawnLockOps sp={.ctx=f,.owns=owns_spawn,.get_enabled=get_enabled,.count=count_requests,.get_delay=delay};
 return marvel_original_scene_init_prefix(&r,&o,&s,&sp,&flat);
}
static unsigned check(F seed,const char*trace){
 F f=seed;assert(run(&f)==MARVEL_ORIGINAL_SCENE_INIT_PREFIX_AWAITING_VIEW_RESOURCES);
 if(strcmp(f.trace,trace)){fprintf(stderr,"got=%s\n",f.trace);assert(false);}
 assert(f.locks==1&&f.unlocks==1&&f.adds==(unsigned)!f.contains&&f.active_writes==1&&f.stored_enabled==(f.enabled&&!f.requests&&f.delay<=0)&&f.inits==(unsigned)f.duplicate&&f.removes==(unsigned)f.duplicate);
 if(f.duplicate)assert(f.kept==(unsigned)(f.base_earlier?0:1)&&f.removed==(unsigned)(f.base_earlier?1:0));
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x=seed;x.fail=i;assert(run(&x)==MARVEL_ORIGINAL_SCENE_INIT_PREFIX_INCOMPLETE&&x.locks==x.unlocks);n++;}
 return n;
}
int main(void){
 unsigned n=check((F){.own=true,.enabled=true,.count=2,.duplicate=true,.base_earlier=true},"SecdBLELCLAXZlNlIOglIOg=lIOblIOPlIOplIOJlR");
 n+=check((F){.own=true,.enabled=true,.requests=1,.count=2,.duplicate=true,.contains=true},"SecBLELCXZlNlIOglIOg=lIOblIOPlIOplIOJlR");
 n+=check((F){.own=true,.enabled=false,.count=2},"SeBLELCLAXZlNlIOglIOg=");
 n+=check((F){.own=true,.enabled=true,.delay=1,.count=0},"SecdBLELCLAXZlN");
 F f={.own=true,.enter_failed_acquired=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_INIT_PREFIX_INCOMPLETE&&f.locks==1&&f.unlocks==1&&!f.active_writes);n++;
 f=(F){.own=true,.enter_failed_unacquired=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_INIT_PREFIX_INCOMPLETE&&!f.locks&&!f.unlocks&&!f.active_writes);n++;
 f=(F){.own=false};assert(run(&f)==MARVEL_ORIGINAL_SCENE_INIT_PREFIX_UNAVAILABLE&&!f.used);n++;
 printf("PASS %u original Scene.Init prefix and FlattenBaseScenes cases (no complete Init return)\n",n);
}
