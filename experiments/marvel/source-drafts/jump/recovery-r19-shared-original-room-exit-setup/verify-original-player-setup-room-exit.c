#include "marvel_original_player_setup_room_exit.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MORoomExitOccurrence{int n;};struct MORoomExitActiveScene{int n;};
typedef struct{char log[100];unsigned n,fail,draws,step_writes,target_writes;bool active,keep,missing_scene;int32_t count,step,stored_step;float x,y;MOJumpVec2 point[3],stored_target;MOJumpActor actor;MORoomExitOccurrence occ;MORoomExitActiveScene scene;int exit,list,row[3];}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MORoomExitOccurrence*q){A;return mark(f,'Q')&&q==&f->occ;}
static bool doing(void*x,const void*a,bool*out){A;if(!mark(f,'E'))return false;*out=f->active;return true;}
static bool exit_field(void*x,const void*a,const void**out){A;if(!mark(f,'R'))return false;*out=&f->exit;return true;}
static bool steps(void*x,const void*e,const void**out){F*f=x;assert(e==&f->exit);if(!mark(f,'L'))return false;*out=&f->list;return true;}
static bool count(void*x,const void*l,int32_t*out){F*f=x;assert(l==&f->list);if(!mark(f,'C'))return false;*out=f->count;return true;}
static bool step(void*x,const void*a,int32_t*out){A;if(!mark(f,'I'))return false;*out=f->step;return true;}
static bool item(void*x,const void*l,int32_t i,const void**out){F*f=x;assert(l==&f->list);if(!mark(f,'J')||i<0||i>=f->count||i>=3)return false;*out=&f->row[i];return true;}
static bool zone(void*x,const void*i,MORoomExitRect*out){F*f=x;assert(i==&f->row[0]||i==&f->row[1]||i==&f->row[2]);if(!mark(f,'Z'))return false;*out=(MORoomExitRect){(int32_t)((const int*)i-f->row),4,5,6};return true;}
static bool random_point(void*x,MORoomExitRect z,MOJumpVec2*out){F*f=x;assert(z.x>=0&&z.x<3&&z.y==4&&z.width==5&&z.height==6);if(!mark(f,'G'))return false;*out=f->point[z.x];++f->draws;return true;}
static bool position(void*x,MOJumpActor*a,MOJumpVec3*out){A;if(!mark(f,'P'))return false;*out=(MOJumpVec3){f->x,f->y,9};return true;}
static bool pos2(void*x,MOJumpActor*a,MOJumpVec2*out){A;if(!mark(f,'p'))return false;*out=(MOJumpVec2){f->x,f->y};return true;}
static bool active(void*x,MORoomExitActiveScene**out){F*f=x;if(!mark(f,'A'))return false;*out=f->missing_scene?NULL:&f->scene;return true;}
static bool size(void*x,MORoomExitActiveScene*s,MOJumpVec2*out){F*f=x;assert(s==&f->scene);if(!mark(f,'S'))return false;*out=(MOJumpVec2){333,444};return true;}
static bool write_step(void*x,MOJumpActor*a,int32_t i){A;if(!mark(f,'W'))return false;f->stored_step=i;++f->step_writes;return true;}
static bool target(void*x,MOJumpActor*a,MOJumpVec2 v){A;if(!mark(f,'T'))return false;f->stored_target=v;++f->target_writes;return true;}
static bool keep(void*x,const void*r,bool*out){F*f=x;assert(r==&f->row[f->stored_step]);if(!mark(f,'K'))return false;*out=f->keep;return true;}
static bool read_target(void*x,MOJumpActor*a,MOJumpVec2*out){A;if(!mark(f,'H'))return false;*out=f->stored_target;return true;}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.position=position};MOSJOps r={.is_doing_room_exit=doing,.current_room_exit=exit_field,.room_exit_steps=steps,.room_exit_count=count,.room_exit_step=step,.room_exit_item=item};MOOriginalRoomExitSetupOps p={.shared=&o,.room_exit=&r,.owns_setup_room_exit=own,.position2d=pos2,.active_scene=active,.playfield_size=size,.room_exit_step_zone=zone,.random_in_zone=random_point,.write_room_exit_step=write_step,.write_room_exit_target=target,.room_exit_keep_previous_y=keep,.read_room_exit_target=read_target};return marvel_original_player_setup_room_exit_step(&p,&f->actor,&f->occ);}
static unsigned tests;
static void check(F f,bool ok,const char*t,unsigned draws,unsigned sw,unsigned tw,int32_t index,float x,float y){assert(run(&f)==ok&&!strcmp(f.log,t)&&f.draws==draws&&f.step_writes==sw&&f.target_writes==tw);if(sw)assert(f.stored_step==index);if(tw)assert(f.stored_target.x==x&&f.stored_target.y==y);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
int main(void){F f={.active=true,.count=0,.x=10,.y=20};check(f,true,"QERLCpAST",0,0,1,0,433,20);fail_each(f,"QERLCpAST");
 f.missing_scene=true;check(f,false,"QERLCpA",0,0,0,0,0,0);
 f.active=false;check(f,true,"QE",0,0,0,0,0,0);
 f=(F){.active=true,.count=2,.x=10,.y=20,.point={{11,31},{9,32}}};const char*first="QERLCIRLCRLJZGRLCPWTRLJK";check(f,true,first,1,1,1,0,11,31);fail_each(f,first);
 f.point[0].x=10;f.keep=true;const char*second="QERLCIRLCRLJZGRLCPRLCRLJZGRLCWTRLJKHPT";check(f,true,second,2,1,2,1,9,20);fail_each(f,second);
 f.point[0].x=NAN;check(f,true,second,2,1,2,1,9,20);
 f.step=1;check(f,true,"QERLCIRLCRLJZGRLCWTRLJKHPT",1,1,2,1,9,20);
 f.step=2;check(f,true,"QERLCIRLC",0,0,0,0,0,0);
 f.step=-1;check(f,false,"QERLCIRLCRLJ",0,0,0,0,0,0);
 printf("PASS %u shared original SetupRoomExitStep host cases\n",tests);return 0;}
