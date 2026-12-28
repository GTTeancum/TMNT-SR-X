#include "marvel_original_combat_ring_reset.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOCombatRing{int n;};struct MOCombatRingSlot{int n;};struct MOCombatRingSlots{int n;};struct MOCombatTokenHolders{int n;};struct MOCombatTokenCooldowns{int n;};struct MOCombatGameInfo{int n;};struct MORingResetOccurrence{int n;};struct MORingReallocateOccurrence{int n;};struct MOSlotResetOccurrence{int n;};struct MOJumpSettings{int n;};
typedef struct{char log[96];unsigned n,fail,slots_reset,slot_count;bool have_h,have_c,null_slot;int32_t difficulty,tokens,capacity;MOOriginalDifficultyInt values;MOCombatRing ring;MOCombatRingSlot slot[2];MOCombatRingSlots slots;MOCombatTokenHolders holders;MOCombatTokenCooldowns cooldowns;MOCombatGameInfo info;MOJumpSettings settings;MORingResetOccurrence parent;MORingReallocateOccurrence reallocate;MOSlotResetOccurrence child[2];}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define R F*f=x;assert(r==&f->ring)
static bool own_ring(void*x,MOCombatRing*r,const MORingResetOccurrence*q){R;return mark(f,'Q')&&q==&f->parent;}
static bool claim_realloc(void*x,MOCombatRing*r,const MORingResetOccurrence*q,const MORingReallocateOccurrence**out){R;assert(q==&f->parent);if(!mark(f,'J'))return false;*out=&f->reallocate;return true;}
static bool own_realloc(void*x,MOCombatRing*r,const MORingReallocateOccurrence*q){R;return mark(f,'R')&&q==&f->reallocate;}
static bool holders(void*x,MOCombatRing*r,MOCombatTokenHolders**out){R;if(!mark(f,'H'))return false;*out=f->have_h?&f->holders:NULL;return true;}
static bool clear_h(void*x,MOCombatTokenHolders*h){F*f=x;assert(h==&f->holders);return mark(f,'h');}
static bool cooldowns(void*x,MOCombatRing*r,MOCombatTokenCooldowns**out){R;if(!mark(f,'C'))return false;*out=f->have_c?&f->cooldowns:NULL;return true;}
static bool clear_c(void*x,MOCombatTokenCooldowns*c){F*f=x;assert(c==&f->cooldowns);return mark(f,'c');}
static bool settings(void*x,MOJumpSettings**out){F*f=x;if(!mark(f,'S'))return false;*out=&f->settings;return true;}
static bool values(void*x,MOJumpSettings*s,MOOriginalDifficultyInt*out){F*f=x;assert(s==&f->settings);if(!mark(f,'V'))return false;*out=f->values;return true;}
static bool game(void*x,MOCombatGameInfo**out){F*f=x;if(!mark(f,'G'))return false;*out=&f->info;return true;}
static bool difficulty(void*x,MOCombatGameInfo*g,int32_t*out){F*f=x;assert(g==&f->info);if(!mark(f,'D'))return false;*out=f->difficulty;return true;}
static bool write_tokens(void*x,MOCombatRing*r,int32_t v){R;if(!mark(f,'T'))return false;f->tokens=v;return true;}
static bool read_tokens(void*x,MOCombatRing*r,int32_t*out){R;if(!mark(f,'t'))return false;*out=f->tokens;return true;}
static bool new_h(void*x,MOCombatTokenHolders**out){F*f=x;assert(!f->have_h);if(!mark(f,'N'))return false;*out=&f->holders;return true;}
static bool write_h(void*x,MOCombatRing*r,MOCombatTokenHolders*h){R;assert(h==&f->holders);if(!mark(f,'w'))return false;f->have_h=true;return true;}
static bool hcap(void*x,MOCombatTokenHolders*h,int32_t v){F*f=x;assert(h==&f->holders&&v==f->tokens);if(!mark(f,'P')||v<0)return false;f->capacity=v;return true;}
static bool new_c(void*x,MOCombatTokenCooldowns**out){F*f=x;assert(!f->have_c);if(!mark(f,'n'))return false;*out=&f->cooldowns;return true;}
static bool write_c(void*x,MOCombatRing*r,MOCombatTokenCooldowns*c){R;assert(c==&f->cooldowns);if(!mark(f,'v'))return false;f->have_c=true;return true;}
static bool ccap(void*x,MOCombatTokenCooldowns*c,int32_t v){F*f=x;assert(c==&f->cooldowns&&v==f->tokens);return mark(f,'p')&&v>=0;}
static bool slots(void*x,MOCombatRing*r,MOCombatRingSlots**out){R;if(!mark(f,'A'))return false;*out=&f->slots;return true;}
static bool length(void*x,MOCombatRingSlots*s,int32_t*out){F*f=x;assert(s==&f->slots);if(!mark(f,'L'))return false;*out=(int32_t)f->slot_count;return true;}
static bool item(void*x,MOCombatRingSlots*s,int32_t i,MOCombatRingSlot**out){F*f=x;assert(s==&f->slots&&i>=0&&i<2);if(!mark(f,'I'))return false;*out=f->null_slot?NULL:&f->slot[i];return true;}
static bool claim_slot(void*x,MOCombatRing*r,const MORingResetOccurrence*q,MOCombatRingSlots*l,int32_t i,MOCombatRingSlot*s,const MOSlotResetOccurrence**out){R;assert(q==&f->parent&&l==&f->slots&&s==&f->slot[i]);if(!mark(f,'K'))return false;*out=&f->child[i];return true;}
#undef R
static bool own_slot(void*x,MOCombatRingSlot*s,const MOSlotResetOccurrence*q){F*f=x;assert(s==&f->slot[f->slots_reset]&&q==&f->child[f->slots_reset]);return mark(f,'q');}
static bool occupant(void*x,MOCombatRingSlot*s){F*f=x;assert(s==&f->slot[f->slots_reset]);return mark(f,'O');}
static bool action(void*x,MOCombatRingSlot*s,int32_t v){F*f=x;assert(s==&f->slot[f->slots_reset]&&v==1);return mark(f,'X');}
static bool zero(void*x,MOJumpVec3*out){F*f=x;if(!mark(f,'Z'))return false;*out=(MOJumpVec3){0,0,0};return true;}
static bool offset(void*x,MOCombatRingSlot*s,MOJumpVec3 v){F*f=x;assert(s==&f->slot[f->slots_reset]&&v.x==0&&v.y==0&&v.z==0);if(!mark(f,'Y'))return false;++f->slots_reset;return true;}
static bool run(F*f){MOOriginalCombatReallocateOps r={.ctx=f,.owns_reallocate=own_realloc,.token_holders_field=holders,.clear_holders=clear_h,.token_cooldowns_field=cooldowns,.clear_cooldowns=clear_c,.game_settings=settings,.combat_ring_tokens=values,.game_info=game,.difficulty_setting=difficulty,.write_tokens_field=write_tokens,.read_tokens_field=read_tokens,.new_holders=new_h,.write_holders_field=write_h,.set_holders_capacity=hcap,.new_cooldowns=new_c,.write_cooldowns_field=write_c,.set_cooldowns_capacity=ccap};MOOriginalCombatSlotResetOps s={.ctx=f,.owns_slot_reset=own_slot,.clear_occupant=occupant,.set_occupant_action=action,.vector3_zero=zero,.set_occupant_target_offset=offset};MOOriginalCombatRingResetOps p={.reallocate=&r,.slot_reset=&s,.owns_ring_reset=own_ring,.claim_reallocate=claim_realloc,.slots_field=slots,.slots_length=length,.slot_item=item,.claim_slot_reset=claim_slot};return marvel_original_combat_ring_reset(&p,&f->ring,&f->parent);}
static unsigned tests;
static void check(F f,bool ok,const char*t,int32_t tokens,unsigned slots_reset){assert(run(&f)==ok&&!strcmp(f.log,t)&&f.tokens==tokens&&f.slots_reset==slots_reset);++tests;}
int main(void){F f={.have_h=true,.have_c=true,.slot_count=2,.difficulty=1,.values={2,4,6}};const char*full="QJRHhCcSVGDTHHtPCCtpALIKqOXZYLIKqOXZYL";check(f,true,full,4,2);
 for(unsigned i=1;i<=strlen(full);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,full,i));++tests;}
 f.have_h=false;f.have_c=false;f.slot_count=0;f.difficulty=2;check(f,true,"QJRHCSVGDTHNwHtPCnvCtpAL",6,0);
 f.have_h=true;f.have_c=true;f.difficulty=777;check(f,true,"QJRHhCcSVGDTHHtPCCtpAL",0,0);
 f.difficulty=0;f.values.easy=-1;check(f,false,"QJRHhCcSVGDTHHtP",-1,0);
 f.values.easy=2;f.slot_count=1;f.null_slot=true;check(f,false,"QJRHhCcSVGDTHHtPCCtpALI",2,0);
 assert(marvel_original_difficulty_int_get((MOOriginalDifficultyInt){3,5,7},-1)==0);++tests;
 printf("PASS %u shared original CombatRing reset host cases\n",tests);return 0;}
