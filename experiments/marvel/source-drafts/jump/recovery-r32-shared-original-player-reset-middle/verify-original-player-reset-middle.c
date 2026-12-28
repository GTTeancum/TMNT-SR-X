#include "marvel_original_player_reset_middle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int token;};struct MOPlayerResetOccurrence{int token;};struct MOTeamSwapTargetOccurrence{int token;};struct MOClearAllOccurrence{int token;};struct MOActionBuffer{int token;};struct MOCombatRing{int token;};struct MOCombatRingSlots{int token;};struct MOCombatTokenHolders{int token;};struct MOCombatTokenCooldowns{int token;};struct MORingResetOccurrence{int token;};struct MORingReallocateOccurrence{int token;};struct MOJumpSettings{int token;};struct MOCombatGameInfo{int token;};
typedef struct{char trace[100];unsigned n,fail,timer_writes,cell_writes;bool null_ring,wrong_movement,flip,stored_flip;int32_t tokens;MOJumpActor a;MOPlayerResetOccurrence p;MOTeamSwapTargetOccurrence target;MOClearAllOccurrence clear;MOActionBuffer buffer;MOCombatRing ring;MOCombatRingSlots slots;MOCombatTokenHolders holders;MOCombatTokenCooldowns cooldowns;MORingResetOccurrence rr;MORingReallocateOccurrence reallocate;MOJumpSettings settings;MOCombatGameInfo game;}F;
static bool hit(F*f,char ch){assert(f->n<sizeof(f->trace)-1);f->trace[f->n++]=ch;return f->n!=f->fail;}
#define A F*f=v;assert(a==&f->a)
#define R F*f=v;assert(r==&f->ring)
static bool parent(void*v,MOJumpActor*a,const MOPlayerResetOccurrence*p){A;assert(p==&f->p);return hit(f,'P');}
static bool claimteam(void*v,MOJumpActor*a,const MOPlayerResetOccurrence*p,const MOOriginalTeamSwapTargetSetOps*o,const MOTeamSwapTargetOccurrence**out){A;assert(p==&f->p&&o->shared->ctx==f);*out=&f->target;return hit(f,'j');}
static bool ownteam(void*v,MOJumpActor*a,const MOTeamSwapTargetOccurrence*p,MOTeamSwapEnemy*t){A;assert(p==&f->target&&!t);return hit(f,'o');}
static bool write_target(void*v,MOJumpActor*a,MOTeamSwapEnemy*t){A;assert(!t);return hit(f,'w');}
static bool read_target(void*v,MOJumpActor*a,MOTeamSwapEnemy**out){A;*out=0;return hit(f,'r');}
static bool timer(void*v,MOJumpActor*a,float x){A;assert(x==0.f);if(!hit(f,'t'))return false;++f->timer_writes;return true;}
static bool claimclear(void*v,MOJumpActor*a,const MOPlayerResetOccurrence*p,const MOOriginalPlayerClearAllOps*o,const MOClearAllOccurrence**out){A;assert(p==&f->p&&o->clear->ctx==f);*out=&f->clear;return hit(f,'K');}
static bool ownclear(void*v,MOJumpActor*a,const MOClearAllOccurrence*p,const MOOriginalClearOps*o){A;assert(p==&f->clear&&o->ctx==f);return hit(f,'q');}
static bool array(void*v,MOJumpActor*a,MOActionBuffer**out){A;*out=&f->buffer;return hit(f,'B');}
static bool length(void*v,MOActionBuffer*b,int32_t*out){F*f=v;assert(b==&f->buffer);*out=1;return hit(f,'L');}
static bool cell(void*v,MOActionBuffer*b,int32_t i,float x){F*f=v;assert(b==&f->buffer&&!i&&!x);if(!hit(f,'W'))return false;++f->cell_writes;return true;}
static bool hold(void*v,MOJumpActor*a,float x){A;assert(!x);return hit(f,'T');}
static bool attack(void*v,MOJumpActor*a,bool x){A;assert(x);return hit(f,'A');}
static bool power(void*v,MOJumpActor*a,bool x){A;assert(x);return hit(f,'U');}
static bool getring(void*v,MOJumpActor*a,MOCombatRing**out){A;*out=f->null_ring?0:&f->ring;return hit(f,'G');}
static bool claimring(void*v,MOJumpActor*a,const MOPlayerResetOccurrence*p,MOCombatRing*r,const MOOriginalCombatRingResetOps*o,const MORingResetOccurrence**out){A;assert(p==&f->p&&r==&f->ring&&o->reallocate->ctx==f);*out=&f->rr;return hit(f,'H');}
static bool ownring(void*v,MOCombatRing*r,const MORingResetOccurrence*p){R;assert(p==&f->rr);return hit(f,'Q');}
static bool claimrea(void*v,MOCombatRing*r,const MORingResetOccurrence*p,const MORingReallocateOccurrence**out){R;assert(p==&f->rr);*out=&f->reallocate;return hit(f,'J');}
static bool ownrea(void*v,MOCombatRing*r,const MORingReallocateOccurrence*p){R;assert(p==&f->reallocate);return hit(f,'R');}
static bool holders(void*v,MOCombatRing*r,MOCombatTokenHolders**out){R;*out=&f->holders;return hit(f,'H');}
static bool clearh(void*v,MOCombatTokenHolders*h){F*f=v;assert(h==&f->holders);return hit(f,'h');}
static bool cooldowns(void*v,MOCombatRing*r,MOCombatTokenCooldowns**out){R;*out=&f->cooldowns;return hit(f,'C');}
static bool clearc(void*v,MOCombatTokenCooldowns*c){F*f=v;assert(c==&f->cooldowns);return hit(f,'c');}
static bool settings(void*v,MOJumpSettings**out){F*f=v;*out=&f->settings;return hit(f,'S');}
static bool values(void*v,MOJumpSettings*s,MOOriginalDifficultyInt*out){F*f=v;assert(s==&f->settings);*out=(MOOriginalDifficultyInt){2,4,6};return hit(f,'V');}
static bool game(void*v,MOCombatGameInfo**out){F*f=v;*out=&f->game;return hit(f,'G');}
static bool difficulty(void*v,MOCombatGameInfo*g,int32_t*out){F*f=v;assert(g==&f->game);*out=1;return hit(f,'D');}
static bool writetokens(void*v,MOCombatRing*r,int32_t x){R;assert(x==4);if(!hit(f,'T'))return false;f->tokens=x;return true;}
static bool readtokens(void*v,MOCombatRing*r,int32_t*out){R;*out=f->tokens;return hit(f,'t');}
static bool hcap(void*v,MOCombatTokenHolders*h,int32_t x){F*f=v;assert(h==&f->holders&&x==4);return hit(f,'P');}
static bool ccap(void*v,MOCombatTokenCooldowns*c,int32_t x){F*f=v;assert(c==&f->cooldowns&&x==4);return hit(f,'p');}
static bool slots(void*v,MOCombatRing*r,MOCombatRingSlots**out){R;*out=&f->slots;return hit(f,'A');}
static bool slen(void*v,MOCombatRingSlots*s,int32_t*out){F*f=v;assert(s==&f->slots);*out=0;return hit(f,'L');}
static bool getflip(void*v,MOJumpActor*a,bool*out){A;*out=f->flip;return hit(f,'F');}
static bool setflip(void*v,MOJumpActor*a,bool x){A;assert(x==f->flip);if(!hit(f,'f'))return false;f->stored_flip=x;return true;}
#undef A
#undef R
static bool run(F*f){MOOriginalJumpOps shared={.ctx=f},wrong={.ctx=f};MOOriginalTeamSwapTargetSetOps t={.shared=&shared,.owns_set_target=ownteam,.write_target_field=write_target,.read_target_field=read_target,.write_target_timer_field=timer};MOOriginalClearOps clear={.ctx=f,.action_back_buffers=array,.write_float_cell=cell};MOOriginalPlayerClearAllOps c={.clear=&clear,.owns_clear_all=ownclear,.array_length=length,.write_attack_hold_timer=hold,.write_attack_force_release=attack,.write_power_force_release=power};MOOriginalCombatReallocateOps re={.ctx=f,.owns_reallocate=ownrea,.token_holders_field=holders,.clear_holders=clearh,.token_cooldowns_field=cooldowns,.clear_cooldowns=clearc,.game_settings=settings,.combat_ring_tokens=values,.game_info=game,.difficulty_setting=difficulty,.write_tokens_field=writetokens,.read_tokens_field=readtokens,.set_holders_capacity=hcap,.set_cooldowns_capacity=ccap};MOOriginalCombatSlotResetOps sr={.ctx=f};MOOriginalCombatRingResetOps r={.reallocate=&re,.slot_reset=&sr,.owns_ring_reset=ownring,.claim_reallocate=claimrea,.slots_field=slots,.slots_length=slen};MOOriginalHandleMovementOps pre={.shared=f->wrong_movement?&wrong:&shared};MOOriginalHandleMovementTailOps m={.prefix=&pre,.horizontal_flipped_virtual=getflip,.write_last_movement_flip=setflip};MOOriginalPlayerResetMiddleOps o={&t,&c,&r,&m,parent,claimteam,claimclear,getring,claimring};return mo_original_player_reset_middle(&o,&f->a,&f->p);}
int main(void){const char*trace="PjowrttKqBLBWBLTAUGHQJRHhCcSVGDTHHtPCCtpALFf";F f={.flip=true};assert(run(&f)&&!strcmp(f.trace,trace)&&f.timer_writes==2&&f.cell_writes==1&&f.stored_flip);for(unsigned i=1;i<=strlen(trace);i++){f=(F){.flip=true,.fail=i};assert(!run(&f)&&f.n==i&&!strncmp(f.trace,trace,i));}f=(F){.null_ring=true};assert(!run(&f)&&!strcmp(f.trace,"PjowrttKqBLBWBLTAUG")&&f.timer_writes==2);f=(F){.wrong_movement=true};assert(!run(&f)&&f.n==strlen(trace)-2&&!strncmp(f.trace,trace,f.n));f=(F){.flip=false,.stored_flip=true};assert(run(&f)&&!f.stored_flip);printf("PASS %zu original Player.Reset middle direct source composition cases, abstract providers only\n",strlen(trace)+4);return 0;}
