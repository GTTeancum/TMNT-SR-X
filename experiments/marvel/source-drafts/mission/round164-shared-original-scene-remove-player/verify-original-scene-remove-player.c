#include "marvel_original_scene_remove_player.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[16];MarvelOriginalScenePlayersRef r;
 unsigned n,visited,pos,items,used,fail_at,cleared,removed,disabled,targeted;
 bool own,found,remove_ret,camera[3],disposed,entered,null_current;
 char trace[128];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,const MarvelOriginalScenePlayersRef *r){F *f=v;return f->own&&eq(r->scene,f->r.scene)&&eq(r->dictionary,f->r.dictionary)&&eq(r->player_info,f->r.player_info);}
static bool event(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail_at;}
static bool contains(void *v,const MarvelOriginalScenePlayersRef *r,bool *out){F *f=v;assert(owns(f,r));*out=f->found;return event(f,'C');}
static bool get_item(void *v,const MarvelOriginalScenePlayersRef *r,Ref *out){F *f=v;assert(owns(f,r));*out=ref(f,3+f->items++);return event(f,'I');}
static bool enumerator(void *v,Ref list,Ref *out){F *f=v;assert(eq(list,ref(f,3)));*out=ref(f,5);f->entered=event(f,'E');return f->entered;}
static bool next(void *v,Ref e,bool *more){F *f=v;assert(eq(e,ref(f,5)));*more=f->visited<f->n;if(*more)f->pos=f->visited++;return event(f,'N');}
static bool current(void *v,Ref e,Ref *out){F *f=v;assert(eq(e,ref(f,5)));*out=f->null_current?(Ref){0}:ref(f,6+f->pos);return event(f,'U');}
static bool cast_object(void *v,Ref a,Ref *out){F *f=v;assert(f->null_current?!a.object:eq(a,ref(f,6+f->pos)));*out=a.object?ref(f,9+f->pos):(Ref){0};return event(f,'G');}
static bool camera(void *v,Ref scene,Ref *out){F *f=v;assert(eq(scene,ref(f,0)));*out=f->camera[f->pos]?ref(f,12):(Ref){0};return event(f,'V');}
static bool remove_target(void *v,Ref c,Ref actor){F *f=v;assert(eq(c,ref(f,12))&&(f->null_current?!actor.object:eq(actor,ref(f,9+f->pos))));if(!event(f,'T'))return false;++f->targeted;return true;}
static bool set_active(void *v,Ref a,bool active){F *f=v;assert(eq(a,ref(f,9+f->pos))&&!active);if(!event(f,'A'))return false;++f->disabled;return true;}
static bool cast_player(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,9+f->pos)));*out=ref(f,6+f->pos);return event(f,'P');}
static bool removed(void *v,Ref a){F *f=v;assert(eq(a,ref(f,6+f->pos)));if(!event(f,'R'))return false;++f->removed;return true;}
static bool dispose(void *v,Ref e){F *f=v;assert(eq(e,ref(f,5))&&!f->disposed);f->disposed=true;return event(f,'F');}
static bool clear(void *v,Ref l){F *f=v;assert(eq(l,ref(f,4)));if(!event(f,'L'))return false;++f->cleared;return true;}
static bool remove_key(void *v,const MarvelOriginalScenePlayersRef *r,bool *out){F *f=v;assert(owns(f,r));*out=f->remove_ret;return event(f,'K');}
static MarvelOriginalRemovePlayerOps ops(F *f){
 f->r=(MarvelOriginalScenePlayersRef){ref(f,0),ref(f,1),ref(f,2)};
 return (MarvelOriginalRemovePlayerOps){f,owns,contains,get_item,enumerator,next,current,cast_object,camera,remove_target,set_active,cast_player,removed,dispose,clear,remove_key};
}
static unsigned run(F base,const char *trace,bool expect)
{
 F f=base;MarvelOriginalRemovePlayerOps o=ops(&f);bool out=!expect;
 assert(marvel_original_scene_remove_player(&f.r,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&out==expect&&!strcmp(f.trace,trace));
 if(f.found)assert(f.disposed&&f.cleared==1&&f.disabled==f.n&&f.removed==f.n&&f.items==2);
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){
  F fail=base;fail.fail_at=i;o=ops(&fail);out=!expect;
  assert(marvel_original_scene_remove_player(&fail.r,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&out!=expect);
  assert(!strncmp(fail.trace,trace,i));
  if(fail.entered)assert(fail.disposed);
  ++passed;
 }
 return passed;
}
static bool lookup(void *v,const MarvelOriginalScenePlayersRef *r,bool *found,Ref *list){F *f=v;assert(owns(f,r));*found=f->found;*list=ref(f,3);return event(f,'D');}
static bool owns_list(void *v,const MarvelOriginalScenePlayersRef *r,Ref l){F *f=v;return owns(f,r)&&eq(l,ref(f,3));}
static bool step(void *v,Ref l,size_t i,bool *end,Ref *p){F *f=v;assert(eq(l,ref(f,3))&&i==0);*end=false;*p=ref(f,6);return event(f,'J');}
static bool preferred(void *v,Ref p,bool *out){F *f=v;assert(eq(p,ref(f,6)));*out=true;return event(f,'Y');}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true},"CK",false);
 passed+=run((F){.own=true,.remove_ret=true},"CK",true);
 passed+=run((F){.own=true,.found=true},"CIENFILK",true);
 passed+=run((F){.own=true,.found=true,.n=2,.camera={true,false}},"CIENUGVTAPRNUGVAPRNFILK",true);
 F f={.own=true,.found=true,.n=1,.null_current=true,.camera={true}};MarvelOriginalRemovePlayerOps o=ops(&f);bool out=true;
 assert(marvel_original_scene_remove_player(&f.r,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&out&&f.disposed&&!strcmp(f.trace,"CIENUGVTF"));++passed;
 f=(F){.own=true};o=ops(&f);MarvelOriginalScenePlayersRef bad=f.r;bad.dictionary.lifetime++;
 assert(marvel_original_scene_remove_player(&bad,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&out&&!f.used);++passed;
 MarvelOriginalScenePlayersOps p={.ctx=&f,.owns_scene=owns,.try_get_value=lookup,.owns_list=owns_list,.find_step=step,.is_active_player_object=preferred};
 assert(marvel_original_scene_has_player(&f.r,&p,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!out&&!strcmp(f.trace,"D"));++passed;
 f.used=0;f.found=true;
 assert(marvel_original_scene_has_player(&f.r,&p,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&out&&!strcmp(f.trace,"DJY"));++passed;
 printf("PASS %u shared original Scene remove/has player cases\n",passed);return 0;
}
