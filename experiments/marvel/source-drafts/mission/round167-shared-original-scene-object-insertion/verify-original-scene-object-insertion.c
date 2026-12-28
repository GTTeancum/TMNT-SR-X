#include "marvel_original_scene_object_insertion.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[16];MarvelOriginalSceneInsertRef r;
 bool own,locked,enter_fault,enter_acquired,editor,base,base_second;
 unsigned used,failed,reads,base_reads,exits;char trace[128];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,const MarvelOriginalSceneInsertRef *r){F *f=v;return f->own&&eq(r->scene,f->r.scene)&&eq(r->mutex,f->r.mutex);}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->failed!=f->used;}
static bool enter(void *v,Ref m,bool *acquired){F *f=v;assert(eq(m,ref(f,1))&&!f->locked&&!*acquired);bool ok=ev(f,'M')&&!f->enter_fault;*acquired=ok||f->enter_acquired;f->locked=*acquired;return ok;}
static bool exit_m(void *v,Ref m){F *f=v;assert(eq(m,ref(f,1))&&f->locked);f->locked=false;++f->exits;return ev(f,'X');}
#define GET(name,in,out,c) static bool name(void *v,Ref a,Ref *r){F *f=v;assert(eq(a,ref(f,in))&&f->locked);*r=ref(f,out);return ev(f,c);}
GET(get_objects,0,2,'O')
GET(playfield,0,9,'P')
GET(layer,9,10,'L')
static bool add(void *v,Ref l,Ref d){F *f=v;assert(eq(l,ref(f,2))&&eq(d,ref(f,3))&&f->locked);return ev(f,'A');}
static bool insert(void *v,Ref l,int32_t i,Ref d){F *f=v;assert(eq(l,ref(f,2))&&i==7&&eq(d,ref(f,3))&&f->locked);return ev(f,'I');}
static bool get_actor(void *v,Ref d,Ref *a){F *f=v;assert(eq(d,ref(f,3))&&f->locked);*a=ref(f,4+f->reads++);return ev(f,'G');}
static bool set_scene(void *v,Ref a,Ref s){F *f=v;assert(eq(a,ref(f,4))&&eq(s,ref(f,0))&&f->locked);return ev(f,'S');}
static bool base(void *v,bool *b){F *f=v;assert(f->locked);*b=f->base_reads++?f->base_second:f->base;return ev(f,'B');}
static bool set_base(void *v,Ref a,bool b){F *f=v;assert(eq(a,ref(f,5))&&b==f->base&&f->locked);return ev(f,'b');}
static bool context(void *v,Ref *out){F *f=v;assert(f->locked);*out=ref(f,8);return ev(f,'C');}
static bool editor(void *v,Ref c,bool *b){F *f=v;assert(eq(c,ref(f,8))&&f->locked);*b=f->editor;return ev(f,'E');}
static bool cache(void *v,Ref s){F *f=v;assert(eq(s,ref(f,0))&&f->locked);return ev(f,'R');}
static bool name(void *v,Ref l,Ref a,Ref *n){F *f=v;assert(eq(l,ref(f,10))&&eq(a,ref(f,7))&&f->locked);*n=ref(f,11);return ev(f,'N');}
static bool set_name(void *v,Ref a,Ref n){F *f=v;assert(eq(a,ref(f,6))&&eq(n,ref(f,11))&&f->locked);return ev(f,'n');}
static bool notify(void *v,Ref s){F *f=v;assert(eq(s,ref(f,0))&&f->locked);return ev(f,'D');}
static MarvelOriginalSceneInsertOps ops(F *f){f->r=(MarvelOriginalSceneInsertRef){ref(f,0),ref(f,1)};return (MarvelOriginalSceneInsertOps){f,owns,enter,exit_m,get_objects,add,insert,get_actor,set_scene,base,set_base,context,editor,cache,playfield,layer,name,set_name,notify};}
static unsigned run(F base,bool ins,bool generate,const char *trace)
{
 F f=base;MarvelOriginalSceneInsertOps o=ops(&f);
 MarvelOriginalRepresentativeResult result=ins?marvel_original_scene_insert_object(&f.r,&o,7,ref(&f,3),generate):
    marvel_original_scene_add_object(&f.r,&o,ref(&f,3),generate);
 assert(result==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!f.locked&&f.exits==1&&!strcmp(f.trace,trace));unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){
  F t=base;t.failed=i;o=ops(&t);
  result=ins?marvel_original_scene_insert_object(&t.r,&o,7,ref(&t,3),generate):
      marvel_original_scene_add_object(&t.r,&o,ref(&t,3),generate);
  assert(result==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strncmp(t.trace,trace,i)&&!t.locked);
  assert(t.exits==(i==1?0u:1u));++passed;
 }
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true},false,true,"MOAGSGBbCEX");
 passed+=run((F){.own=true,.base=true},true,false,"MOIGSGBbCEX");
 passed+=run((F){.own=true,.editor=true,.base_second=true},false,true,"MOAGSGBbCEBX");
 passed+=run((F){.own=true,.editor=true},true,false,"MOIGSGBbCEBRDX");
 passed+=run((F){.own=true,.editor=true},true,true,"MOIGSGBbCEBRGPLGNnDX");
 F f={.own=true,.enter_fault=true,.enter_acquired=true};MarvelOriginalSceneInsertOps o=ops(&f);
 assert(marvel_original_scene_add_object(&f.r,&o,ref(&f,3),false)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.exits==1&&!f.locked&&!strcmp(f.trace,"MX"));++passed;
 f=(F){.own=true};o=ops(&f);MarvelOriginalSceneInsertRef bad=f.r;bad.mutex.lifetime++;
 assert(marvel_original_scene_add_object(&bad,&o,ref(&f,3),false)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);++passed;
 printf("PASS %u original shared Scene object insertion cases\n",passed);
 return 0;
}
