#include "marvel_original_player_should_jump.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef struct {char log[40];unsigned n,fail;bool control,flying,exit,authority,ko,active;float timer;int32_t first_step,second_step,count,action;unsigned step_calls,exit_calls,steps_calls;bool null_exit,null_steps,null_item;int player,occ,room[2],steps[2],item;} F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define PLAYER F*f=v;assert(p==&f->player)
static bool own(void*v,const void*p,const void*q){PLAYER;return mark(f,'Q')&&q==&f->occ;}
#define PBOOL(name,ch,member) static bool name(void*v,const void*p,bool*out){PLAYER;if(!mark(f,ch))return false;*out=f->member;return true;}
PBOOL(control,'C',control) PBOOL(flying,'F',flying) PBOOL(exit_branch,'E',exit)
PBOOL(authority,'A',authority) PBOOL(ko,'K',ko)
#undef PBOOL
static bool timer(void*v,const void*p,float*out){PLAYER;if(!mark(f,'T'))return false;*out=f->timer;return true;}
static bool step(void*v,const void*p,int32_t*out){PLAYER;if(!mark(f,'I'))return false;*out=f->step_calls++?f->second_step:f->first_step;return true;}
static bool room(void*v,const void*p,const void**out){PLAYER;if(!mark(f,'R'))return false;assert(f->exit_calls<2);*out=f->null_exit?NULL:&f->room[f->exit_calls];++f->exit_calls;return true;}
static bool steps(void*v,const void*p,const void**out){F*f=v;assert(f->steps_calls<2&&p==&f->room[f->steps_calls]);if(!mark(f,'S'))return false;*out=f->null_steps?NULL:&f->steps[f->steps_calls];++f->steps_calls;return true;}
static bool count(void*v,const void*p,int32_t*out){F*f=v;assert(p==&f->steps[0]);if(!mark(f,'N'))return false;*out=f->count;return true;}
static bool item(void*v,const void*p,int32_t i,const void**out){F*f=v;assert(p==&f->steps[1]&&i==f->second_step);if(!mark(f,'G')||i<0||i>=f->count)return false;*out=f->null_item?NULL:&f->item;return true;}
static bool action(void*v,const void*p,int32_t*out){F*f=v;assert(p==&f->item);if(!mark(f,'X'))return false;*out=f->action;return true;}
static bool buffer(void*v,const void*p,int32_t i,bool consume,bool*out){PLAYER;assert(i==3&&!consume);if(!mark(f,'B'))return false;*out=f->active;return true;}
#undef PLAYER
static const MOSJOps ops={.owns_occurrence=own,.has_control_virtual=control,.is_flying=flying,.is_doing_room_exit=exit_branch,.room_exit_start_timer=timer,.room_exit_step=step,.current_room_exit=room,.room_exit_steps=steps,.room_exit_count=count,.room_exit_item=item,.room_exit_action=action,.has_authority=authority,.is_ko=ko,.is_back_buffer_active=buffer};
static unsigned tests;
static F base(void){return(F){.control=true,.authority=true,.active=true,.count=3,.action=2,.first_step=0,.second_step=1};}
static void verify(F f,MOSJResult expect,const char*trace){assert(marvel_original_player_should_jump(&ops,&f,&f.player,&f.occ)==expect);assert(!strcmp(f.log,trace));++tests;}
static void every_failure(F f,const char*trace){for(unsigned i=1;i<=strlen(trace);i++){F q=f;q.fail=i;assert(marvel_original_player_should_jump(&ops,&q,&q.player,&q.occ)==MOSJ_UNAVAILABLE);assert(q.n==i&&!strncmp(q.log,trace,i));++tests;}}
int main(void){
 F f=base();verify(f,MOSJ_TRUE,"QCFEAKB");every_failure(f,"QCFEAKB");
 f.active=false;verify(f,MOSJ_FALSE,"QCFEAKB");
 f=base();f.control=false;verify(f,MOSJ_FALSE,"QC");
 f=base();f.flying=true;verify(f,MOSJ_FALSE,"QCF");
 f=base();f.authority=false;verify(f,MOSJ_FALSE,"QCFEA");
 f=base();f.ko=true;verify(f,MOSJ_FALSE,"QCFEAK");
 f=base();f.exit=true;f.authority=false;f.ko=true;f.active=false;
 verify(f,MOSJ_TRUE,"QCFETIRSNRSIGX");every_failure(f,"QCFETIRSNRSIGX");
 f.action=1;verify(f,MOSJ_FALSE,"QCFETIRSNRSIGX");
 f.action=2;f.timer=1;verify(f,MOSJ_FALSE,"QCFET");
 f.timer=NAN;verify(f,MOSJ_FALSE,"QCFET");
 f.timer=-INFINITY;verify(f,MOSJ_TRUE,"QCFETIRSNRSIGX");
 f.timer=-0.0f;verify(f,MOSJ_TRUE,"QCFETIRSNRSIGX");
 f.first_step=3;verify(f,MOSJ_FALSE,"QCFETIRSN");
 f.first_step=-1;f.second_step=-1;verify(f,MOSJ_UNAVAILABLE,"QCFETIRSNRSIG");
 f.first_step=0;f.second_step=3;verify(f,MOSJ_UNAVAILABLE,"QCFETIRSNRSIG");
 f.second_step=1;f.null_exit=true;verify(f,MOSJ_UNAVAILABLE,"QCFETIR");
 f.null_exit=false;f.null_steps=true;verify(f,MOSJ_UNAVAILABLE,"QCFETIRS");
 f.null_steps=false;f.null_item=true;verify(f,MOSJ_UNAVAILABLE,"QCFETIRSNRSIG");
 f.null_item=false;f.count=-1;verify(f,MOSJ_UNAVAILABLE,"QCFETIRSN");
 f=base();assert(marvel_original_player_should_jump(&ops,&f,&f.player,&f.item)==MOSJ_UNAVAILABLE);assert(!strcmp(f.log,"Q"));++tests;
 f=base();MOSJOps incomplete=ops;incomplete.is_back_buffer_active=NULL;assert(marvel_original_player_should_jump(&incomplete,&f,&f.player,&f.occ)==MOSJ_UNAVAILABLE);assert(!strcmp(f.log,"QCFEAK"));++tests;
 f=base();assert(marvel_original_player_should_jump(NULL,&f,&f.player,&f.occ)==MOSJ_UNAVAILABLE);assert(!f.n);++tests;
 printf("PASS %u shared original ShouldJump host cases\n",tests);return 0;
}
