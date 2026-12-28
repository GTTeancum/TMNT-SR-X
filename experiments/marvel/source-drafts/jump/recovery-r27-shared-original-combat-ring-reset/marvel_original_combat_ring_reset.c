#include "marvel_original_combat_ring_reset.h"
int32_t marvel_original_difficulty_int_get(MOOriginalDifficultyInt v,int32_t d){switch(d){case 0:return v.easy;case 1:return v.normal;case 2:return v.hard;default:return 0;}}
#define GET(owner,name,...) do{if(!(owner)->name||!(owner)->name(ctx,__VA_ARGS__))return false;}while(0)
bool marvel_original_combat_ring_slot_reset(const MOOriginalCombatSlotResetOps*p,MOCombatRingSlot*s,const MOSlotResetOccurrence*q){
 if(!p||!s||!q)return false;
 void*ctx=p->ctx;MOJumpVec3 zero;
 GET(p,owns_slot_reset,s,q);GET(p,clear_occupant,s);GET(p,set_occupant_action,s,1);
 GET(p,vector3_zero,&zero);GET(p,set_occupant_target_offset,s,zero);return true;
}
bool marvel_original_combat_ring_reallocate(const MOOriginalCombatReallocateOps*p,MOCombatRing*r,const MORingReallocateOccurrence*q){
 if(!p||!r||!q)return false;
 void*ctx=p->ctx;
 GET(p,owns_reallocate,r,q);
 MOCombatTokenHolders*h;MOCombatTokenCooldowns*c;
 GET(p,token_holders_field,r,&h);if(h)GET(p,clear_holders,h);
 GET(p,token_cooldowns_field,r,&c);if(c)GET(p,clear_cooldowns,c);
 MOJumpSettings*s;MOCombatGameInfo*g;MOOriginalDifficultyInt values;int32_t difficulty,tokens;
 GET(p,game_settings,&s);if(!s)return false;GET(p,combat_ring_tokens,s,&values);
 GET(p,game_info,&g);if(!g)return false;GET(p,difficulty_setting,g,&difficulty);
 GET(p,write_tokens_field,r,marvel_original_difficulty_int_get(values,difficulty));
 GET(p,token_holders_field,r,&h);
 if(!h){GET(p,new_holders,&h);if(!h)return false;GET(p,write_holders_field,r,h);}
 GET(p,token_holders_field,r,&h);GET(p,read_tokens_field,r,&tokens);if(!h)return false;GET(p,set_holders_capacity,h,tokens);
 GET(p,token_cooldowns_field,r,&c);
 if(!c){GET(p,new_cooldowns,&c);if(!c)return false;GET(p,write_cooldowns_field,r,c);}
 GET(p,token_cooldowns_field,r,&c);GET(p,read_tokens_field,r,&tokens);if(!c)return false;GET(p,set_cooldowns_capacity,c,tokens);
 return true;
}
bool marvel_original_combat_ring_reset(const MOOriginalCombatRingResetOps*p,MOCombatRing*r,const MORingResetOccurrence*q){
 if(!p||!p->reallocate||!p->slot_reset||!r||!q)return false;
 void*ctx=p->reallocate->ctx;
 GET(p,owns_ring_reset,r,q);
 const MORingReallocateOccurrence*child;GET(p,claim_reallocate,r,q,&child);if(!child)return false;
 if(!marvel_original_combat_ring_reallocate(p->reallocate,r,child))return false;
 MOCombatRingSlots*slots;GET(p,slots_field,r,&slots);if(!slots)return false;
 for(int32_t i=0;;++i){int32_t n;GET(p,slots_length,slots,&n);if(n<0)return false;if(i>=n)break;
  MOCombatRingSlot*s;const MOSlotResetOccurrence*visit;GET(p,slot_item,slots,i,&s);if(!s)return false;
  GET(p,claim_slot_reset,r,q,slots,i,s,&visit);if(!visit)return false;
  if(!marvel_original_combat_ring_slot_reset(p->slot_reset,s,visit))return false;
 }
 return true;
}
#undef GET
