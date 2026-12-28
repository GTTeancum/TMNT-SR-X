#include "marvel_original_character_attack_result.h"
#include <stddef.h>
#include <limits.h>
static int32_t source_loss(int32_t previous,int32_t current)
{
 int64_t loss=(int64_t)previous-(int64_t)current;
 if(loss>INT32_MAX)loss-=INT64_C(4294967296);
 else if(loss<INT32_MIN)loss+=INT64_C(4294967296);
 return (int32_t)loss;
}
static bool source_extra(const MarvelOriginalAttackResultOps*o,MarvelOriginalCharacter*c,MarvelOriginalAttackResult*r,
 int32_t hl,int32_t al,MarvelOriginalAttackExtra **out)
{
 int32_t hp;bool dead,flipped;MarvelOriginalAttackPosition pos;
 if(!o->get_hp(o->ctx,c,&hp)||!o->get_is_dead(o->ctx,c,&dead)||
    !o->get_position(o->ctx,c,&pos)||!o->get_horizontal_flipped(o->ctx,c,&flipped))return false;
 *out=NULL;
 return o->new_attack_result_extra(o->ctx,r,hp,hl,dead,pos,flipped,al,out)&&*out;
}
MarvelOriginalResultStatus marvel_original_character_internal_process_attack_result(
 const MarvelOriginalAttackResultOps*o,MarvelOriginalCharacter*c,MarvelOriginalAttackResult*r,int32_t prev_hp,int32_t prev_armor)
{
 if(!o||!c||!r||!o->qualify||!o->write_pending_result||!o->get_current_hp||
    !o->get_reinforced_armor_hp||!o->process_attack_result||!o->get_has_authority||
    !o->get_hp||!o->get_is_dead||!o->get_position||!o->get_horizontal_flipped||
    !o->new_attack_result_extra||!o->send_message_all||!o->qualify(o->ctx,c,r))
  return MARVEL_ORIGINAL_RESULT_NOT_STARTED;
 int32_t current;bool authority;
 MarvelOriginalAttackExtra *extra54=NULL,*extra33=NULL;
 if(!o->write_pending_result(o->ctx,c,r)||!o->get_current_hp(o->ctx,c,&current))
  return MARVEL_ORIGINAL_RESULT_INCOMPLETE;
 const int32_t hp_loss=source_loss(prev_hp,current);
 if(!o->get_reinforced_armor_hp(o->ctx,c,&current))return MARVEL_ORIGINAL_RESULT_INCOMPLETE;
 const int32_t armor_loss=source_loss(prev_armor,current);
 /* Actual source virtual Local enum value is 0. */
 if(!o->process_attack_result(o->ctx,c,r,0)||!o->get_has_authority(o->ctx,c,&authority))
  return MARVEL_ORIGINAL_RESULT_INCOMPLETE;
 if(!authority){
  bool connected;
  if(!o->get_network_connected||!o->get_network_connected(o->ctx,&connected))
   return MARVEL_ORIGINAL_RESULT_INCOMPLETE;
  if(connected){
   int32_t k;
   if(!o->get_result_kind||!o->get_result_kind(o->ctx,r,&k))return MARVEL_ORIGINAL_RESULT_INCOMPLETE;
   if(k==0){
    MarvelOriginalDamageVictim*victim=NULL;MarvelOriginalCharacter*other=NULL;
    if(!o->get_victim||!o->cast_victim_character||!o->get_victim(o->ctx,r,&victim)||
       !o->cast_victim_character(o->ctx,victim,&other))return MARVEL_ORIGINAL_RESULT_INCOMPLETE;
    if(other){
     bool knockdown;victim=NULL;other=NULL;
     if(!o->get_victim(o->ctx,r,&victim)||!o->cast_victim_character(o->ctx,victim,&other)||!other||
        !o->get_is_in_state_knockdown||!o->get_is_in_state_knockdown(o->ctx,other,&knockdown))
      return MARVEL_ORIGINAL_RESULT_INCOMPLETE;
     if(knockdown&&(!o->set_result_kind||!o->set_result_kind(o->ctx,r,2)))return MARVEL_ORIGINAL_RESULT_INCOMPLETE;
    }
   }
   if(!source_extra(o,c,r,hp_loss,armor_loss,&extra54)||!o->send_message_to||
      !o->send_message_to(o->ctx,c,c,54,extra54,true,true))return MARVEL_ORIGINAL_RESULT_INCOMPLETE;
  }
 }
 /* Fresh actual source getters and distinct new object, same captured losses. */
 if(!source_extra(o,c,r,hp_loss,armor_loss,&extra33)||extra33==extra54||
    !o->send_message_all(o->ctx,c,33,extra33,false,false))
  return MARVEL_ORIGINAL_RESULT_INCOMPLETE;
 return MARVEL_ORIGINAL_RESULT_COMPLETE;
}
