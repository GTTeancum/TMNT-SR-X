#include "marvel_original_player_team_swap_target_set.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOTeamSwapTargetOccurrence{int n;};struct MOTeamSwapEnemy{int n;};struct MOJumpSettings{int n;};
typedef struct{char log[16];unsigned n,fail;bool null_target,change_field,no_settings;float timer;MOJumpActor actor;MOTeamSwapTargetOccurrence occ;MOTeamSwapEnemy enemy,other,*field;MOJumpSettings settings;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOTeamSwapTargetOccurrence*q,MOTeamSwapEnemy*t){A;return mark(f,'Q')&&q==&f->occ&&t==(f->null_target?NULL:&f->enemy);}
static bool write(void*x,MOJumpActor*a,MOTeamSwapEnemy*t){A;if(!mark(f,'W'))return false;f->field=t;return true;}
static bool read(void*x,MOJumpActor*a,MOTeamSwapEnemy**out){A;if(!mark(f,'R'))return false;if(f->change_field)f->field=f->field?NULL:&f->other;*out=f->field;return true;}
static bool settings(void*x,MOJumpSettings**out){F*f=x;if(!mark(f,'E'))return false;*out=f->no_settings?NULL:&f->settings;return true;}
static bool duration(void*x,MOJumpSettings*s,float*out){F*f=x;assert(s==&f->settings);if(!mark(f,'D'))return false;*out=7;return true;}
static bool timer(void*x,MOJumpActor*a,float t){A;if(!mark(f,'T'))return false;f->timer=t;return true;}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.game_settings=settings};MOOriginalTeamSwapTargetSetOps p={.shared=&o,.owns_set_target=own,.write_target_field=write,.read_target_field=read,.team_swap_target_timer=duration,.write_target_timer_field=timer};return marvel_original_player_set_team_swap_target(&p,&f->actor,&f->occ,f->null_target?NULL:&f->enemy);}
static unsigned tests;
static void check(F f,bool ok,const char*t,float timer_value){f.timer=99;assert(run(&f)==ok&&!strcmp(f.log,t)&&f.timer==timer_value);++tests;}
int main(void){F f={0};const char*t="QWREDT";check(f,true,t,7);
 for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;q.timer=99;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i)&&q.timer==99);assert((q.field==&q.enemy)==(i>2));++tests;}
 f.null_target=true;check(f,true,"QWRT",0);f.change_field=true;check(f,true,t,7);
 f.null_target=false;check(f,true,"QWRT",0);f.change_field=false;f.no_settings=true;check(f,false,"QWRE",99);
 printf("PASS %u shared original TeamSwapTarget setter host cases\n",tests);return 0;}
