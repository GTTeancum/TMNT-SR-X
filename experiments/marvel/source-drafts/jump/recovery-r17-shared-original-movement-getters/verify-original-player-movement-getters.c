#include "marvel_original_player_movement_getters.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOMovementGetterOccurrence{int n;};struct MOJumpHeroInfo{int n;};struct MOJumpCharacterInfo{int n;};struct MOJumpSettings{int n;};
typedef struct{char log[20];unsigned n,fail;MOMovementGetter method;bool no_hero,no_info,no_settings;float factor,value;MOJumpActor actor;MOMovementGetterOccurrence occ;MOJumpHeroInfo hero;MOJumpCharacterInfo info;MOJumpSettings settings;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOMovementGetterOccurrence*q,MOMovementGetter m){A;assert(q==&f->occ&&m==f->method);return mark(f,'Q');}
static bool hero(void*x,MOJumpActor*a,MOJumpHeroInfo**out){A;if(!mark(f,'H'))return false;*out=f->no_hero?NULL:&f->hero;return true;}
static bool info(void*x,MOJumpHeroInfo*h,MOJumpCharacterInfo**out){F*f=x;assert(h==&f->hero);if(!mark(f,'I'))return false;*out=f->no_info?NULL:&f->info;return true;}
#define FIELD(name,tag,k) static bool name(void*x,MOJumpCharacterInfo*i,float*out){F*f=x;assert(i==&f->info);if(!mark(f,tag))return false;*out=k;return true;}
FIELD(walk,'W',3) FIELD(walk_acc,'w',5) FIELD(run_speed,'R',7) FIELD(run_acc,'r',11)
#undef FIELD
static bool factor(void*x,MOJumpActor*a,float*out){A;if(!mark(f,'F'))return false;*out=f->factor;return true;}
static bool settings(void*x,MOJumpSettings**out){F*f=x;if(!mark(f,'E'))return false;*out=f->no_settings?NULL:&f->settings;return true;}
static bool minimum(void*x,MOJumpSettings*s,float*out){F*f=x;assert(s==&f->settings);if(!mark(f,'M'))return false;*out=13;return true;}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.game_settings=settings};MOOriginalMovementGetterOps p={.shared=&o,.owns_getter=own,.current_hero_info=hero,.hero_character_info=info,.walk_speed=walk,.walk_acceleration=walk_acc,.run_speed=run_speed,.run_acceleration=run_acc,.movement_speed_factor_virtual=factor,.sprint_minimum_duration=minimum};return marvel_original_player_movement_getter(&p,&f->actor,&f->occ,f->method,&f->value);}
static unsigned tests;
static void test(F f,bool ok,const char*t,float expected){f.value=999;assert(run(&f)==ok&&!strcmp(f.log,t));if(ok)assert(f.value==expected||(isnan(f.value)&&isnan(expected)));else assert(f.value==999);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;q.value=999;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i)&&q.value==999);++tests;}}
int main(void){F f={.factor=.5f,.method=MO_GET_WALK_SPEED};test(f,true,"QHIWF",1.5f);fail_each(f,"QHIWF");
 f.method=MO_GET_RUN_SPEED;test(f,true,"QHIRF",3.5f);fail_each(f,"QHIRF");f.factor=NAN;test(f,true,"QHIRF",NAN);
 f.method=MO_GET_WALK_ACCELERATION;test(f,true,"QHIw",5);fail_each(f,"QHIw");
 f.method=MO_GET_RUN_ACCELERATION;test(f,true,"QHIr",11);fail_each(f,"QHIr");
 f.no_hero=true;test(f,false,"QH",0);f.no_hero=false;f.no_info=true;test(f,false,"QHI",0);
 f.method=MO_GET_SPRINT_MINIMUM;test(f,true,"QEM",13);fail_each(f,"QEM");f.no_settings=true;test(f,false,"QE",0);
 f.method=MO_GET_SPRINT_MAXIMUM;test(f,true,"Q",0);fail_each(f,"Q");
 f.method=(MOMovementGetter)0;test(f,false,"",0);
 printf("PASS %u shared original Player movement getter host cases\n",tests);return 0;}
