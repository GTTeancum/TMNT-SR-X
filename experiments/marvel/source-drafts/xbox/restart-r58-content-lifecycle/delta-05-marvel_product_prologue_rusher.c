#include "marvel_product_prologue_rusher.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define FIELD(name) marvel_stage01_typed_scalar(c,a,"EnemyRusher",name)
#define F(name,out) do{const MarvelCookedRoleField*f=FIELD(name);if(!f||f->kind!=MARVEL_ROLE_F32||f->width!=1)return false;s.out=f->value.floatv[0];}while(0)
#define B(name,out) do{const MarvelCookedRoleField*f=FIELD(name);if(!f||f->kind!=MARVEL_ROLE_BOOL||f->width!=1)return false;s.out=f->value.flag;}while(0)
#define P(name,n,stmt) do{const MarvelCookedRoleField*f=FIELD(name);if(!f||f->kind!=MARVEL_ROLE_F32||f->width!=n)return false;stmt;}while(0)
bool marvel_prologue_rusher_read_source(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a,MarvelPrologueRusherSource*out){
 if(!c||!a||!out||a->type!=MARVEL_COOKED_STAGE_ENEMY_RUSHER)return false;
 MarvelPrologueRusherSource s={0};
 F("AttackDelay",delay);F("AttackStartOffset",offset);F("ExtraAttackSpeedStart",extra_start);F("ExtraAttackSpeedMax",extra_max);F("ExtraAttackSpeedIncrease",extra_inc);
 F("CooldownSpeedFactorIncrease",cool_inc);F("CloseRangeAttackDetectionWidth",close_width);F("HiddenWarningDelay",hidden_delay);
 B("AttackOnceAndDisappear",attack_once);B("AttackWhileMoving",attack_while_moving);B("CanRusherAttack",can_attack);B("RushIgnoreToken",ignore_token);
 B("ShowWarningAnimation",show_warning);B("DamageCreatorOnKO",damage_creator);B("HasSlidingKO",has_sliding);B("RushAimAtPlayer",aim);B("RiderDropsWhileMoving",rider_drops);
 P("CooldownSpeedFactorRange",2,s.cool_min=f->value.floatv[0];s.cool_max=f->value.floatv[1]);
 P("CloseRangeAttackDetectionDepth",2,s.close_min=f->value.floatv[0];s.close_max=f->value.floatv[1]);
 P("CounterAttackCooldown",3,memcpy(s.counter,f->value.floatv,sizeof s.counter));
 const char*keys[]={"RushAttack","ExplodeAttack","CloseRangeAttack","CounterAttack"};
 for(unsigned i=0;i<4;i++){const MarvelCookedRoleField*f=FIELD(keys[i]);if(!f||f->kind!=MARVEL_ROLE_GUID||f->width!=3)return false;s.attack[i]=f;}
 const MarvelCookedRoleField*r=FIELD("RiderPath"),*l=FIELD("LoopSound"),*lanes=FIELD("RushLanesY");
 if(!r||r->kind!=MARVEL_ROLE_STRING||r->width!=1||!l||l->kind!=MARVEL_ROLE_STRING||!lanes||lanes->kind!=MARVEL_ROLE_LIST_COUNT)return false;
 s.rider=r->value.text[0];s.loop_sound=l->value.text[l->width-1];s.lanes=lanes->value.count;
 /* Actual inherited field owner is Character. */
 const MarvelCookedRoleField*w=marvel_stage01_typed_scalar(c,a,"Character","WalkSpeed"),*ac=marvel_stage01_typed_scalar(c,a,"Character","WalkAcceleration");
 if(!w||!ac||w->kind!=MARVEL_ROLE_F32||ac->kind!=MARVEL_ROLE_F32)return false;
 s.walk_speed=w->value.floatv[0];s.walk_accel=ac->value.floatv[0];
 /* Exact current authored no-rider/no-lanes/no-aim subclass scope. */
 if(s.rider.size||s.rider_drops||s.lanes||s.aim||!s.ignore_token||s.has_sliding)return false;
 *out=s;return true;
}
#undef FIELD
#undef F
#undef B
#undef P
static Character*ch(MarvelPrologueRusher*r){return &r->physical->native.common;}
static bool fault(MarvelPrologueRusher*r){if(r){r->failed=true;if(r->physical)r->physical->failed=true;}return false;}
static bool owns(MarvelPrologueRusher*r,MarvelRusherVisit v){return r&&!r->failed&&r->physical&&!r->physical->failed&&r->physical->derived_source_owner==r&&r->physical->typed&&r->physical->typed->type==MARVEL_COOKED_STAGE_ENEMY_RUSHER&&r->ops&&r->ops->owns(r->ops->ctx,r,v);}
#define O(fn,...) r->ops->fn(r->ops->ctx,r, ##__VA_ARGS__)
#define DO(expr) do{if(!(expr))return fault(r);}while(0)
static bool ready_ref(void*ctx,const MarvelNativeAttackOwner*owner,const MarvelCookedRoleField*f,MarvelStage01GlobalAttackCast cast){MarvelPrologueRusher*r=ctx;return owns(r,RUSHER_INIT)&&owner==r->attacks&&f==r->getter_live&&cast==r->getter_cast;}
static bool get_attack(MarvelPrologueRusher*r,unsigned i,const AttackStats**a){
 static const MarvelStage01GlobalAttackCast cast[]={MARVEL_ATTACK_CAST_ENEMY,MARVEL_ATTACK_CAST_MELEE,MARVEL_ATTACK_CAST_ENEMY,MARVEL_ATTACK_CAST_ENEMY};
 if(r->getter_live||!owns(r,RUSHER_INIT)||i>=4)return false;
 r->getter_live=r->authored.attack[i];r->getter_cast=cast[i];size_t ord=0;
 const MarvelOriginalAttackGetterOps ops={.ctx=r,.owns_reached_reference=ready_ref};
 bool ok=marvel_native_attack_owner_read_reached(r->attacks,r->getter_live,cast[i],&ops,&ord,a);
 r->getter_live=NULL;return ok;
}
static void vt_state(Character*c,Scene*s,uint8_t state,int step,float dt){
 MarvelProloguePhysicalCharacter*p=(MarvelProloguePhysicalCharacter*)c;
 MarvelPrologueRusher*r=p->derived_source_owner;if(!r||c->scene!=s||!marvel_prologue_rusher_state(r,state,step==STEP_DESTRUCTOR?4:step,dt))fault(r);
}
bool marvel_prologue_rusher_prepare(MarvelPrologueRusher*r,MarvelProloguePhysicalCharacter*p,const MarvelNativeAttackOwner*a,const MarvelPrologueRusherOps*o){
 if(!r||!p||!a||!o||p->derived_source_owner||!p->factory||!p->factory->layer||p->constructed||p->appended||!o->owns||!o->base_ctor||!o->ctor_inherited_setters||!o->base_lifecycle||!o->base_state||!o->base_attack_state||!o->add_state||!o->add_link||!o->editor_mode||!o->read_enemy_combat_log||!o->resume||!o->shadow||!o->hurt_enabled||!o->has_shadow||!o->get_idle||!o->get_walk||!o->set_current_attack||!o->clear_attack_damage||!o->authority||!o->ready_attack||!o->update_target||!o->read_target||!o->face||!o->is_facing||!o->camera||!o->warning_play||!o->warning_tick||!o->warning_hide||!o->move||!o->read_attack_cooldown||!o->set_attack_cooldown_override||!o->clear_attack_loop_timer||!o->read_ranged_count||!o->read_visible||!o->read_wall_collision||!o->play_loop_sound||!o->despawn||!o->owns_animation_delivery||!o->base_animation_delivery||!o->base_custom_message||!o->base_message||!o->remote_role||!o->message_target||!o->set_target||!o->counter_cooldown)return false;
 MarvelPrologueRusherSource authored;if(!marvel_prologue_rusher_read_source(p->factory->layer->catalog,p->typed,&authored))return false;
 *r=(MarvelPrologueRusher){.physical=p,.ops=o,.attacks=a,.authored={.delay=.15f,.offset=50,.extra_max=100,.cool_min=1,.cool_max=3,.close_width=80,.close_min=-12,.close_max=12,.hidden_delay=1.1f,.counter={.2f,.2f,.2f},.can_attack=true,.ignore_token=true,.show_warning=true},.delay_present=true,.cooldown_factor=1};
 p->derived_source_owner=r;
 DO(owns(r,RUSHER_CTOR));
 /* actual List<Guid> root, no elements; independent identity per ctor */
 r->rider_guids=calloc(1,sizeof(*r->rider_guids));DO(r->rider_guids);
 DO(O(base_ctor,&r->base_vt)&&r->base_vt&&r->base_vt->runState);
 DO(O(ctor_inherited_setters,false,false,250));
 /* The exact separately decoded typed Read #317 now publishes source fields. */
 r->authored=authored;r->vt=*r->base_vt;r->vt.runState=vt_state;ch(r)->cvt=&r->vt;r->prepared=true;return true;
}
bool marvel_prologue_rusher_init(MarvelPrologueRusher*r){
 if(!owns(r,RUSHER_INIT)||!r->prepared||r->initialized)return fault(r);
 DO(O(base_lifecycle,RUSHER_INIT));bool editor;
 DO(O(editor_mode,&editor));
 if(!editor){DO(get_attack(r,0,&r->rush));DO(get_attack(r,1,&r->explode));DO(get_attack(r,2,&r->close));DO(get_attack(r,3,&r->counter));}
 if(!editor)r->drop_count=0;r->initialized=true;return true;
}
bool marvel_prologue_rusher_reset(MarvelPrologueRusher*r){
 if(!owns(r,RUSHER_RESET)||!r->initialized)return fault(r);
 DO(O(base_lifecycle,RUSHER_RESET));Character*c=ch(r);
 r->first=true;r->rush_flipped=c->obj.flipped;r->extra=fminf(r->authored.extra_start,r->authored.extra_max);r->cooldown_factor=r->authored.cool_min;r->delayed_rider=0;r->drop_count=0;r->delay_present=false;
 bool editor;DO(O(editor_mode,&editor));
 if(!editor){DO(marvel_stage01_common_actor_stop(&r->physical->base));DO(O(shadow,false,false));DO(marvel_stage01_common_actor_set_body_enabled(&r->physical->base,false));c->collideWithBoundaryX=false;c->collideWithBoundaryY=false;}
 r->reset_count++;return true;
}
bool marvel_prologue_rusher_add_states(MarvelPrologueRusher*r){
 if(!owns(r,RUSHER_ADD_STATES))return fault(r);
 DO(O(base_lifecycle,RUSHER_ADD_STATES));static const char*names[]={"Sliding","AttackWarning","PreAttack","AttackRush"};
 for(unsigned i=0;i<4;i++)DO(O(add_state,32+i,names[i]));return true;
}
bool marvel_prologue_rusher_add_links(MarvelPrologueRusher*r){
 if(!owns(r,RUSHER_ADD_LINKS))return fault(r);
 DO(O(base_lifecycle,RUSHER_ADD_LINKS));DO(O(add_link,58));DO(O(add_link,130));return true;
}
static bool hurt(MarvelPrologueRusher*r,bool b){return O(hurt_enabled,b)&&ch(r)->canBeHurt==b;}
static bool hidden(MarvelPrologueRusher*r){return marvel_stage01_common_actor_stop(&r->physical->base)&&O(shadow,false,false)&&hurt(r,false);}
static bool shown(MarvelPrologueRusher*r){bool b;return O(resume)&&O(has_shadow,&b)&&O(shadow,b,false);}
static bool play(MarvelPrologueRusher*r,bool walk){const char*s=NULL;return (walk?O(get_walk,&s):O(get_idle,&s))&&s&&marvel_stage01_common_actor_play(&r->physical->base,s,false,1);}
static bool change(MarvelPrologueRusher*r,unsigned state){
 Character*c=ch(r);if(state>=36||(c->state>=36&&c->state!=255)||r->state_depth>8)return fault(r);
 c->nextState=(uint8_t)state;unsigned old=c->state;
 if(old<36)DO(marvel_prologue_rusher_state(r,old,4,0));c->previousState=c->state;c->state=(uint8_t)state;
 DO(marvel_prologue_rusher_state(r,state,0,0));c->stateChanged=true;c->nextState=255;return true;
}
bool marvel_prologue_rusher_common_state(MarvelPrologueRusher*r,unsigned state,int native_step,float dt){if(native_step<STEP_CONSTRUCTOR||native_step>STEP_DESTRUCTOR)return fault(r);return marvel_prologue_rusher_state(r,state,native_step==STEP_DESTRUCTOR?4:native_step,dt);}
bool marvel_prologue_rusher_change_state(MarvelPrologueRusher*r,unsigned s){return owns(r,RUSHER_STATE)&&change(r,s);}
static bool motion(MarvelPrologueRusher*r){
 if(!r->first&&r->authored.attack_while_moving) DO(marvel_stage01_common_actor_set_flipped(&r->physical->base,r->rush_flipped));
 float extra=fmaxf(0,r->extra),w=r->authored.walk_speed,factor=w<=0?w:extra/w;
 return O(move,ch(r)->obj.flipped?-1:1,w+extra,r->authored.walk_accel*(1+factor),true);
}
static bool cross(MarvelPrologueRusher*r,bool*out){float left,w,center;DO(O(camera,&left,&w,&center));float x=ch(r)->obj.pos.x;*out=r->rush_flipped?x<left:x>left+w;return true;}
static bool loop_wall(MarvelPrologueRusher*r){bool wall;DO(O(play_loop_sound,r->authored.loop_sound,-1));DO(O(read_wall_collision,&wall));return !wall||O(despawn);}
static bool body(MarvelPrologueRusher*r,unsigned state,int step,float dt){
 Character*c=ch(r);const MarvelPrologueRusherSource*a=&r->authored;bool b;Character*t=NULL;
 switch(state){
 case 4:case 5:DO(O(base_state,state,step,dt));if(step==0)return hidden(r);if(step==4)return shown(r)&&hurt(r,true);if(state==5&&step==1&&a->attack_while_moving)return change(r,34);return true;
 case 8:
  if(step==0){DO(O(read_enemy_combat_log));return hidden(r);}
  if(step==1){DO(O(authority,&b));if(!b)return true;DO(O(read_target,&t));if(t){DO(O(ready_attack,&b));return change(r,b?33:7);}return true;}
  if(step==4)return shown(r)&&marvel_stage01_common_actor_set_body_enabled(&r->physical->base,true)&&hurt(r,true);return true;
 case 7:
  if(step==0){DO(O(read_enemy_combat_log));c->speed=(Vec3){0};c->accel=(Vec3){0};c->maxSpeed=(Vec3){0};DO(play(r,false));DO(marvel_stage01_common_actor_stop(&r->physical->base));DO(O(shadow,false,false));DO(marvel_stage01_common_actor_set_body_enabled(&r->physical->base,false));DO(hurt(r,false));DO(O(set_current_attack,NULL)&&!c->currentAttack);return O(clear_attack_damage);}
  if(step==1){DO(O(update_target));DO(O(ready_attack,&b));return !b||change(r,33);}
  if(step==4)return hurt(r,true)&&marvel_stage01_common_actor_set_body_enabled(&r->physical->base,true)&&shown(r);return true;
 case 33:
  if(step==0){DO(O(authority,&b));if(b){DO(O(read_target,&t));if(r->first){DO(O(face,t));}else if(t){DO(marvel_stage01_common_actor_set_flipped(&r->physical->base,!c->obj.flipped));}float left,w,center;DO(O(camera,&left,&w,&center));Vec3 p=c->obj.pos;p.x=c->obj.flipped?left+w+a->offset:left-a->offset;DO(marvel_stage01_common_actor_set_position(&r->physical->base,p));
   if(a->show_warning){float x,w,center;DO(O(camera,&x,&w,&center));DO(O(warning_play,c->obj.pos.x>center?2:1,fmaxf(r->cooldown_factor,1)));r->warning=true;}else c->localTimer=a->hidden_delay;}
   return hurt(r,false);}
  if(step==1){bool finished=false;if(r->warning)DO(O(warning_tick,dt,&finished));c->localTimer-=dt;if((r->warning&&finished)||(!r->warning&&!a->show_warning&&c->localTimer<=0))return change(r,34);return true;}
  if(step==4){if(r->warning)DO(O(warning_hide));return hurt(r,true);}return true;
 case 34:
  if(step==0){DO(motion(r));c->localTimer=r->delay_present?r->delay_override:a->delay;return play(r,true);}
  if(step==1){DO(O(read_visible,&b));if(!b){DO(cross(r,&b));if(b&&(a->attack_once||!a->can_attack))return O(despawn);return true;}c->localTimer-=dt;if(c->localTimer<=0)DO(change(r,35));return loop_wall(r);}
  if(step==4)r->delay_present=false;return true;
 case 35:
  if(step==0){DO(O(authority,&b));if(b){size_t ranged;DO(O(read_ranged_count,&ranged)&&!ranged);DO(O(set_current_attack,r->rush)&&c->currentAttack==r->rush);}if(!a->can_attack){DO(O(set_current_attack,NULL)&&!c->currentAttack);DO(play(r,true));}DO(motion(r));float cd;DO(O(read_attack_cooldown,&cd));DO(O(set_attack_cooldown_override,cd/fmaxf(r->cooldown_factor,1)));DO(O(clear_attack_loop_timer));r->first=false;r->rush_flipped=c->obj.flipped;}
  else if(step==1){DO(O(update_target));DO(O(read_target,&t));if(c->currentAttack&&t&&r->close&&!a->attack_while_moving&&a->can_attack){DO(O(is_facing,t,&b));if(b&&fabsf(t->obj.pos.x-c->obj.pos.x)<a->close_width&&t->obj.pos.y>=c->obj.pos.y+a->close_min&&t->obj.pos.y<=c->obj.pos.y+a->close_max){DO(O(set_current_attack,r->close)&&c->currentAttack==r->close);return change(r,9);}}DO(O(authority,&b));if(b){DO(O(read_visible,&b));if(!b){DO(cross(r,&b));if(b){if(a->attack_once||!a->can_attack)return O(despawn);r->extra=fminf(r->extra+a->extra_inc,a->extra_max);r->cooldown_factor=fminf(r->cooldown_factor+a->cool_inc,a->cool_max);return change(r,7);}}}DO(loop_wall(r));}
  return !c->currentAttack||O(base_attack_state,step,dt);
 case 32:return false; /* actual authored HasSlidingKO false; no invented Sliding implementation */
 default:return state<32&&O(base_state,state,step,dt);
 }
}
bool marvel_prologue_rusher_state(MarvelPrologueRusher*r,unsigned state,int step,float dt){
 if(!owns(r,RUSHER_STATE)||!r->prepared||!isfinite(dt)||dt<0||state!=ch(r)->state||step<0||step>4||r->state_depth>=8)return fault(r);
 ++r->state_depth;bool ok=body(r,state,step,dt);--r->state_depth;return ok||fault(r);
}
bool marvel_prologue_rusher_animation_deliver(MarvelPrologueRusher*r,MarvelStage01NativeAnimatedBase*b,const Animator*n,const AnimSet*origin,uint32_t kind,int32_t custom,const char*exact){
 if(!owns(r,RUSHER_ANIMATION_MESSAGE)||!r->prepared||!b||b!=&r->physical->base.animated||n!=b->animator||n!=&ch(r)->anim||!origin||!exact||!O(owns_animation_delivery,b,n,origin,kind,custom,exact))return fault(r);
 /* Original base receiver runs first. Only actual typed CustomMessage4 after
    that reaches the empty RiderPath return. Sound remains real audio hook. */
 if(kind!=TANM_MSG_EVENT&&kind!=TANM_MSG_MARVEL_CUSTOM)return fault(r);
 DO(O(base_animation_delivery,n,origin,kind,custom,exact));
 return kind!=TANM_MSG_MARVEL_CUSTOM||custom!=4||!r->authored.rider.size||fault(r);
}
bool marvel_prologue_rusher_animation_message(MarvelPrologueRusher*r,int kind,const void*p){
 if(!owns(r,RUSHER_ANIMATION_MESSAGE)||!r->initialized)return fault(r);
 DO(O(base_custom_message,kind,p));
 /* #7946 source kind4 SpawnRider: #7949 immediate return on empty RiderPath. */
 return !p||kind!=4||!r->authored.rider.size||fault(r);
}
bool marvel_prologue_rusher_message(MarvelPrologueRusher*r,SceneObject*sender,int id,const void*p){
 if(!owns(r,RUSHER_MESSAGE)||!r->initialized)return fault(r);
 DO(O(base_message,sender,id,p));
 if(id==58){int role;DO(O(remote_role,&role));return role!=1||fault(r);}
 if(id==114){Character*t=NULL;DO(O(message_target,sender,p,&t)&&t);DO(O(set_target,t,true));DO(O(set_current_attack,r->counter)&&ch(r)->currentAttack==r->counter);return change(r,9);}
 if(id==130){DO(O(counter_cooldown,r->authored.counter,&r->delay_override));r->delay_present=true;return change(r,34);}
 return true;
}
#undef O
#undef DO
#endif
