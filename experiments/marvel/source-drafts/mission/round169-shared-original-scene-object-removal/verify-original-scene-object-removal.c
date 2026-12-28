#include "marvel_original_scene_object_removal.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[32];MarvelOriginalSceneDataLookupOps lookup;
 bool own,locked,entered,disposed,editor,null_layer,missing,wrong_binding;
 unsigned pos,used,failed,exits,active_reads,actor_reads;char trace[160];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool owns_lookup(void *v,const MarvelOriginalSceneInsertRef *r){F *f=v;return f->own&&eq(r->scene,ref(f,4))&&eq(r->mutex,ref(f,5));}
static bool owns_scene(void *v,Ref s){F *f=v;return f->own&&eq(s,ref(f,0));}
static bool owns_layer(void *v,Ref l){F *f=v;return f->own&&eq(l,ref(f,2));}
static bool enter(void *v,Ref m,bool *acq){F *f=v;assert(eq(m,ref(f,5))&&!f->locked);*acq=ev(f,'M');f->locked=*acq;return *acq;}
static bool exit_m(void *v,Ref m){F *f=v;assert(eq(m,ref(f,5))&&f->locked);f->locked=false;++f->exits;return ev(f,'X');}
static bool objects(void *v,Ref s,Ref *out){F *f=v;assert(eq(s,ref(f,4))&&f->locked);*out=ref(f,6);return ev(f,'O');}
static bool en(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,6))&&f->locked);*out=ref(f,7);f->entered=ev(f,'E');return f->entered;}
static bool next(void *v,Ref e,bool *more){F *f=v;assert(eq(e,ref(f,7))&&f->locked);*more=f->pos<3;if(*more)++f->pos;return ev(f,'N');}
static bool current(void *v,Ref e,Ref *out){F *f=v;assert(eq(e,ref(f,7))&&f->locked);*out=ref(f,7+f->pos);return ev(f,'C');}
static bool lo_actor(void *v,Ref d,Ref *out){F *f=v;assert(eq(d,ref(f,7+f->pos))&&f->locked);*out=ref(f,10+f->pos);return ev(f,'g');}
static MarvelOriginalGroupGuid guid(unsigned id){return (MarvelOriginalGroupGuid){.a=id,.b=2,.c=3,.d={4,5,6,7,8,9,10,11}};}
static bool lo_id(void *v,Ref a,MarvelOriginalGroupGuid *out){F *f=v;assert(eq(a,ref(f,10+f->pos))&&f->locked);*out=guid(f->missing||f->pos==1?1:2);return ev(f,'i');}
static bool dispose(void *v,Ref e){F *f=v;assert(eq(e,ref(f,7))&&f->locked&&!f->disposed);f->disposed=true;return ev(f,'F');}
static bool pf(void *v,Ref scene,Ref *out){F *f=v;assert(eq(scene,ref(f,0)));*out=ref(f,1);return ev(f,'P');}
static bool layer(void *v,Ref p,Ref *out){F *f=v;assert(eq(p,ref(f,1)));*out=f->null_layer?(Ref){0}:ref(f,2);return ev(f,'L');}
static bool active(void *v,Ref *out){F *f=v;assert(!f->locked);*out=ref(f,f->active_reads++?15:4);return ev(f,'A');}
static bool id(void *v,Ref a,MarvelOriginalGroupGuid *out){F *f=v;assert(eq(a,ref(f,3))&&!f->locked);*out=guid(2);return ev(f,'I');}
static bool bind(void *v,Ref s,MarvelOriginalSceneInsertRef *r,const MarvelOriginalSceneDataLookupOps **o)
{F *f=v;assert(eq(s,ref(f,4)));*r=(MarvelOriginalSceneInsertRef){s,ref(f,5)};if(f->wrong_binding)r->scene.lifetime++;*o=&f->lookup;return true;}
static bool actor(void *v,Ref d,Ref *out){F *f=v;assert(eq(d,ref(f,9))&&!f->locked);*out=ref(f,16+f->actor_reads++);return ev(f,'G');}
static bool set_active(void *v,Ref a,bool value){F *f=v;assert(eq(a,ref(f,16))&&!value&&!f->locked);return ev(f,'s');}
static bool uninit(void *v,Ref a){F *f=v;assert(eq(a,ref(f,17))&&!f->locked);return ev(f,'u');}
static bool object_names(void *v,Ref l,Ref *out){F *f=v;assert(eq(l,ref(f,2))&&!f->locked);*out=ref(f,23);return ev(f,'Q');}
static bool name(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,15+f->actor_reads))&&!f->locked);*out=ref(f,20);return ev(f,'n');}
static bool remove_name(void *v,Ref l,Ref n,bool *out){F *f=v;assert(eq(l,ref(f,23))&&eq(n,ref(f,20))&&!f->locked);*out=false;return ev(f,'R');}
static bool layer_objects(void *v,Ref l,Ref *out){F *f=v;assert(eq(l,ref(f,2))&&!f->locked);*out=ref(f,21);return ev(f,'B');}
static bool remove_data(void *v,Ref l,Ref d,bool *out){F *f=v;assert(eq(l,ref(f,21))&&eq(d,ref(f,9))&&!f->locked);*out=false;return ev(f,'r');}
static bool notify(void *v,Ref s){F *f=v;assert(eq(s,ref(f,15))&&!f->locked);return ev(f,'D');}
static bool manager(void *v,Ref *out){F *f=v;*out=ref(f,22);return ev(f,'K');}
static bool editor(void *v,Ref m,bool *out){F *f=v;assert(eq(m,ref(f,22)));*out=f->editor;return ev(f,'J');}
static bool reset(void *v,Ref s){F *f=v;assert(eq(s,ref(f,0)));return ev(f,'Z');}
static MarvelOriginalSceneRemovalOps ops(F *f){
 f->lookup=(MarvelOriginalSceneDataLookupOps){f,owns_lookup,enter,exit_m,objects,en,next,current,lo_actor,lo_id,dispose};
 return (MarvelOriginalSceneRemovalOps){f,owns_scene,pf,layer,owns_layer,active,id,bind,actor,set_active,uninit,object_names,name,remove_name,layer_objects,remove_data,notify,manager,editor,reset};
}
static unsigned run(F base,bool uninit_flag,const char *trace)
{
 F f=base;MarvelOriginalSceneRemovalOps o=ops(&f);assert(marvel_original_scene_remove_game_object(ref(&f,0),&o,ref(&f,3),uninit_flag)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,trace)&&!f.locked);
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){
  F t=base;t.failed=i;o=ops(&t);
  assert(marvel_original_scene_remove_game_object(ref(&t,0),&o,ref(&t,3),uninit_flag)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strncmp(t.trace,trace,i)&&!t.locked);
  if(t.entered)assert(t.disposed);
  ++passed;
 }
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true},true,"PLAIMOENCgiNCgiFXGsGuQGnRBrADKJ");
 passed+=run((F){.own=true,.editor=true},false,"PLAIMOENCgiNCgiFXQGnRBrADKJZ");
 passed+=run((F){.own=true,.missing=true,.editor=true},true,"PLAIMOENCgiNCgiNCgiNFXKJZ");
 passed+=run((F){.own=true,.null_layer=true,.editor=true},true,"PLKJZ");
 F f={.own=true,.wrong_binding=true};MarvelOriginalSceneRemovalOps o=ops(&f);
 assert(marvel_original_scene_remove_game_object(ref(&f,0),&o,ref(&f,3),true)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.trace,"PLAI"));++passed;
 MarvelOriginalGroupGuid a=guid(2),b=a;b.d[7]++;
 assert(!marvel_original_group_guid_equal(a,b)&&marvel_original_group_guid_equal(a,a));++passed;
 printf("PASS %u original shared Scene/layer removal cases\n",passed);return 0;
}
