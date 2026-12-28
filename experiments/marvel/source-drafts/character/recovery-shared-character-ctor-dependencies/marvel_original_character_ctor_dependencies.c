#include "marvel_original_character_ctor_dependencies.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
#define SCALL(o,n,...) ((o)->n&&(o)->n((o)->ctx,__VA_ARGS__))
bool marvel_original_health_stat_set_min_hp(const MarvelCharacterMinHPOps*o,const MarvelDamageStateHealthStat*h,int32_t value){
 if(!o||!o->common||!h)return false;
 const MarvelOriginalCharacterCtorSetterOps*s=o->common;int32_t hp,min,max;
 if(!SCALL(s,owns_health_method,h,20168)||!o->store_min_hp||!o->store_min_hp(s->ctx,h,value<0?0:value)||!SCALL(s,health_hp_field,h,&hp)||!SCALL(s,health_min_hp_field,h,&min)||!SCALL(s,health_max_hp_field,h,&max))return false;
 if(max<min)max=min;
 return SCALL(s,store_hp,h,hp<min?min:hp>max?max:hp);
}
bool marvel_original_damage_taker_set_min_hp(const MarvelCharacterMinHPOps*o,MarvelDamageStateTaker*t,int32_t value){
 if(!o||!o->common||!t)return false;
 const MarvelOriginalCharacterCtorSetterOps*s=o->common;const MarvelDamageStateHealthStat*h=0;unsigned method;
 if(!SCALL(s,owns_taker_method,t,20132)||!s->damage_state||!s->damage_state->health_stat||!s->damage_state->health_stat(s->ctx,t,&h)||!h||!o->resolve_health_min_hp_method||!o->resolve_health_min_hp_method(s->ctx,h,&method))return false;
 if(method==20168)return marvel_original_health_stat_set_min_hp(o,h,value);
 if(method==11226)return SCALL(s,owns_health_method,h,11226)&&o->player_health_stat_set_min_hp&&o->player_health_stat_set_min_hp(s->ctx,h,value);
 return false;
}
bool marvel_original_character_set_min_hp(const MarvelCharacterMinHPOps*o,MarvelDamageStateActor*a,int32_t value){
 if(!o||!o->common||!a)return false;
 const MarvelOriginalCharacterCtorSetterOps*s=o->common;MarvelDamageStateTaker*t=0;
 return SCALL(s,owns_actor_method,a,5319)&&s->damage_state&&s->damage_state->damage_taker_field&&s->damage_state->damage_taker_field(s->ctx,a,MARVEL_DAMAGE_FIELD_CHARACTER,&t)&&t&&marvel_original_damage_taker_set_min_hp(o,t,value);
}
bool marvel_original_damage_taker_set_ctor_flag(const MarvelCharacterMinHPOps*o,MarvelDamageStateTaker*t,unsigned m,bool value){return o&&o->common&&t&&(m==20140||m==20142)&&SCALL(o->common,owns_taker_method,t,m)&&o->store_taker_bool&&o->store_taker_bool(o->common->ctx,t,m,value);}
MarvelComponentStatus marvel_original_actor2d_set_collision_box(const MarvelOriginalActorCollisionBoxOps*o,void*c,const MarvelOriginalGameObjectCall*a,MarvelOriginalActorCollisionRect box){
 MarvelOriginalAnimatorRef manager,body;bool editor;unsigned method=0;MarvelOriginalGameObjectCall child={0};
 if(!o||!a||!a->object||!a->source_visit||!o->owns_body||!o->owns_body(c,a))return NS;
 if(!o->store_collision_box||!o->store_collision_box(c,a,box)||!o->context_singleton||!o->context_singleton(c,a,&manager))return INC;
 if(manager){
  if(!o->context_singleton(c,a,&manager)||!manager||!o->editor_mode||!o->editor_mode(c,a,manager,&editor))return INC;
  if(editor&&(!o->actor||!o->create_body_visit||!o->create_body_visit(c,a,&method,&child)||method!=9062||child.object!=a->object||!child.source_visit||child.source_visit==a->source_visit||!marvel_original_actor2d_create_body(o->actor,&child)))return INC;
 }
 if(!o->actor||!o->actor->life||!o->actor->life->body_component||!o->actor->life->body_component(o->actor->life->ctx,a,&body))return INC;
 if(!body)return DONE;
 return o->actor->life->body_component(o->actor->life->ctx,a,&body)&&body&&o->set_collision_rect_13613&&o->set_collision_rect_13613(c,a,body,box)?DONE:INC;
}
static bool status_own(const MarvelStatusListCtorOps*o,void*c,const MarvelStatusListCtorCall*a,unsigned m){return o&&a&&a->list&&a->source_visit&&o->owns_body&&o->owns_body(c,a,m);}
MarvelStatusListResult marvel_original_status_list_set_owner(const MarvelStatusListCtorOps*o,void*c,const MarvelStatusListCtorCall*a,MarvelOriginalStatusOwner*owner){if(!status_own(o,c,a,3879))return MARVEL_STATUS_LIST_NOT_STARTED;return o->store_owner&&o->store_owner(c,a,owner)?MARVEL_STATUS_LIST_COMPLETE:MARVEL_STATUS_LIST_INCOMPLETE;}
MarvelStatusListResult marvel_original_status_list_ctor(const MarvelStatusListCtorOps*o,void*c,const MarvelStatusListCtorCall*a,MarvelOriginalStatusOwner*owner){
 MarvelOriginalAnimatorRef list;MarvelStatusListCtorCall child={0};if(!status_own(o,c,a,3880))return MARVEL_STATUS_LIST_NOT_STARTED;
 return o->new_status_storage&&o->new_status_storage(c,a,&list)&&list&&o->store_status_storage&&o->store_status_storage(c,a,list)&&o->object_ctor&&o->object_ctor(c,a)&&o->owner_setter_visit&&o->owner_setter_visit(c,a,&child)&&child.list==a->list&&child.source_visit&&child.source_visit!=a->source_visit&&marvel_original_status_list_set_owner(o,c,&child,owner)==MARVEL_STATUS_LIST_COMPLETE?MARVEL_STATUS_LIST_COMPLETE:MARVEL_STATUS_LIST_INCOMPLETE;
}
#undef SCALL
#undef NS
#undef INC
#undef DONE
