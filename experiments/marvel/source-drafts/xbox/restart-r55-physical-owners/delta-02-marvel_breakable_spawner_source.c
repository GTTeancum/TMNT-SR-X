#include "marvel_breakable_spawner_source.h"
#include <math.h>
#include <limits.h>
#include <string.h>
static bool fail(MarvelBreakableSpawnerSource*s){if(s)s->failed=true;return false;}
static bool same(const MarvelBreakableSpawnRef*a,const MarvelBreakableSpawnRef*b){return a&&b&&a->object==b->object&&a->scene==b->scene&&a->member==b->member&&a->incarnation==b->incarnation&&!memcmp(a->guid,b->guid,16);}
static bool ref(MarvelBreakableSpawnerSource*s,const MarvelBreakableSpawnRef*r){return r&&r->object&&r->member&&r->incarnation&&r->scene==s->self.scene&&s->ops->owns_member(s->ops->ctx,s,r);}
static bool visit(MarvelBreakableSpawnerSource*s,MarvelBreakableSpawnVisit v){return s&&s->constructed&&!s->failed&&s->ops&&ref(s,&s->self)&&s->ops->owns_visit(s->ops->ctx,s,v);}
static bool base(MarvelBreakableSpawnerSource*s,MarvelBreakableSpawnVisit v,float dt,int a,const void*p){return s->ops->base_visit(s->ops->ctx,s,v,dt,a,NULL,p);}
bool marvel_breakable_spawner_prepare(MarvelBreakableSpawnerSource*s,const MarvelBreakableSpawnerOps*o,MarvelBreakableSpawnRef self,MarvelBreakableSpawnSettings settings,MarvelBreakableSpawnRef*a,size_t ac,uint8_t(*g)[16],size_t gc,MarvelBreakableSpawnRef*c,size_t cc){
 if(!s||s->constructed||!o||!a||!ac||!g||!gc||!c||!cc||!isfinite(settings.initial_delay)||!isfinite(settings.delay_min)||!isfinite(settings.delay_max)||settings.delay_min>settings.delay_max||
 !o->owns_visit||!o->base_visit||!o->bind_spawned_animation_source||!o->link_message48||!o->read_editor||!o->read_authority||!o->read_group_id||!o->read_group_present||!o->read_active_scene||!o->read_group_count||!o->resolve_group_member||
 !o->read_group_guid||!o->owns_member||!o->read_member_active||!o->set_member_active||!o->send_direct||!o->member_reset||!o->member_post_reset||!o->random_index||!o->random_delay||
 !o->spawned_animation_empty||!o->send_self||!o->send_all48||!o->add_current_camera_wave||!o->play_spawned_animation||!o->read_visibility||
 !o->read_animation_finished||!o->current_is_source_idle||!o->current_is_spawned||!o->cooldown_animation_empty||!o->read_idle_name||!o->read_horizontal_flipped||!o->has_animation_name||!o->play_animation_name)return false;
 *s=(MarvelBreakableSpawnerSource){.ops=o,.settings=settings,.self=self,.active=a,.active_cap=ac,.spawned=g,.spawned_cap=gc,.candidates=c,.candidate_cap=cc,.constructed=true};
 return ref(s,&s->self)||fail(s);
}
bool marvel_breakable_spawner_init(MarvelBreakableSpawnerSource*s){if(!visit(s,MBS_INIT)||s->initialized||!base(s,MBS_INIT,0,0,NULL)||!s->ops->bind_spawned_animation_source(s->ops->ctx,s))return fail(s);s->initialized=true;return true;}
static bool group(MarvelBreakableSpawnerSource*s,size_t*n){
 bool present;uint64_t scene=0;const uint8_t*name=NULL;size_t size=0;*n=0;
 if(!s->ops->read_group_id(s->ops->ctx,s,&name,&size)||(size&&!name))return false;
 if(!size)return true;
 if(!s->ops->read_group_present(s->ops->ctx,s,&present))return false;
 if(!present)return true;
 return s->ops->read_active_scene(s->ops->ctx,s,&scene)&&scene==s->self.scene&&s->ops->read_group_count(s->ops->ctx,s,n);
}
/* Exact #4185 source GetIdleAnim: concat original authored ID + literal
   "flip" before HorizontalFlipped; true tests actual animator name. */
static bool play_idle(MarvelBreakableSpawnerSource*s){
 const uint8_t*name=NULL;size_t n=0;bool flipped,has;
 uint8_t alternate[512];
 if(!s->ops->read_idle_name(s->ops->ctx,s,&name,&n)||!name||n>sizeof alternate-4)return false;
 memcpy(alternate,name,n);memcpy(alternate+n,"flip",4);
 if(!s->ops->read_horizontal_flipped(s->ops->ctx,s,&flipped))return false;
 if(flipped){
    if(!s->ops->has_animation_name(s->ops->ctx,s,alternate,n+4,&has))return false;
    if(has)return s->ops->play_animation_name(s->ops->ctx,s,alternate,n+4,false,1.f);
 }
 return s->ops->read_idle_name(s->ops->ctx,s,&name,&n)&&name&&s->ops->play_animation_name(s->ops->ctx,s,name,n,false,1.f);
}
bool marvel_breakable_spawner_reset(MarvelBreakableSpawnerSource*s){
 if(!visit(s,MBS_RESET)||!s->initialized||!base(s,MBS_RESET,0,0,NULL))return fail(s);
 s->active_count=s->spawned_count=0;bool editor;size_t n;
 if(!s->ops->read_editor(s->ops->ctx,&editor))return fail(s);if(editor)return true;
 if(!group(s,&n))return fail(s);
 for(size_t i=0;i<n;i++){bool found;uint8_t key[16];MarvelBreakableSpawnRef r={0};if(!s->ops->read_group_guid(s->ops->ctx,s,i,key)||!s->ops->resolve_group_member(s->ops->ctx,s,i,&found,&r))return fail(s);if(!found)continue;
 if(!ref(s,&r)||memcmp(key,r.guid,16)||!s->ops->set_member_active(s->ops->ctx,&r,false)||!s->ops->send_direct(s->ops->ctx,s,&r,35,false,false))return fail(s);}
 return true;
}
bool marvel_breakable_spawner_uninit(MarvelBreakableSpawnerSource*s){if(!visit(s,MBS_UNINIT)||!s->initialized||!base(s,MBS_UNINIT,0,0,NULL))return fail(s);s->active_count=s->spawned_count=0;s->initialized=false;return true;}
bool marvel_breakable_spawner_add_links(MarvelBreakableSpawnerSource*s){return (visit(s,MBS_ADD_LINKS)&&base(s,MBS_ADD_LINKS,0,0,NULL)&&s->ops->link_message48(s->ops->ctx,s))||fail(s);}
bool marvel_breakable_spawner_tick(MarvelBreakableSpawnerSource*s,float dt){if(!visit(s,MBS_TICK)||!isfinite(dt)||!base(s,MBS_TICK,dt,0,NULL))return fail(s);
 for(size_t i=s->active_count;i-->0;){bool active;if(!ref(s,s->active+i)||!s->ops->read_member_active(s->ops->ctx,s->active+i,&active))return fail(s);
 if(!active){memmove(s->active+i,s->active+i+1,(s->active_count-i-1)*sizeof *s->active);--s->active_count;}}return true;}
static bool seen(MarvelBreakableSpawnerSource*s,const uint8_t*g){for(size_t i=0;i<s->spawned_count;i++)if(!memcmp(s->spawned[i],g,16))return true;return false;}
static bool spawn(MarvelBreakableSpawnerSource*s){if(!s->next.object)return true;
 MarvelBreakableSpawnRef target=s->next;uint64_t before=s->spawn123_visits;
 return before!=UINT64_MAX&&ref(s,&target)&&s->ops->send_self(s->ops->ctx,s,123,&target,true,true)&&
    s->spawn123_visits==before+1&&same(&target,&s->last_spawn123)&&same(&target,&s->next)&&
    s->ops->add_current_camera_wave(s->ops->ctx,s,&s->next);}
static bool do_spawn(MarvelBreakableSpawnerSource*s){
 bool auth;if(!s->ops->read_authority(s->ops->ctx,s,&auth))return false;
 if(auth){if(s->settings.max_active<=0||s->active_count>=(size_t)s->settings.max_active){s->local_timer=.1f;return true;}
 size_t n,count=0;if(!group(s,&n))return false;
 for(size_t i=0;i<n;i++){bool found,on;uint8_t key[16];MarvelBreakableSpawnRef r={0};
 if(!s->ops->read_group_guid(s->ops->ctx,s,i,key))return false;
 if(s->settings.spawn_all_once){
    if(seen(s,key))continue;
    /* Original get_Key occurs again for live scene lookup. */
    uint8_t again[16];if(!s->ops->read_group_guid(s->ops->ctx,s,i,again)||memcmp(key,again,16))return false;
 }
 if(!s->ops->resolve_group_member(s->ops->ctx,s,i,&found,&r))return false;if(!found)continue;
 if(!ref(s,&r)||memcmp(key,r.guid,16))return false;if(!s->ops->read_member_active(s->ops->ctx,&r,&on))return false;
 if(on)continue;if(count==s->candidate_cap)return false;s->candidates[count++]=r;}
 s->next=(MarvelBreakableSpawnRef){0};if(count){int32_t i;bool empty;if(count>INT32_MAX||!s->ops->random_index(s->ops->ctx,0,(int32_t)count-1,&i)||i<0||(size_t)i>=count)return false;s->next=s->candidates[i];
 if(!s->ops->spawned_animation_empty(s->ops->ctx,s,&empty))return false;
 if(empty){if(!spawn(s))return false;}else if(!s->ops->send_self(s->ops->ctx,s,122,NULL,true,true))return false;}}
 return s->ops->random_delay(s->ops->ctx,s->settings.delay_min,s->settings.delay_max,&s->local_timer)&&isfinite(s->local_timer);
}
bool marvel_breakable_spawner_message(MarvelBreakableSpawnerSource*s,int msg,const MarvelBreakableSpawnRef*sender,const MarvelBreakableSpawnRef*member,const void*payload){
 if(!visit(s,MBS_MESSAGE)||!s->ops->base_visit(s->ops->ctx,s,MBS_MESSAGE,0,msg,sender,payload))return fail(s);
 if(msg==48){bool auth,empty;if(!s->ops->read_authority(s->ops->ctx,s,&auth))return fail(s);if(auth||!same(sender,&s->self))return true;
 return (s->ops->spawned_animation_empty(s->ops->ctx,s,&empty)&&(empty||s->ops->play_spawned_animation(s->ops->ctx,s)))||fail(s);}
 if(msg==122)return s->ops->play_spawned_animation(s->ops->ctx,s)||fail(s);
 if(msg!=123)return true;
 const MarvelBreakableSpawnRef*r=member;bool auth;if(!ref(s,r)||!s->ops->read_authority(s->ops->ctx,s,&auth)||s->active_count==s->active_cap)return fail(s);
 if(auth&&!s->ops->send_all48(s->ops->ctx,s,true,true))return fail(s);
 s->active[s->active_count++]=*r;
 if(s->settings.spawn_all_once&&!seen(s,r->guid)){if(s->spawned_count==s->spawned_cap)return fail(s);memcpy(s->spawned[s->spawned_count++],r->guid,16);}
 if(s->spawn123_visits==UINT64_MAX||!s->ops->member_reset(s->ops->ctx,r)||!s->ops->member_post_reset(s->ops->ctx,r)||!s->ops->set_member_active(s->ops->ctx,r,true)||!s->ops->send_direct(s->ops->ctx,s,r,36,false,false))return fail(s);
 s->last_spawn123=*r;++s->spawn123_visits;return true;
}
bool marvel_breakable_spawner_anim_custom(MarvelBreakableSpawnerSource*s,int type,const void*p){bool auth;if(!visit(s,MBS_ANIM_CUSTOM)||!base(s,MBS_ANIM_CUSTOM,0,type,p))return fail(s);if(type!=4)return true;return (s->ops->read_authority(s->ops->ctx,s,&auth)&&(!auth||spawn(s)))||fail(s);}
bool marvel_breakable_spawner_idle(MarvelBreakableSpawnerSource*s,unsigned phase,float dt){if(!visit(s,MBS_IDLE)||!isfinite(dt)||!base(s,MBS_IDLE,dt,(int)phase,NULL))return fail(s);
 if(phase==0){s->local_timer=s->settings.initial_delay;return true;}if(phase!=1)return true;
 bool visible,finished,idle;if(!s->ops->read_visibility(s->ops->ctx,s,s->settings.fully_visible,&visible))return fail(s);
 if(!visible)s->local_timer=s->settings.initial_delay>0?s->settings.initial_delay:dt;
 s->local_timer-=dt;if(s->local_timer<0&&!do_spawn(s))return fail(s);
 if(!s->ops->read_animation_finished(s->ops->ctx,s,&finished))return fail(s);
 return (!finished||(s->ops->current_is_source_idle(s->ops->ctx,s,&idle)&&(idle||play_idle(s))))||fail(s);
}
bool marvel_breakable_spawner_cooldown(MarvelBreakableSpawnerSource*s,unsigned phase,float dt){(void)dt;if(!visit(s,MBS_COOLDOWN))return fail(s);if(phase!=1)return true;bool finished,current,empty;
 if(!s->ops->read_animation_finished(s->ops->ctx,s,&finished))return fail(s);if(!finished)return true;
 if(!s->ops->current_is_spawned(s->ops->ctx,s,&current))return fail(s);if(!current)return true;
 if(!s->ops->cooldown_animation_empty(s->ops->ctx,s,&empty))return fail(s);
 return (empty||play_idle(s))||fail(s);
}

bool marvel_breakable_spawner_wave_flag(MarvelBreakableSpawnerSource*s,unsigned which,bool(*read_base)(void*,bool*),void*u,bool*out)
{
 if(!out||which>2||!visit(s,MBS_FLAGS))return fail(s);
 if(!which){*out=false;return true;}
 bool base_value;if(!read_base||!read_base(u,&base_value))return fail(s);
 *out=base_value||s->active_count>0;return true;
}
