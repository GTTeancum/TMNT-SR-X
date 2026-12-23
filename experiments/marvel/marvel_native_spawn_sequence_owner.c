#include "marvel_native_spawn_sequence_owner.h"
#include <stdlib.h>
#include <string.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1u}
static const char root[]="SpawnSequences\\SpawnSequences";
static void free_catalog(MarvelCookedSpawnSequences*c){free(c->rows);free(c->actions);free(c->fields);memset(c,0,sizeof*c);}
bool marvel_native_spawn_sequence_prepare(MarvelNativeSpawnSequenceOwner*o,const MarvelNativeSpawnSequenceOps*ops,MarvelCookedBytes key,MarvelCookedBytes source,uint64_t gen,uint64_t*serial){
 if(!o||o->preloaded||o->catalog.source.data||!ops||!ops->owns_source||!gen||!serial||*serial==UINT64_MAX||!marvel_cooked_string_equals(key,root)||!source.data||!source.size||!ops->owns_source(ops->ctx,key,source,gen))return false;
 size_t r,a,f;if(!marvel_cooked_spawn_sequence_catalog_extent(source,&r,&a,&f)||!r||r>SIZE_MAX/sizeof(MarvelSpawnSequenceSource)||a>SIZE_MAX/sizeof(MarvelSpawnActionSource)||f>SIZE_MAX/sizeof(MarvelSpawnField))return false;
 MarvelCookedSpawnSequences c={.rows=calloc(r,sizeof*c.rows),.actions=calloc(a?a:1,sizeof*c.actions),.fields=calloc(f?f:1,sizeof*c.fields),.row_capacity=r,.action_capacity=a,.field_capacity=f};
 if(!c.rows||!c.actions||!c.fields||!marvel_cooked_spawn_sequence_catalog_read(source,&c)||c.row_count!=r||c.action_count!=a||c.field_count!=f){free_catalog(&c);return false;}
 /* #8535 Setup enumerates all singleton Items, no source action Init or
  * clone side effect. The actual typed complete source list is resident. */
 *o=(MarvelNativeSpawnSequenceOwner){.ops=ops,.catalog=c,.source_generation=gen,.lease=++*serial,.preloaded=true};return true;
}
bool marvel_native_spawn_sequence_live(const MarvelNativeSpawnSequenceOwner*o){return o&&o->preloaded&&o->source_generation&&o->lease&&o->catalog.source.data&&o->ops&&o->ops->owns_source&&o->ops->owns_source(o->ops->ctx,B("SpawnSequences\\SpawnSequences"),o->catalog.source,o->source_generation);}
static bool trigger(const MarvelSpawnActionSource*a){return a&&marvel_cooked_string_equals(a->tag,"ParisSerializer.SpawnTriggerActionReadWriter");}
static bool invulnerability(const MarvelSpawnActionSource*a){return a&&marvel_cooked_string_equals(a->tag,"ParisSerializer.SpawnInvulnerabilityActionReadWriter");}
bool marvel_native_spawn_sequence_plan(const MarvelNativeSpawnSequenceOwner*o,const MarvelCookedGuid*ids,size_t n,const MarvelSpawnActionSource***out,size_t*count,size_t*matched){
 if(!marvel_native_spawn_sequence_live(o)||(!ids&&n)||!out||!count||!matched)return false;
 size_t total=0,found=0;
 for(size_t i=0;i<n;i++){const MarvelSpawnSequenceSource*r=marvel_cooked_spawn_sequence_catalog_find(&o->catalog,ids+i);if(!r)continue;if(r->action_count>SIZE_MAX-total)return false;total+=r->action_count;found++;}
 if(total>SIZE_MAX/sizeof(MarvelSpawnActionSource*))return false;
 const MarvelSpawnActionSource**v=found?calloc(total?total:1,sizeof*v):NULL;if(found&&!v)return false;
 size_t used=0;
 for(size_t i=0;i<n;i++){
  const MarvelSpawnSequenceSource*r=marvel_cooked_spawn_sequence_catalog_find(&o->catalog,ids+i);if(!r)continue;
  for(size_t j=0;j<r->action_count;j++)v[used++]=o->catalog.actions+r->first_action+j;
  /* Source Add #8222 scans whole combined list after each AddRange;
   * RemoveAt when another trigger, then increments i even after removal. */
  bool seen=false;for(size_t j=0;j<used;j++)if(trigger(v[j])){if(seen){memmove(v+j,v+j+1,(used-j-1)*sizeof*v);v[--used]=NULL;}else seen=true;}
 }
 *out=v;*count=used;*matched=found;return true;
}
static bool actor_live(const MarvelNativeSpawnSequenceOwner*o,SceneObject*a,uint64_t gen,const MarvelCookedGuid*ids,size_t n){return marvel_native_spawn_sequence_live(o)&&a&&gen&&o->ops->owns_actor&&o->ops->owns_actor_ids&&o->ops->owns_actor(o->ops->ctx,a,gen)&&o->ops->owns_actor_ids(o->ops->ctx,a,gen,ids,n);}
bool marvel_native_spawn_sequence_create(MarvelNativeSpawnSequenceOwner*o,SceneObject*a,uint64_t gen,const MarvelCookedGuid*ids,size_t n,uint64_t*serial,MarvelNativeSpawnSequencePlayer*p){
 if(!p||p->created||p->owner||!serial||*serial==UINT64_MAX||(!ids&&n)||n>SIZE_MAX/sizeof(MarvelCookedGuid)||!actor_live(o,a,gen,ids,n))return false;
 const MarvelSpawnActionSource**refs=NULL;size_t count=0,matched=0;
 if(!marvel_native_spawn_sequence_plan(o,ids,n,&refs,&count,&matched))return false;
 MarvelCookedGuid*copy=n?malloc(n*sizeof*copy):NULL;if(n&&!copy){free(refs);return false;}if(n)memcpy(copy,ids,n*sizeof*copy);
 /* Original first found row constructs Player, subsequent found Add;
  * exactly null if none. Source constructor only sets Owner and Add. */
 *p=(MarvelNativeSpawnSequencePlayer){.owner=o,.actor=a,.actor_generation=gen,.lease=matched?++*serial:0,.ids=copy,.id_count=n,.matched_rows=matched,.action_count=count,.actions=refs,.created=true,.present=matched!=0};
 o->live_players++;return true;
}
bool marvel_native_spawn_sequence_player_live(const MarvelNativeSpawnSequencePlayer*p){
 if(!p||!p->created||!p->owner||!p->owner->live_players||!actor_live(p->owner,p->actor,p->actor_generation,p->ids,p->id_count)||p->present!=(p->lease!=0)||p->present!=(p->matched_rows!=0))return false;
 const MarvelSpawnActionSource**r=NULL;size_t n=0,m=0;if(!marvel_native_spawn_sequence_plan(p->owner,p->ids,p->id_count,&r,&n,&m))return false;
 bool ok=n==p->action_count&&m==p->matched_rows&&(!n||(p->actions&&!memcmp(r,p->actions,n*sizeof*r)));free(r);return ok;
}
bool marvel_native_spawn_sequence_reset_initial(MarvelNativeSpawnSequencePlayer*p){
 if(!marvel_native_spawn_sequence_player_live(p))return false;
 if(!p->present)return true; /* source Enemy.Reset null branch */
 /* Reached original first source Reset has no current action, no applied
  * override flags. Do not fake later Stop actions/physics/shadow handling. */
 if(p->have_play_index||p->changed_collisions||p->changed_priority||p->changed_shadow||p->pre_spawn)return false;
 p->previous_timer=p->timer=0;
 for(size_t i=0;i<p->action_count;i++)if(invulnerability(p->actions[i])){
  const MarvelNativeSpawnSequenceOps*ops=p->owner->ops;
  if(!ops->set_invulnerable||!ops->set_invulnerable(ops->ctx,p->actor,p->actor_generation,false))return false;
 }
 p->have_play_index=false;p->play_index=0;p->pre_spawn=false;p->reset_visits++;
 return marvel_native_spawn_sequence_player_live(p);
}
static const MarvelSpawnField *action_field(const MarvelNativeSpawnSequencePlayer*p,const MarvelSpawnActionSource*a,const char*n,MarvelSpawnFieldKind kind){
 const MarvelCookedSpawnSequences*c=&p->owner->catalog;if(a->first_field>c->field_count||a->field_count>c->field_count-a->first_field)return NULL;
 for(size_t i=0;i<a->field_count;i++){const MarvelSpawnField*f=c->fields+a->first_field+i;if(!strcmp(f->name,n)&&f->kind==kind)return f;}return NULL;
}
static bool is_class(const MarvelSpawnActionSource*a,const char*k){return marvel_cooked_string_equals(a->tag,k);}
static bool prefix_action(MarvelNativeSpawnSequencePlayer*p,const MarvelSpawnActionSource*a,bool execute){
 const MarvelNativeSpawnSequenceOps*o=p->owner->ops;SceneObject*actor=p->actor;uint64_t gen=p->actor_generation;void*ctx=o->ctx;
 if(is_class(a,"ParisSerializer.PlayAnimationSpawnActionReadWriter")){
  const MarvelSpawnField*f=action_field(p,a,"Anim",MARVEL_SPAWN_STRING);
  /* #8331 source Start -> PlayAnimation(Anim,false,1), inherited
   * IsDone=true and Stop empty. Actual current source clip required. */
  return f&&a->field_count==1&&o->play_animation&&(!execute||o->play_animation(ctx,actor,gen,f->value.text,false,1.f));
 }
 if(is_class(a,"ParisSerializer.SetShadowVisibilitySpawnActionReadWriter")){
  const MarvelSpawnField*f=action_field(p,a,"IsVisible",MARVEL_SPAWN_FLAG);
  if(!f||a->field_count!=1||!o->toggle_shadow||(f->value.flag&&!o->get_has_shadow))return false;
  if(execute){bool visible=false;if(f->value.flag&&!o->get_has_shadow(ctx,actor,gen,&visible))return false;
   /* #8375 source short circuit IsVisible&&owner.HasShadow; force true. */
   if(!o->toggle_shadow(ctx,actor,gen,visible,true))return false;
   p->changed_shadow=true;p->shadow_override_pending=true;
  }
  return true;
 }
 if(is_class(a,"ParisSerializer.OverrideRenderPrioritySpawnActionReadWriter")){
  const MarvelSpawnField*f=action_field(p,a,"Priority",MARVEL_SPAWN_PRIORITY);
  if(!f||a->field_count!=1||!o->set_render_priority)return false;
  if(execute){if(!o->set_render_priority(ctx,actor,gen,f->value.text))return false;p->changed_priority=true;}
  return true;
 }
 return false; /* reached unfamiliar source prefix MUST have real class */
}
bool marvel_native_spawn_sequence_start_pre_spawn(MarvelNativeSpawnSequencePlayer*p){
 if(!marvel_native_spawn_sequence_player_live(p)||!p->present||p->pre_spawn||p->have_play_index||!p->owner->ops->set_playfield_collision)return false;
 /* First actual Stage01 waiting-state sequence always has source Trigger.
  * Validate all reached class bodies before mutating actual collision. */
 size_t n=0;for(;n<p->action_count&&!trigger(p->actions[n]);n++)if(!prefix_action(p,p->actions[n],false))return false;
 if(n>=p->action_count||n>INT32_MAX)return false;
 p->pre_spawn=true;p->changed_collisions=true;
 if(!p->owner->ops->set_playfield_collision(p->owner->ops->ctx,p->actor,p->actor_generation,false))return false;
 /* #8233 PlayNextActions zeros both timers, sets nullable playIndex 0
  * then increments; actual three prefix Start bodies all immediate done
  * and Stop inherited empty. Actual trigger is retained but never started. */
 p->previous_timer=p->timer=0;p->have_play_index=true;
 for(size_t i=0;i<n;i++){p->play_index=(int32_t)i;if(!prefix_action(p,p->actions[i],true))return false;}
 p->play_index=(int32_t)n;return marvel_native_spawn_sequence_player_live(p);
}
bool marvel_native_spawn_sequence_reset_waiting(MarvelNativeSpawnSequencePlayer*p){
 if(!marvel_native_spawn_sequence_player_live(p))return false;
 if(!p->present)return true;
 if(p->have_play_index&&(!p->pre_spawn||p->play_index<0||(size_t)p->play_index>=p->action_count||!trigger(p->actions[p->play_index])))return false;
 const MarvelNativeSpawnSequenceOps*o=p->owner->ops;SceneObject*a=p->actor;uint64_t gen=p->actor_generation;void*ctx=o->ctx;
 if((p->changed_collisions&&(!o->update_collisions||!o->set_playfield_collision))||(p->changed_priority&&!o->set_render_priority)||(p->changed_shadow&&(!o->read_visible||!o->get_has_shadow||!o->toggle_shadow)))return false;
 p->previous_timer=p->timer=0; /* #8221 before Stop */
 /* Current Trigger.Stop is inherited empty. Original #8227 uses actual
  * forced UpdateCollisions then CollisionMask|1, source priority Clear,
  * shadow restoration (Visible && HasShadow, force=false), invulnerable
  * setter for each retained source action. */
 if(p->changed_collisions){if(!o->update_collisions(ctx,a,gen,true)||!o->set_playfield_collision(ctx,a,gen,true))return false;p->changed_collisions=false;}
 if(p->changed_priority){if(!o->set_render_priority(ctx,a,gen,(MarvelCookedBytes){0}))return false;p->changed_priority=false;}
 if(p->changed_shadow){bool v=false,has=false;if(!o->read_visible(ctx,a,gen,&v)||(v&&!o->get_has_shadow(ctx,a,gen,&has))||!o->toggle_shadow(ctx,a,gen,v&&has,false))return false;p->shadow_override_pending=false;/* source #8227 does NOT clear field _shadowVisibilityOverride; preserve */}
 for(size_t i=0;i<p->action_count;i++)if(invulnerability(p->actions[i]))if(!o->set_invulnerable||!o->set_invulnerable(ctx,a,gen,false))return false;
 p->have_play_index=false;p->play_index=0;p->pre_spawn=false;p->reset_visits++;
 return marvel_native_spawn_sequence_player_live(p);
}
bool marvel_native_spawn_sequence_player_release(MarvelNativeSpawnSequencePlayer*p){
 if(!p||!p->created||!p->owner||!p->owner->live_players||p->have_play_index||p->changed_collisions||p->changed_priority||p->shadow_override_pending||p->pre_spawn)return false;
 p->owner->live_players--;free(p->actions);free(p->ids);memset(p,0,sizeof*p);return true;
}
bool marvel_native_spawn_sequence_release(MarvelNativeSpawnSequenceOwner*o){if(!o||!o->preloaded||o->live_players)return false;free_catalog(&o->catalog);memset(o,0,sizeof*o);return true;}
