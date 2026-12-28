#include "marvel_original_player_sprint_reset.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpSprint{int n;};struct MOSprintResetOccurrence{int n;};
typedef struct{char log[12];unsigned n,fail;float flick,analog,digital,dir;bool analog_check,digital_check;MOJumpSprint sprint;MOSprintResetOccurrence occ;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
static bool own(void*x,MOJumpSprint*s,const MOSprintResetOccurrence*q){F*f=x;return mark(f,'Q')&&s==&f->sprint&&q==&f->occ;}
static bool wf(void*x,MOJumpSprint*s,MOSprintFloatField m,float v){F*f=x;assert(s==&f->sprint&&v==0);switch(m){case MO_SPRINT_ANALOG_FLICK_TIMER:if(!mark(f,'F'))return false;f->flick=v;break;case MO_SPRINT_ANALOG_DOUBLE_TAP_TIMER:if(!mark(f,'A'))return false;f->analog=v;break;case MO_SPRINT_DIGITAL_DOUBLE_TAP_TIMER:if(!mark(f,'D'))return false;f->digital=v;break;case MO_SPRINT_DIR:if(!mark(f,'R'))return false;f->dir=v;break;default:return false;}return true;}
static bool wb(void*x,MOJumpSprint*s,MOSprintBoolField m,bool v){F*f=x;assert(s==&f->sprint&&!v);if(m==MO_SPRINT_ANALOG_CHECK_DOUBLE_TAP){if(!mark(f,'a'))return false;f->analog_check=v;return true;}if(m==MO_SPRINT_DIGITAL_CHECK_DOUBLE_TAP){if(!mark(f,'d'))return false;f->digital_check=v;return true;}return false;}
static bool run(F*f){MOOriginalSprintResetOps p={.ctx=f,.owns_reset=own,.write_float=wf,.write_bool=wb};return marvel_original_player_sprint_reset(&p,&f->sprint,&f->occ);}
static bool clear(F*f){return f->flick==0&&f->analog==0&&f->digital==0&&f->dir==0&&!f->analog_check&&!f->digital_check;}
int main(void){unsigned tests=0;F base={.flick=1,.analog=2,.digital=3,.dir=-1,.analog_check=true,.digital_check=true};const char*t="QFAaDdR";F f=base;assert(run(&f)&&!strcmp(f.log,t)&&clear(&f));++tests;
 f=(F){0};assert(run(&f)&&!strcmp(f.log,t)&&clear(&f));++tests;
 for(unsigned i=1;i<=strlen(t);++i){f=base;f.fail=i;assert(!run(&f)&&f.n==i&&!strncmp(f.log,t,i));assert((f.flick==0)==(i>2));assert((f.analog==0)==(i>3));assert((!f.analog_check)==(i>4));assert((f.digital==0)==(i>5));assert((!f.digital_check)==(i>6));assert(f.dir==-1);++tests;}
 printf("PASS %u shared original PlayerSprint Reset host cases\n",tests);return 0;}
