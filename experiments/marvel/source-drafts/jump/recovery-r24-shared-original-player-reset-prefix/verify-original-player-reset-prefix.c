#include "marvel_original_player_reset_prefix.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOPlayerResetOccurrence{int n;};struct MOPlayerResetTrail{int n;};struct MOFlyDoubleTapAction{int n;};struct MOJumpAnimator{int n;};struct MOJumpSettings{int n;};struct MOJumpPlayerInfo{int n;};struct MOJumpSprint{int n;};struct MOSprintResetOccurrence{int n;};
typedef struct{char log[80];unsigned n,fail,cleared;bool claimed,wrong_trail;MOJumpActor actor;MOPlayerResetOccurrence occ;MOPlayerResetTrail trail[2];MOFlyDoubleTapAction action;MOJumpAnimator anim;MOJumpSettings settings;MOJumpSprint sprint;MOSprintResetOccurrence child;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOPlayerResetOccurrence*q){A;return mark(f,'Q')&&q==&f->occ;}
static bool clear(void*x,MOJumpActor*a,MOPlayerResetRefField m){A;static const MOPlayerResetRefField order[]={MO_RESET_PLAYER_INFO,MO_RESET_HERO_INFO,MO_RESET_ALT_HERO_INFO,MO_RESET_CHARACTER_INFO,MO_RESET_ALT_CHARACTER_INFO,MO_RESET_TEAM_SWAP_SETTINGS,MO_RESET_ROOM_EXIT};assert(f->cleared<7&&m==order[f->cleared]);if(!mark(f,(char)('1'+f->cleared)))return false;++f->cleared;return true;}
static bool leave(void*x,MOJumpActor*a,bool v){A;assert(!v&&f->cleared==5);return mark(f,'L');}
static bool info(void*x,MOJumpActor*a,MOJumpPlayerInfo**out){A;assert(f->cleared==5);if(!mark(f,'I'))return false;*out=NULL;return true;}
static bool trail(void*x,MOJumpActor*a,MOPlayerResetTrail**out){A;if(!mark(f,'T'))return false;*out=&f->trail[f->wrong_trail&&f->n>10];return true;}
static bool trail_reset(void*x,MOPlayerResetTrail*t){F*f=x;assert(t==&f->trail[0]);return mark(f,'r');}
static bool animator(void*x,MOJumpActor*a,MOJumpAnimator**out){A;if(!mark(f,'A'))return false;*out=&f->anim;return true;}
static bool setup(void*x,MOPlayerResetTrail*t,MOJumpAnimator*m){F*f=x;assert(t==&f->trail[0]&&m==&f->anim);return mark(f,'s');}
static bool wf(void*x,MOJumpActor*a,MOPlayerResetFloatField m,float v){A;char tag='?';switch(m){case MO_RESET_CRUSHED_TIMER:tag='c';break;case MO_RESET_ROOM_EXIT_TIMER:tag='e';break;case MO_RESET_FLYING_Z_OFFSET:tag='z';break;case MO_RESET_BLOCK_START_TIMER:tag='b';break;case MO_RESET_TIME_SINCE_LAST_ATTACK:tag='w';break;case MO_RESET_HERO_SWAP_CANCEL_WINDOW:tag='k';break;}assert(v==(tag=='w'?7:0));return mark(f,tag);}
static bool wb(void*x,MOJumpActor*a,MOPlayerResetBoolField m,bool v){A;assert(!v);char tag=m==MO_RESET_WAS_STATE_INTERRUPTED?'i':m==MO_RESET_FORCE_HEAVY_FULL?'H':m==MO_RESET_HEAVY_FULL?'G':m==MO_RESET_HERO_SWAP_ATTACKED?'a':'?';assert(tag!='?');return mark(f,tag);}
static bool jump_bool(void*x,MOJumpActor*a,MOJumpBoolField m,bool v){A;assert(!v);char tag=m==MO_IS_DOUBLE_JUMP?'d':m==MO_IS_SPRINT_JUMP?'j':m==MO_IS_SUPER_JUMP?'u':'?';assert(tag!='?');return mark(f,tag);}
static bool flying(void*x,MOJumpActor*a,bool v){A;assert(!v);return mark(f,'f');}
static bool tap(void*x,MOJumpActor*a,MOFlyDoubleTapAction**out){A;if(!mark(f,'D'))return false;*out=&f->action;return true;}
static bool tap_reset(void*x,MOFlyDoubleTapAction*t){F*f=x;assert(t==&f->action);return mark(f,'R');}
static bool wi(void*x,MOJumpActor*a,MOPlayerResetIntField m,int32_t v){A;assert(v==0&&(m==MO_RESET_FALL_IN_HOLE_DAMAGE||m==MO_RESET_ATTACK_MOVEMENT_STATE));return mark(f,m==MO_RESET_FALL_IN_HOLE_DAMAGE?'h':'m');}
static bool before(void*x,MOJumpActor*a,uint8_t v){A;assert(v==255);return mark(f,'B');}
static bool settings(void*x,MOJumpSettings**out){F*f=x;if(!mark(f,'E'))return false;*out=&f->settings;return true;}
static bool window(void*x,MOJumpSettings*s,float*out){F*f=x;assert(s==&f->settings);if(!mark(f,'W'))return false;*out=7;return true;}
static bool zero(void*x,MOJumpVec3*out){F*f=x;if(!mark(f,'V'))return false;*out=(MOJumpVec3){0,0,0};return true;}
static bool previous(void*x,MOJumpActor*a,MOJumpVec3 v){A;assert(v.x==0&&v.y==0&&v.z==0);return mark(f,'v');}
static bool sprint(void*x,MOJumpActor*a,MOJumpSprint**out){A;if(!mark(f,'S'))return false;*out=&f->sprint;return true;}
static bool claim(void*x,MOJumpActor*a,const MOPlayerResetOccurrence*q,MOJumpSprint*s,const MOOriginalSprintResetOps*r,const MOSprintResetOccurrence**out){A;assert(q==&f->occ&&s==&f->sprint&&r->ctx==f&&!f->claimed);if(!mark(f,'C'))return false;f->claimed=true;*out=&f->child;return true;}
#undef A
static bool reset_own(void*x,MOJumpSprint*s,const MOSprintResetOccurrence*q){F*f=x;assert(f->claimed&&s==&f->sprint&&q==&f->child);return mark(f,'q');}
static bool sf(void*x,MOJumpSprint*s,MOSprintFloatField m,float v){F*f=x;assert(s==&f->sprint&&v==0);char tag=m==MO_SPRINT_ANALOG_FLICK_TIMER?'F':m==MO_SPRINT_ANALOG_DOUBLE_TAP_TIMER?'X':m==MO_SPRINT_DIGITAL_DOUBLE_TAP_TIMER?'Y':m==MO_SPRINT_DIR?'Z':'?';assert(tag!='?');return mark(f,tag);}
static bool sb(void*x,MOJumpSprint*s,MOSprintBoolField m,bool v){F*f=x;assert(s==&f->sprint&&!v&&(m==MO_SPRINT_ANALOG_CHECK_DOUBLE_TAP||m==MO_SPRINT_DIGITAL_CHECK_DOUBLE_TAP));return mark(f,m==MO_SPRINT_ANALOG_CHECK_DOUBLE_TAP?'x':'y');}
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.get_player_info=info,.write_bool=jump_bool,.game_settings=settings};MOOriginalJumpTickBodyOps b={.shared=&o,.animator=animator};MOOriginalPlayerFlightOps flight={.shared=&o,.set_is_flying=flying};MOOriginalSprintResetOps r={.ctx=f,.owns_reset=reset_own,.write_float=sf,.write_bool=sb};MOOriginalPlayerResetPrefixOps p={.shared=&o,.animation=&b,.flight=&flight,.sprint_reset=&r,.owns_reset_prefix=own,.clear_ref_field=clear,.write_float_field=wf,.write_bool_field=wb,.write_int_field=wi,.set_is_leaving_game=leave,.hero_swap_trail_field=trail,.trail_reset=trail_reset,.trail_setup=setup,.fly_double_tap_field=tap,.fly_double_tap_reset=tap_reset,.write_state_before_deactivated=before,.hero_swap_attack_link_time_window=window,.vector3_zero=zero,.write_previous_speed=previous,.sprint_field=sprint,.claim_sprint_reset=claim};return marvel_original_player_reset_prefix(&p,&f->actor,&f->occ);}
int main(void){unsigned tests=0;F f={0};const char*t="Q12345LITrTAs6c7edijufzDRhmHGbBEWwakVvSCqFXxYyZ";assert(run(&f)&&!strcmp(f.log,t)&&f.cleared==7&&f.claimed);++tests;
 for(unsigned i=1;i<=strlen(t);++i){f=(F){.fail=i};assert(!run(&f)&&f.n==i&&!strncmp(f.log,t,i));++tests;}
 f=(F){.wrong_trail=true};assert(!run(&f)&&!strcmp(f.log,"Q12345LITrTA"));++tests;
 printf("PASS %u shared original Player Reset prefix host cases\n",tests);return 0;}
