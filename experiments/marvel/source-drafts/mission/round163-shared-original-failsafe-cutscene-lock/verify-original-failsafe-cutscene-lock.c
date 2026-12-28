#include "marvel_original_failsafe_cutscene_lock.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef MarvelOriginalFailsafeObject Obj;
typedef struct F {
 int ids[16];MarvelOriginalFailsafeRef r;int queued,listed,pos,visits,dequeues;
 bool authorized,host,local,contains,check,playing,remote_request,host_second,disposed;
 float delay;unsigned used,failed,netcalls,writes;char trace[128];
} F;
static Obj obj(F *f,unsigned i){return (Obj){&f->ids[i],i+1};}
static bool eq(Obj a,Obj b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,const MarvelOriginalFailsafeRef *r){F *f=v;return f->authorized&&eq(r->scene,f->r.scene)&&eq(r->requests,f->r.requests)&&eq(r->disabling,f->r.disabling)&&r->delay_backing==f->r.delay_backing&&r->check_backing==f->r.check_backing;}
static bool ev(F *f,char c){assert(f->authorized&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool local(void *v,Obj a,bool *out){F *f=v;assert(eq(a,obj(f,6)));*out=f->local;return ev(f,'L');}
static bool contains(void *v,Obj q,Obj a,bool *out){F *f=v;assert(eq(q,obj(f,1))&&eq(a,obj(f,6)));*out=f->contains;return ev(f,'B');}
static bool enqueue(void *v,Obj q,Obj a){F *f=v;assert(eq(q,obj(f,1))&&eq(a,obj(f,6)));if(!ev(f,'Q'))return false;++f->queued;return true;}
static bool count(void *v,Obj q,int32_t *out){F *f=v;assert(eq(q,obj(f,1)));*out=f->queued;return ev(f,'C');}
static bool dequeue(void *v,Obj q,Obj *a){F *f=v;assert(eq(q,obj(f,1))&&f->queued>0);if(!ev(f,'D'))return false;--f->queued;*a=obj(f,6+f->dequeues++);return true;}
static bool clear(void *v,Obj q){F *f=v;assert(eq(q,obj(f,1)));if(!ev(f,'X'))return false;f->queued=0;return true;}
static bool getnet(void *v,Obj *o){F *f=v;*o=obj(f,8);++f->netcalls;return ev(f,'N');}
static bool ishost(void *v,Obj n,bool *b){F *f=v;assert(eq(n,obj(f,8)));*b=f->host||(f->host_second&&f->netcalls==2);return ev(f,'H');}
static bool getpacket(void *v,Obj n,Obj *p){F *f=v;assert(eq(n,obj(f,8)));*p=obj(f,9);return ev(f,'P');}
static bool gethost(void *v,Obj n,Obj *p){F *f=v;assert(eq(n,obj(f,8)));*p=obj(f,10);return ev(f,'T');}
static bool writepacket(void *v,Obj p,int code,Obj payload,bool reliable,Obj dest)
{
 F *f=v;assert(eq(p,obj(f,9))&&code==18&&!reliable);
 if(f->host)assert(eq(payload,obj(f,2))&&eq(dest,obj(f,6+f->writes)));
 else assert(!payload.object&&!payload.lifetime&&eq(dest,obj(f,10)));
 if(!ev(f,'W'))return false;
 ++f->writes;return true;
}
static bool getdelay(void *v,const MarvelOriginalFailsafeRef *r,float *out){F *f=v;assert(owns(f,r));*out=f->delay;return ev(f,'d');}
static bool setdelay(void *v,const MarvelOriginalFailsafeRef *r,float x){F *f=v;assert(owns(f,r));if(!ev(f,'s'))return false;f->delay=x;return true;}
static bool getcheck(void *v,const MarvelOriginalFailsafeRef *r,bool *out){F *f=v;assert(owns(f,r));*out=f->check;return ev(f,'c');}
static bool setcheck(void *v,const MarvelOriginalFailsafeRef *r,bool x){F *f=v;assert(owns(f,r));if(!ev(f,'k'))return false;f->check=x;return true;}
static bool en(void *v,Obj l,Obj *o){F *f=v;assert(eq(l,obj(f,2)));*o=obj(f,11);return ev(f,'E');}
static bool next(void *v,Obj e,bool *more){F *f=v;assert(eq(e,obj(f,11)));*more=f->visits<f->listed;if(*more)f->pos=f->visits++;return ev(f,'m');}
static bool current(void *v,Obj e,Obj *a){F *f=v;assert(eq(e,obj(f,11)));*a=obj(f,12+f->pos);return ev(f,'i');}
static bool cast(void *v,Obj a,Obj *p){F *f=v;assert(eq(a,obj(f,12+f->pos)));*p=f->pos==0?(Obj){0}:a;return ev(f,'a');}
static bool playing(void *v,Obj a,bool *out){F *f=v;assert(eq(a,obj(f,12+f->pos)));*out=f->playing;return ev(f,'p');}
static bool dispose(void *v,Obj e){F *f=v;assert(eq(e,obj(f,11))&&!f->disposed);f->disposed=true;return ev(f,'F');}
static MarvelOriginalFailsafeOps ops(F *f)
{
 f->r=(MarvelOriginalFailsafeRef){obj(f,0),obj(f,1),obj(f,2),&f->ids[3],&f->ids[4]};
 return (MarvelOriginalFailsafeOps){f,owns,local,contains,enqueue,count,dequeue,clear,getnet,ishost,getpacket,gethost,writepacket,getdelay,setdelay,getcheck,setcheck,en,next,current,cast,playing,dispose};
}
#define RET MARVEL_ORIGINAL_FAILSAFE_RETURNED
#define INC MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE
static unsigned run(F base,const char *trace,unsigned writes,float delay)
{
 F f=base;MarvelOriginalFailsafeOps o=ops(&f);
 assert(marvel_original_scene_failsafe_cutscene_lock(&f.r,&o,0.5f)==RET);
 assert(!strcmp(f.trace,trace)&&f.writes==writes&&f.queued==0&&!f.check&&(f.delay==delay||(isnan(f.delay)&&isnan(delay))));
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){
   F fail=base;fail.failed=i;o=ops(&fail);
   assert(marvel_original_scene_failsafe_cutscene_lock(&fail.r,&o,0.5f)==INC);
   assert(!strncmp(fail.trace,trace,i));
   ++passed;
 }
 return passed;
}
int main(void)
{
 unsigned passed=0;
 F f={.authorized=true,.local=true};MarvelOriginalFailsafeOps o=ops(&f);
 assert(marvel_original_scene_add_failsafe_request(&f.r,&o,obj(&f,6))==RET&&!strcmp(f.trace,"L"));++passed;
 f=(F){.authorized=true,.contains=true};o=ops(&f);
 assert(marvel_original_scene_add_failsafe_request(&f.r,&o,obj(&f,6))==RET&&!strcmp(f.trace,"LB"));++passed;
 f=(F){.authorized=true};o=ops(&f);
 assert(marvel_original_scene_add_failsafe_request(&f.r,&o,obj(&f,6))==RET&&!strcmp(f.trace,"LBQ")&&f.queued==1);++passed;
 passed+=run((F){.authorized=true,.host=true,.queued=2,.check=true,.delay=2},"NHCDNPWCDNPWCXk",2,2);
 passed+=run((F){.authorized=true,.host=true},"NHCXk",0,0);
 passed+=run((F){.authorized=true,.delay=0.25f,.check=true,.queued=2},"NHddsXk",0,-0.25f);
 passed+=run((F){.authorized=true,.delay=NAN},"NHdcXk",0,NAN);
 passed+=run((F){.authorized=true,.check=true,.host_second=true},"NHdcNHXk",0,0);
 passed+=run((F){.authorized=true,.check=true,.listed=2,.playing=true},"NHdcNHEmiamiapFXk",0,0);
 passed+=run((F){.authorized=true,.check=true,.listed=2},"NHdcNHEmiamiapmFsNPNTWXk",1,1);
 f=(F){.authorized=true};o=ops(&f);MarvelOriginalFailsafeRef bad=f.r;bad.disabling.lifetime++;
 assert(marvel_original_scene_failsafe_cutscene_lock(&bad,&o,0)==MARVEL_ORIGINAL_FAILSAFE_UNAVAILABLE&&!f.used);++passed;
 printf("PASS %u original shared fail-safe cases\n",passed);return 0;
}
