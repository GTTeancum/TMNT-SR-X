#include "marvel_original_scene_cache_reset.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[16];MarvelOriginalSceneCacheRef cache;MarvelOriginalSceneResizeEventRef event;
 bool own,entered,disposed,editor,event_present,null_cache;
 unsigned n,pos,used,failed,cleared;char trace[128];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,const MarvelOriginalSceneCacheRef *r){F *f=v;return f->own&&eq(r->scene,f->cache.scene)&&eq(r->dictionary,f->cache.dictionary);}
static bool owns_event(void *v,const MarvelOriginalSceneResizeEventRef *r){F *f=v;return f->own&&eq(r->scene,f->event.scene)&&r->event_backing==f->event.event_backing;}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool values(void *v,Ref d,Ref *out){F *f=v;assert(eq(d,ref(f,1)));*out=ref(f,2);return ev(f,'V');}
static bool enumerator(void *v,Ref l,Ref *out){F *f=v;assert(eq(l,ref(f,2)));*out=ref(f,3);f->entered=ev(f,'E');return f->entered;}
static bool next(void *v,Ref e,bool *more){F *f=v;assert(eq(e,ref(f,3)));*more=f->pos<f->n;if(*more)++f->pos;return ev(f,'N');}
static bool current(void *v,Ref e,Ref *out){F *f=v;assert(eq(e,ref(f,3))&&f->pos);*out=f->null_cache?(Ref){0}:ref(f,3+f->pos);return ev(f,'C');}
static bool updated(void *v,Ref c,bool value){F *f=v;assert(eq(c,ref(f,3+f->pos))&&!value);return ev(f,'U');}
static bool objects(void *v,Ref c,Ref *out){F *f=v;assert(eq(c,ref(f,3+f->pos)));*out=ref(f,6+f->pos);return ev(f,'O');}
static bool clear(void *v,Ref l){F *f=v;assert(eq(l,ref(f,6+f->pos)));if(!ev(f,'L'))return false;++f->cleared;return true;}
static bool dispose(void *v,Ref e){F *f=v;assert(eq(e,ref(f,3))&&!f->disposed);f->disposed=true;return ev(f,'F');}
static bool manager(void *v,Ref *out){F *f=v;*out=ref(f,11);return ev(f,'M');}
static bool editor(void *v,Ref m,bool *out){F *f=v;assert(eq(m,ref(f,11)));*out=f->editor;return ev(f,'D');}
static bool event(void *v,const MarvelOriginalSceneResizeEventRef *r,Ref *out){F *f=v;assert(owns_event(f,r));*out=f->event_present?ref(f,12):(Ref){0};return ev(f,'R');}
static bool args(void *v,Ref *out){F *f=v;*out=ref(f,13);return ev(f,'A');}
static bool invoke(void *v,Ref e,Ref s,Ref a){F *f=v;assert(eq(e,ref(f,12))&&eq(s,ref(f,0))&&eq(a,ref(f,13)));return ev(f,'I');}
static MarvelOriginalSceneCacheOps cache_ops(F *f){f->cache=(MarvelOriginalSceneCacheRef){ref(f,0),ref(f,1)};return (MarvelOriginalSceneCacheOps){f,owns,values,enumerator,next,current,updated,objects,clear,dispose};}
static MarvelOriginalSceneResizeEventOps event_ops(F *f){f->event=(MarvelOriginalSceneResizeEventRef){ref(f,0),&f->ids[14]};return (MarvelOriginalSceneResizeEventOps){f,owns_event,manager,editor,event,args,invoke};}
static unsigned cache_run(F base,const char *trace)
{
 F f=base;MarvelOriginalSceneCacheOps o=cache_ops(&f);
 assert(marvel_original_scene_reset_cache(&f.cache,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&f.cleared==f.n&&f.disposed&&!strcmp(f.trace,trace));unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){
  F fail=base;fail.failed=i;o=cache_ops(&fail);
  assert(marvel_original_scene_reset_cache(&fail.cache,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strncmp(fail.trace,trace,i));
  if(fail.entered)assert(fail.disposed);
  ++passed;
 }
 return passed;
}
static unsigned event_run(F base,const char *trace)
{
 F f=base;MarvelOriginalSceneResizeEventOps o=event_ops(&f);
 assert(marvel_original_scene_notify_object_list_resized(&f.event,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,trace));unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){
  F fail=base;fail.failed=i;o=event_ops(&fail);
  assert(marvel_original_scene_notify_object_list_resized(&fail.event,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strncmp(fail.trace,trace,i)&&fail.used==i);++passed;
 }
 return passed;
}
int main(void)
{
 unsigned passed=0;passed+=cache_run((F){.own=true},"VENF");passed+=cache_run((F){.own=true,.n=2},"VENCUOLNCUOLNF");
 passed+=event_run((F){.own=true},"MD");passed+=event_run((F){.own=true,.editor=true},"MDR");
 passed+=event_run((F){.own=true,.editor=true,.event_present=true},"MDRAI");
 F f={.own=true,.n=1,.null_cache=true};MarvelOriginalSceneCacheOps o=cache_ops(&f);
 assert(marvel_original_scene_reset_cache(&f.cache,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.disposed&&!strcmp(f.trace,"VENCF"));++passed;
 MarvelOriginalSceneCacheRef wrong=f.cache;wrong.dictionary.lifetime++;
 assert(marvel_original_scene_reset_cache(&wrong,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE);++passed;
 f=(F){.own=true};MarvelOriginalSceneResizeEventOps e=event_ops(&f);MarvelOriginalSceneResizeEventRef bad=f.event;bad.event_backing=&f.ids[15];
 assert(marvel_original_scene_notify_object_list_resized(&bad,&e)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);++passed;
 printf("PASS %u shared original Scene cache/reset-event cases\n",passed);return 0;
}
