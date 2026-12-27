#include "marvel_product_enemy_grabber_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
static bool fail(MarvelProductEnemyGrabberSource*o){if(o)o->failed=true;return false;}
static bool live(const MarvelProductEnemyGrabberSource*o){
 if(!o||!o->prepared||o->failed||!o->ops||!o->catalog||!o->catalog->accepted_scene.data||
 !o->catalog->objects||o->catalog->object_count>o->catalog->object_capacity||!o->typed||
 !o->actual_enemy||!o->context||!o->scene||!o->actor||!o->incarnation||
 o->typed->type!=MARVEL_COOKED_STAGE_ENEMY_GRABBER||!marvel_cooked_string_equals(o->typed->common.reader_name,"ParisSerializer.EnemyGrabberReadWriter"))return false;
 bool actual=false;for(size_t i=0;i<o->catalog->object_count;++i)if(o->catalog->objects+i==o->typed)actual=true;
 return actual&&o->ops->owns_actual_enemy(o->ops->ctx,o);
}
static bool begin(MarvelProductEnemyGrabberSource*o,MarvelEnemyGrabberVisit p,uint64_t v){
 if(!live(o)||o->phase||!v)return false;o->phase=p;o->visit=v;
 if(!o->ops->owns_reached_visit(o->ops->ctx,o,p,v)){o->phase=0;o->visit=0;return false;}return true;
}
static bool end(MarvelProductEnemyGrabberSource*o,bool ok){
 o->phase=0;o->visit=0;return ok||fail(o);
}
#define OP(f) o->ops->f
#define U o->ops->ctx
bool marvel_product_enemy_grabber_source_prepare(MarvelProductEnemyGrabberSource*o,const MarvelProductEnemyGrabberOps*h,const MarvelStage01TypedCatalog*c,size_t row,const void*actual,uint64_t context,uint64_t scene,uint64_t actor,uint64_t incarnation){
 if(!o||o->prepared||!h||!h->ctx||!c||!c->objects||row>=c->object_count||
 !h->owns_actual_enemy||!h->owns_reached_visit||!h->read_current_enemy_attack||!h->read_attack_list||
 !h->read_attack_count||!h->read_current_attack_step||!h->read_attack_item||!h->read_attack_id||
 !h->resolve_attack||!h->owns_melee_attack||!h->read_attack_name||!h->read_current_attack||!h->read_grab_multihit_id||
 !h->read_current_stage||!h->read_is_prologue||!h->read_local_host_player||!h->read_player_hero||
 !h->set_hero_disabled||!h->read_grab_target||!h->stop_grab||!h->read_active_player_object)return false;
 MarvelProductEnemyGrabberSource q={.ops=h,.catalog=c,.typed=c->objects+row,.actual_enemy=actual,.context=context,.scene=scene,.actor=actor,.incarnation=incarnation,.prepared=true};
 if(!live(&q))return false;*o=q;return true;
}
/* Original inherited IsThrow #7446 uses actual case-sensitive
   String.Contains("Throw"), not a source attack ID/category heuristic. */
static bool is_throw(MarvelProductEnemyGrabberSource*o,const void*a,bool*out){
 *out=false;if(!a)return true;MarvelCookedBytes first={0},again={0};
 if(!OP(read_attack_name)(U,a,&first))return false;
 if(!first.size)return true;
 if(!first.data||!OP(read_attack_name)(U,a,&again)||!again.data||again.size!=first.size||again.data!=first.data)return false;
 static const char needle[]="Throw";
 for(size_t i=0;i+5<=again.size;++i){unsigned j=0;while(j<5&&again.data[i+j]==(uint8_t)needle[j])++j;
  if(j==5){*out=true;break;}}
 return true;
}
bool marvel_product_enemy_grabber_get_grab_multihit(MarvelProductEnemyGrabberSource*o,uint64_t v,const void**out){
 if(!out||!begin(o,MARVEL_ENEMY_GRABBER_VIRTUAL_MULTIHIT,v))return false;
 const void*first=NULL,*attack=NULL,*list=NULL,*item=NULL,*id=NULL,*result=NULL;
 size_t count=0;uint8_t step=0;
 if(!OP(read_current_enemy_attack)(U,&first))return end(o,false);
 if(first){
   if(!OP(read_current_enemy_attack)(U,&attack)||attack!=first||!OP(read_attack_list)(U,attack,&list)||!list||
      !OP(read_attack_count)(U,list,&count)||!OP(read_current_attack_step)(U,&step))return end(o,false);
   if(count>(size_t)step+1u){
      uint8_t again=0;const void*nextlist=NULL;
      if(!OP(read_current_enemy_attack)(U,&attack)||attack!=first||
        !OP(read_attack_list)(U,attack,&nextlist)||nextlist!=list||
        !OP(read_current_attack_step)(U,&again)||again!=step||
        !OP(read_attack_item)(U,nextlist,(size_t)again+1u,&item)||!item||
        !OP(read_attack_id)(U,item,&id)||!id||!OP(resolve_attack)(U,id,&result)||
        (result&&!OP(owns_melee_attack)(U,result)))return end(o,false);
      bool throw_attack=false;if(!is_throw(o,result,&throw_attack))return end(o,false);
      *out=throw_attack?NULL:result;return end(o,true);
   }
 }
 /* #7839 no-next-step branch compares actual references, unlike base
    #7444 which returns configured GrabMultiHitAttack whenever nonnull. */
 const void*current=NULL,*configured=NULL;
 if(!OP(read_current_attack)(U,&current)||!OP(read_grab_multihit_id)(U,&id)||!id||
 !OP(resolve_attack)(U,id,&configured))return end(o,false);
 if(current==configured){if(!OP(read_current_attack)(U,&result)||result!=current)return end(o,false);}
 *out=current==configured?result:NULL;return end(o,true);
}
bool marvel_product_enemy_grabber_state_grab_enter_tail(MarvelProductEnemyGrabberSource*o,uint64_t v){
 if(!begin(o,MARVEL_ENEMY_GRABBER_STATE_GRAB_ENTER_TAIL,v))return false;
 const void*stage=NULL,*player=NULL;bool prologue=false;void*hero=NULL;
 if(!OP(read_current_stage)(U,&stage))return end(o,false);
 if(!stage)return end(o,true);
 if(!OP(read_is_prologue)(U,stage,&prologue))return end(o,false);
 if(!prologue)return end(o,true);
 if(!OP(read_local_host_player)(U,&player))return end(o,false);
 if(!player)return end(o,true);
 /* Original #7449 IL0101/0108 source Hero1.Disabled=false. This is
    not an unlock in SaveGame, only actual runtime HeroInfo backing. */
 return end(o,OP(read_player_hero)(U,player,1,&hero)&&hero&&OP(set_hero_disabled)(U,hero,false));
}
bool marvel_product_enemy_grabber_state_grab_tick_prefix(MarvelProductEnemyGrabberSource*o,uint64_t v,MarvelEnemyGrabberTickResult*out){
 if(!out||!begin(o,MARVEL_ENEMY_GRABBER_STATE_GRAB_TICK_PREFIX,v))return false;
 const void*target=NULL,*stage=NULL;bool prologue=false,active=false;
 if(!OP(read_grab_target)(U,&target))return end(o,false);
 if(!target){if(!OP(stop_grab)(U,3))return end(o,false);*out=MARVEL_ENEMY_GRABBER_TICK_RETURN;return end(o,true);}
 if(!OP(read_current_stage)(U,&stage)||(stage&&!OP(read_is_prologue)(U,stage,&prologue)))return end(o,false);
 if(prologue){
   const void*first=NULL;if(!OP(read_grab_target)(U,&first))return end(o,false);
   if(first){if(!OP(read_grab_target)(U,&target)||target!=first||!OP(read_active_player_object)(U,target,&active))return end(o,false);}
 }
 *out=active?MARVEL_ENEMY_GRABBER_TICK_RETURN:MARVEL_ENEMY_GRABBER_TICK_CONTINUE;
 return end(o,true);
}
#undef OP
#undef U
#endif
