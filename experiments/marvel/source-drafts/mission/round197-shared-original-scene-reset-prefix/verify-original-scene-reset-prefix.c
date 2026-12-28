#include "marvel_original_scene_reset_prefix.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int id[40];bool own,hud,spawn_start,cutscene_disabled,disabled,paused,connected,remote,enter_fail_acquired,enter_fail_unacquired;
 unsigned cache_open,cache_closed,cache_iter,cache_resets,player_open,player_closed,player_iter,player_resets,players,spawn_sets,registry_clears,locks,unlocks,obj_open,obj_closed,obj_iter,objects,actor_reads,unregisters,registrations,active_writes,hud_sets,used,fail,network_reads;
 Ref actor_scene;
 MarvelOriginalRegistryClearOps registry;MarvelOriginalGameObjectSceneOps actor;
 char trace[180];
}F;
static Ref ref(F*f,int i){return (Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool owns_scene(void*v,Ref s){F*f=v;return f->own&&eq(s,ref(f,0));}
static bool owns_prefix(void*v,const MarvelOriginalSceneResetPrefixRef*r){F*f=v;return owns_scene(v,r->scene)&&eq(r->actual_reset_occurrence,ref(f,1));}
#define SETB(name,ch) static bool name(void*v,Ref s,bool b){assert(owns_scene(v,s)&&!b);return visit(v,ch);}
SETB(request,'R') SETB(animation,'A') SETB(started,'S') SETB(attempted,'t') SETB(sustain,'u') SETB(joining,'j') SETB(invert,'i')
static bool owns_cache(void*v,const MarvelOriginalSceneCacheRef*r){F*f=v;return owns_scene(v,r->scene)&&eq(r->dictionary,ref(f,2));}
static bool cache_values(void*v,Ref d,Ref*out){F*f=v;assert(eq(d,ref(f,2)));*out=ref(f,3);return visit(f,'V');}
static bool cache_en(void*v,Ref l,Ref*out){F*f=v;assert(eq(l,ref(f,3)));if(!visit(f,'E'))return false;f->cache_open++;*out=ref(f,4);return true;}
static bool cache_next(void*v,Ref e,bool*out){F*f=v;assert(eq(e,ref(f,4)));*out=f->cache_iter++==0;return visit(f,'n');}
static bool cache_current(void*v,Ref e,Ref*out){F*f=v;assert(eq(e,ref(f,4)));*out=ref(f,5);return visit(f,'c');}
static bool cache_updated(void*v,Ref c,bool b){F*f=v;assert(eq(c,ref(f,5))&&!b);return visit(f,'f');}
static bool cache_objects(void*v,Ref c,Ref*out){F*f=v;assert(eq(c,ref(f,5)));*out=ref(f,6);return visit(f,'O');}
static bool cache_clear(void*v,Ref l){F*f=v;assert(eq(l,ref(f,6)));if(!visit(f,'C'))return false;f->cache_resets++;return true;}
static bool cache_close(void*v,Ref e){F*f=v;assert(eq(e,ref(f,4)));f->cache_closed++;return visit(f,'D');}
static bool manager(void*v,Ref*out){F*f=v;*out=ref(f,7);return visit(f,'M');}
static bool players(void*v,Ref m,Ref*out){F*f=v;assert(eq(m,ref(f,7)));*out=ref(f,8);return visit(f,'P');}
static bool player_en(void*v,Ref l,Ref*out){F*f=v;assert(eq(l,ref(f,8)));if(!visit(f,'e'))return false;f->player_open++;*out=ref(f,9);return true;}
static bool player_next(void*v,Ref e,bool*out){F*f=v;assert(eq(e,ref(f,9)));*out=f->player_iter++<f->players;return visit(f,'m');}
static bool player_current(void*v,Ref e,Ref*out){F*f=v;assert(eq(e,ref(f,9))&&f->player_iter<=2&&f->player_iter>0);*out=ref(f,9+(int)f->player_iter);return visit(f,'p');}
static bool player_reset(void*v,Ref p){F*f=v;assert(eq(p,ref(f,10))||eq(p,ref(f,11)));if(!visit(f,'r'))return false;f->player_resets++;return true;}
static bool player_close(void*v,Ref e){F*f=v;assert(eq(e,ref(f,9)));f->player_closed++;return visit(f,'d');}
static bool spawn_start(void*v,Ref s,bool*out){F*f=v;assert(owns_scene(v,s));*out=f->spawn_start;return visit(f,'s');}
static bool owns_spawn(void*v,const MarvelOriginalSpawnLockRef*r){F*f=v;return f->own&&r->scene==ref(f,0).object&&r->scene_lifetime==ref(f,0).lifetime&&r->requests==ref(f,12).object&&r->requests_lifetime==ref(f,12).lifetime;}
static bool set_enabled(void*v,const MarvelOriginalSpawnLockRef*r,bool b){F*f=v;assert(owns_spawn(v,r)&&b==(f->spawn_sets?true:f->spawn_start));if(!visit(f,'B'))return false;f->spawn_sets++;return true;}
static bool requests(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,12);return visit(f,'Q');}
static bool clear_requests(void*v,Ref l){F*f=v;assert(eq(l,ref(f,12)));return visit(f,'q');}
static bool game(void*v,Ref*out){F*f=v;*out=ref(f,13);return visit(f,'G');}
static bool cutscene_disabled(void*v,Ref r,bool*out){F*f=v;assert(eq(r,ref(f,13)));*out=f->cutscene_disabled;return visit(f,'g');}
static bool players_map(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,14);return visit(f,'W');}
static bool map_clear(void*v,Ref m){F*f=v;assert(eq(m,ref(f,14)));return visit(f,'w');}
static bool get_hud(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=f->hud?ref(f,15):(Ref){0};return visit(f,'H');}
static bool hud_set(void*v,Ref h,bool x){F*f=v;assert(eq(h,ref(f,15)));if(!visit(f,'h'))return false;f->paused=x;f->hud_sets++;return true;}
static bool read_disabled(void*v,Ref s,bool*out){F*f=v;assert(owns_scene(v,s));*out=f->disabled;return visit(f,'b');}
static bool write_disabled(void*v,Ref s,bool x){F*f=v;assert(owns_scene(v,s));if(!visit(f,'X'))return false;f->disabled=x;return true;}
static bool network(void*v,Ref*out){F*f=v;*out=ref(f,16+(int)f->network_reads++);return visit(f,'N');}
static bool connected(void*v,Ref n,bool*out){F*f=v;assert(eq(n,ref(f,16)));*out=f->connected;return visit(f,'k');}
static bool remotes(void*v,Ref n,bool*out){F*f=v;assert(eq(n,ref(f,17)));*out=f->remote;return visit(f,'r');}
static bool hud_paused(void*v,Ref h,bool*out){F*f=v;assert(eq(h,ref(f,15)));*out=f->paused;return visit(f,'h');}
static bool active(void*v,Ref s){F*f=v;assert(owns_scene(v,s));if(!visit(f,'Z'))return false;f->active_writes++;return true;}
static bool alpha(void*v,Ref s){assert(owns_scene(v,s));return visit(v,'a');}
static bool get_registry(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,18);return visit(f,'Y');}
static bool owns_registry(void*v,Ref r){F*f=v;return f->own&&eq(r,ref(f,18));}
static bool registry_map(void*v,Ref r,Ref*out){F*f=v;assert(owns_registry(v,r));*out=ref(f,19);return visit(f,'y');}
static bool registry_clear(void*v,Ref m){F*f=v;assert(eq(m,ref(f,19)));if(!visit(f,'K'))return false;f->registry_clears++;return true;}
static bool bind_registry(void*v,Ref r,const MarvelOriginalRegistryClearOps**out){F*f=v;assert(owns_registry(v,r));*out=&f->registry;return visit(f,'J');}
static bool mutex(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,20);return visit(f,'L');}
static bool enter(void*v,Ref m,bool*out){F*f=v;assert(eq(m,ref(f,20)));bool ok=visit(f,'l');*out=f->enter_fail_acquired||(!f->enter_fail_unacquired&&ok);if(*out)f->locks++;return ok&&!f->enter_fail_acquired&&!f->enter_fail_unacquired;}
static bool exit_lock(void*v,Ref m){F*f=v;assert(eq(m,ref(f,20)));f->unlocks++;return visit(f,'x');}
static bool object_list(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,21);return visit(f,'F');}
static bool obj_en(void*v,Ref l,Ref*out){F*f=v;assert(eq(l,ref(f,21)));if(!visit(f,'E'))return false;f->obj_open++;*out=ref(f,22);return true;}
static bool obj_next(void*v,Ref e,bool*out){F*f=v;assert(eq(e,ref(f,22)));*out=f->obj_iter++<f->objects;return visit(f,'n');}
static bool obj_current(void*v,Ref e,Ref*out){F*f=v;assert(eq(e,ref(f,22))&&f->obj_iter<=2&&f->obj_iter>0);*out=ref(f,22+(int)f->obj_iter);return visit(f,'c');}
static bool obj_close(void*v,Ref e){F*f=v;assert(eq(e,ref(f,22)));f->obj_closed++;return visit(f,'D');}
static bool actor_get(void*v,Ref d,Ref*out){F*f=v;assert(eq(d,ref(f,23))||eq(d,ref(f,24)));f->actor_reads++;*out=eq(d,ref(f,23))?ref(f,25):(Ref){0};return visit(f,'o');}
static bool owns_actor(void*v,Ref a){F*f=v;return f->own&&eq(a,ref(f,25));}
static bool bind_actor(void*v,Ref r,const MarvelOriginalGameObjectSceneOps**out){F*f=v;assert(owns_actor(v,r));*out=&f->actor;return visit(f,'z');}
static bool scene_field(void*v,Ref r,Ref*out){F*f=v;assert(owns_actor(v,r));*out=f->actor_scene;return visit(f,'s');}
static bool unregister(void*v,Ref r,bool b){F*f=v;assert(owns_actor(v,r)&&!b);if(!visit(f,'U'))return false;f->unregisters++;return true;}
static bool scene_store(void*v,Ref a,Ref s){F*f=v;assert(owns_actor(v,a)&&owns_scene(v,s));if(!visit(f,'T'))return false;f->actor_scene=s;return true;}
static bool id(void*v,Ref a,MarvelOriginalGroupGuid*out){assert(owns_actor(v,a));*out=(MarvelOriginalGroupGuid){.a=7};return visit(v,'I');}
static bool reg(void*v,Ref a,MarvelOriginalGroupGuid id){F*f=v;assert(owns_actor(v,a)&&id.a==7);if(!visit(f,'R'))return false;f->registrations++;return true;}
static MarvelOriginalSceneResetPrefixOps ops(F*f){
 f->registry=(MarvelOriginalRegistryClearOps){f,owns_registry,registry_map,registry_clear};
 f->actor=(MarvelOriginalGameObjectSceneOps){f,owns_actor,scene_field,unregister,scene_store,id,reg};f->actor_scene=ref(f,0);
 return (MarvelOriginalSceneResetPrefixOps){f,owns_prefix,request,animation,started,manager,players,player_en,player_next,player_current,player_close,player_reset,spawn_start,requests,clear_requests,game,cutscene_disabled,attempted,players_map,map_clear,active,sustain,joining,alpha,invert,get_registry,bind_registry,mutex,enter,exit_lock,object_list,obj_en,obj_next,obj_current,obj_close,actor_get,bind_actor};
}
static MarvelOriginalScenePauseOps pops(F*f){return(MarvelOriginalScenePauseOps){f,owns_scene,network,connected,remotes,get_hud,hud_paused,hud_set,read_disabled,write_disabled};}
static MarvelOriginalRepresentativeResult run(F*f){
 MarvelOriginalSceneResetPrefixOps o=ops(f);MarvelOriginalSceneResetPrefixRef r={ref(f,0),ref(f,1)};
 MarvelOriginalSceneCacheRef c={ref(f,0),ref(f,2)};
 MarvelOriginalSceneCacheOps co={f,owns_cache,cache_values,cache_en,cache_next,cache_current,cache_updated,cache_objects,cache_clear,cache_close};
 MarvelOriginalSpawnLockRef s={ref(f,0).object,ref(f,0).lifetime,ref(f,12).object,ref(f,12).lifetime,ref(f,30).object,ref(f,31).object};
 MarvelOriginalSpawnLockOps so={.ctx=f,.owns=owns_spawn,.set_enabled=set_enabled};
 MarvelOriginalScenePauseOps p=pops(f);
 return marvel_original_scene_reset_prefix(&r,&o,&c,&co,&s,&so,&p);
}
static unsigned check(F seed,const char*trace){
 F f=seed;assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(strcmp(f.trace,trace)){fprintf(stderr,"got=%s\n",f.trace);assert(false);}
 assert(f.cache_resets==1&&f.player_resets==f.players&&f.spawn_sets==(f.cutscene_disabled?2u:1u)&&f.active_writes==1&&f.registry_clears==1&&f.locks==1&&f.unlocks==1&&f.actor_reads==(f.objects?f.objects+1:0)&&f.unregisters==(f.objects?1u:0u)&&f.registrations==(f.objects?1u:0u)&&!f.network_reads);
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x=seed;x.fail=i;assert(run(&x)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.cache_open==x.cache_closed&&x.player_open==x.player_closed&&x.obj_open==x.obj_closed&&x.locks==x.unlocks);n++;}
 return n;
}
int main(void){
 unsigned n=check((F){.own=true,.players=2,.objects=2,.hud=true,.cutscene_disabled=true},"RASVEncfOCnDMPemprmprmdsBQqGgBtWwHHhXbZujaiYJyKLlFEncoozsUTsIRnconDx");
 n+=check((F){.own=true,.spawn_start=true},"RASVEncfOCnDMPemdsBQqGgtWwHXbZujaiYJyKLlFEnDx");
 F f={.own=true,.enter_fail_acquired=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.locks==1&&f.unlocks==1&&!f.obj_open);n++;
 f=(F){.own=true,.enter_fail_unacquired=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.locks&&!f.unlocks&&!f.obj_open);n++;
 f=(F){.own=true,.hud=true,.paused=true,.connected=true,.remote=true};MarvelOriginalScenePauseOps p=pops(&f);bool out=true;
 assert(marvel_original_scene_get_paused(ref(&f,0),&p,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!out&&!strcmp(f.trace,"NkNr"));n++;
 f=(F){.own=true,.hud=true,.paused=true};p=pops(&f);assert(marvel_original_scene_set_pause_disabled(ref(&f,0),&p,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!f.paused&&f.hud_sets==1&&!strcmp(f.trace,"XbNkHHhHHh"));n++;
 f=(F){.own=true,.hud=true,.disabled=true};p=pops(&f);assert(marvel_original_scene_set_paused(ref(&f,0),&p,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!f.hud_sets&&!strcmp(f.trace,"b"));n++;
 printf("PASS %u original shared Scene.Reset prefix cases\n",n);
}
