#include "marvel_original_layer_object_insertion.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int id[20];bool own,saveable,insert,null_active,null_actor,change_active,bad_scene,fail_enter_acquired;
 int32_t index;Ref active,actor;
 unsigned news,save_writes,base_ct,ctor_completed,adds,inserts,locks,unlocks,actor_reads,scene_sets,base_flags,used,fail;
 MarvelOriginalGameObjectDataCtorOps ctor;MarvelOriginalSceneInsertOps insertion;
 char trace[80];
}F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool owns_layer(void*v,Ref l){F*f=v;return f->own&&eq(l,ref(f,0));}
static bool owns_ctor(void*v,const MarvelOriginalGameObjectDataCtorRef*r){F*f=v;return f->own&&eq(r->data,ref(f,3))&&eq(r->actual_constructor_occurrence,ref(f,4));}
static bool template_empty(void*v,Ref d){F*f=v;assert(eq(d,ref(f,3)));return visit(f,'t');}
static bool save(void*v,Ref d,bool b){F*f=v;assert(eq(d,ref(f,3))&&b==(f->save_writes?f->saveable:true));if(!visit(f,'s'))return false;f->save_writes++;if(f->save_writes==2)f->ctor_completed++;return true;}
static bool scene_owner(void*v,Ref d){F*f=v;assert(eq(d,ref(f,3)));return visit(f,'o');}
static bool base(void*v,Ref d){F*f=v;assert(eq(d,ref(f,3))&&f->save_writes==1);if(!visit(f,'B'))return false;f->base_ct++;return true;}
static bool set_actor(void*v,Ref d,Ref a){F*f=v;assert(eq(d,ref(f,3))&&eq(a,f->null_actor?(Ref){0}:ref(f,5))&&f->base_ct==1);if(!visit(f,'a'))return false;f->actor=a;if(f->change_active)f->active=ref(f,2);return true;}
static bool active(void*v,Ref*out){F*f=v;*out=f->active;return visit(f,'A');}
static bool new_data(void*v,MarvelOriginalGameObjectDataCtorRef*out,const MarvelOriginalGameObjectDataCtorOps**p){F*f=v;if(!visit(f,'N'))return false;f->news++;*out=(MarvelOriginalGameObjectDataCtorRef){ref(f,3),ref(f,4)};*p=&f->ctor;return true;}
static bool owns_insert(void*v,const MarvelOriginalSceneInsertRef*r){F*f=v;return f->own&&eq(r->scene,ref(f,1))&&eq(r->mutex,ref(f,6));}
static bool bind(void*v,Ref s,MarvelOriginalSceneInsertRef*out,const MarvelOriginalSceneInsertOps**p){F*f=v;assert(eq(s,ref(f,1))&&f->ctor_completed==1);if(!visit(f,'G'))return false;*out=(MarvelOriginalSceneInsertRef){f->bad_scene?ref(f,2):s,ref(f,6)};*p=&f->insertion;return true;}
static bool enter(void*v,Ref m,bool*out){F*f=v;assert(eq(m,ref(f,6)));bool ok=visit(f,'L');*out=f->fail_enter_acquired||ok;if(*out)f->locks++;return ok&&!f->fail_enter_acquired;}
static bool exit_lock(void*v,Ref m){F*f=v;assert(eq(m,ref(f,6)));f->unlocks++;return visit(f,'X');}
static bool list(void*v,Ref s,Ref*out){F*f=v;assert(eq(s,ref(f,1)));*out=ref(f,7);return visit(f,'O');}
static bool add(void*v,Ref l,Ref d){F*f=v;assert(eq(l,ref(f,7))&&eq(d,ref(f,3))&&!f->insert);if(!visit(f,'+'))return false;f->adds++;return true;}
static bool insert(void*v,Ref l,int32_t i,Ref d){F*f=v;assert(eq(l,ref(f,7))&&eq(d,ref(f,3))&&f->insert&&i==f->index);if(!visit(f,'I'))return false;f->inserts++;return true;}
static bool actor_get(void*v,Ref d,Ref*out){F*f=v;assert(eq(d,ref(f,3)));*out=f->actor;f->actor_reads++;return visit(f,'g');}
static bool scene_set(void*v,Ref a,Ref s){F*f=v;assert(eq(a,ref(f,5))&&eq(s,ref(f,1)));if(!visit(f,'S'))return false;f->scene_sets++;return true;}
static bool loading(void*v,bool*out){*out=false;return visit(v,'b');}
static bool base_flag(void*v,Ref a,bool b){F*f=v;assert(eq(a,ref(f,5))&&!b);if(!visit(f,'F'))return false;f->base_flags++;return true;}
static bool manager(void*v,Ref*out){F*f=v;*out=ref(f,8);return visit(f,'C');}
static bool editor(void*v,Ref c,bool*out){F*f=v;assert(eq(c,ref(f,8)));*out=false;return visit(f,'e');}
static MarvelOriginalGameObjectLayerInsertionOps ops(F*f){
 f->active=f->null_active?(Ref){0}:ref(f,1);
 f->ctor=(MarvelOriginalGameObjectDataCtorOps){f,owns_ctor,template_empty,save,scene_owner,base,set_actor};
 f->insertion=(MarvelOriginalSceneInsertOps){.ctx=f,.owns=owns_insert,.monitor_enter=enter,.monitor_exit=exit_lock,.get_objects=list,.list_add=add,.list_insert=insert,.get_game_object=actor_get,.set_scene=scene_set,.get_loading_base_scenes=loading,.set_is_base_scene_object=base_flag,.get_context_manager=manager,.get_editor_mode=editor};
 return (MarvelOriginalGameObjectLayerInsertionOps){f,owns_layer,active,new_data,bind};
}
static MarvelOriginalRepresentativeResult run(F*f){
 MarvelOriginalGameObjectLayerInsertionOps o=ops(f);Ref a=f->null_actor?(Ref){0}:ref(f,5);
 return f->insert?marvel_original_game_object_layer_insert_game_object(ref(f,0),&o,f->index,a,f->saveable):
    marvel_original_game_object_layer_add_game_object(ref(f,0),&o,a,f->saveable);
}
static unsigned check(F seed,const char*trace){
 F f=seed;assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,trace));
 assert(f.news==1&&f.ctor_completed==1&&f.save_writes==2&&f.scene_sets==1&&f.base_flags==1&&f.actor_reads==2&&f.locks==1&&f.unlocks==1&&f.inserts==(unsigned)f.insert&&f.adds==(unsigned)!f.insert);
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x=seed;x.fail=i;assert(run(&x)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.locks==x.unlocks);n++;}
 return n;
}
int main(void){
 unsigned n=check((F){.own=true,.insert=true,.saveable=true,.index=0,.change_active=true},"ANtsoBasGLOIgSgbFCeX");
 n+=check((F){.own=true,.saveable=false},"ANtsoBasGLO+gSgbFCeX");
 F f={.own=true,.null_active=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.ctor_completed==1&&!f.locks&&!strcmp(f.trace,"ANtsoBas"));n++;
 f=(F){.own=true,.null_actor=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.ctor_completed==1&&f.adds==1&&f.locks==1&&f.unlocks==1&&!f.scene_sets);n++;
 f=(F){.own=true,.bad_scene=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.ctor_completed==1&&!f.locks);n++;
 f=(F){.own=true,.fail_enter_acquired=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.locks==1&&f.unlocks==1&&!f.adds);n++;
 f=(F){.own=true};MarvelOriginalGameObjectLayerInsertionOps o=ops(&f);Ref stale=ref(&f,0);stale.lifetime++;
 assert(marvel_original_game_object_layer_add_game_object(stale,&o,ref(&f,5),true)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);n++;
 printf("PASS %u original layer add/insert source constructor and dispatch cases\n",n);
}
