#include "marvel_original_player_update_fall_tail.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOUpdateFallOccurrence{int n;};struct MOJumpSprint{int n;};struct MOJumpController{int n;};struct MOJumpFSM{int n;};struct MOJumpBody{int n;};struct MOJumpCharacterInfo{int n;};struct MOFallScene{int n;};struct MOFallCamera{int n;};
typedef struct{char log[80];unsigned n,fail,ground_calls;bool moved,ground1,ground2,isflying,jump,quick,fly,sprint_check,attack,power,special,drop,visible,scene_null,controller_null;float ay,cy,size;int32_t ry,height;uint8_t state;unsigned masks,toggles;MOJumpActor actor;MOUpdateFallOccurrence occ;MOJumpSprint sprint;MOJumpController ctl;MOJumpFSM fsm;MOJumpBody body;MOJumpCharacterInfo info;MOFallScene scene;MOFallCamera cam;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own(void*x,MOJumpActor*a,const MOUpdateFallOccurrence*q,float d,bool m){A;assert(q==&f->occ&&d==.5f&&m==f->moved);return mark(f,'Q');}
static bool sprint(void*x,MOJumpActor*a,MOJumpSprint**out){A;if(!mark(f,'S'))return false;*out=&f->sprint;return true;}
static bool ctl(void*x,MOJumpActor*a,MOJumpController**out){A;if(!mark(f,'C'))return false;*out=f->controller_null?NULL:&f->ctl;return true;}
static bool start(void*x,MOJumpSprint*s,MOJumpController*c){F*f=x;assert(s==&f->sprint&&c==(f->controller_null?NULL:&f->ctl));return mark(f,'a');}
static bool update(void*x,MOJumpSprint*s,float d,bool m){F*f=x;assert(s==&f->sprint&&d==.5f&&m==f->moved);return mark(f,'u');}
static bool ground(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,'G'))return false;assert(f->ground_calls<2);*out=f->ground_calls++?f->ground2:f->ground1;return true;}
#define PRED(name,ch,field) static bool name(void*x,MOJumpActor*a,bool*out){A;if(!mark(f,ch))return false;*out=f->field;return true;}
PRED(isflying,'F',isflying) PRED(jump,'J',jump) PRED(quick,'q',quick) PRED(attack,'H',attack) PRED(drop,'D',drop) PRED(visible,'V',visible)
#undef PRED
static bool info(void*x,MOJumpActor*a,MOJumpCharacterInfo**out){A;if(!mark(f,'I'))return false;*out=&f->info;return true;}
static bool fly(void*x,MOJumpCharacterInfo*i,bool*out){F*f=x;assert(i==&f->info);if(!mark(f,'f'))return false;*out=f->fly;return true;}
static bool toggle(void*x,MOJumpActor*a){A;if(!mark(f,'T'))return false;++f->toggles;return true;}
static bool sprint_check(void*x,MOJumpActor*a,bool m,bool*out){A;assert(m==f->moved);if(!mark(f,'c'))return false;*out=f->sprint_check;return true;}
static bool power(void*x,MOJumpActor*a,bool b,bool*out){A;assert(!b);if(!mark(f,'P'))return false;*out=f->power;return true;}
static bool special(void*x,MOJumpActor*a,bool b,bool*out){A;assert(!b);if(!mark(f,'X'))return false;*out=f->special;return true;}
static bool fsm(void*x,MOJumpActor*a,MOJumpFSM**out){A;if(!mark(f,'L'))return false;*out=&f->fsm;return true;}
static bool change(void*x,MOJumpFSM*l,uint8_t state){F*f=x;assert(l==&f->fsm&&(state==5||state==10));if(!mark(f,'Z'))return false;f->state=state;return true;}
static bool scene(void*x,MOJumpActor*a,MOFallScene**out){A;if(!mark(f,'E'))return false;*out=f->scene_null?NULL:&f->scene;return true;}
static bool camera(void*x,MOFallScene*s,MOFallCamera**out){F*f=x;assert(s==&f->scene);if(!mark(f,'K'))return false;*out=&f->cam;return true;}
static bool cam_pos(void*x,MOFallCamera*c,MOJumpVec3*out){F*f=x;assert(c==&f->cam);if(!mark(f,'y'))return false;*out=(MOJumpVec3){0,f->cy,0};return true;}
static bool cam_size(void*x,MOFallCamera*c,MOJumpVec2*out){F*f=x;assert(c==&f->cam);if(!mark(f,'z'))return false;*out=(MOJumpVec2){0,f->size};return true;}
static bool pos(void*x,MOJumpActor*a,MOJumpVec3*out){A;if(!mark(f,'p'))return false;*out=(MOJumpVec3){0,f->ay,0};return true;}
static bool body(void*x,MOJumpActor*a,MOJumpBody**out){A;if(!mark(f,'B'))return false;*out=&f->body;return true;}
static bool rect(void*x,MOJumpBody*b,MOFallCollisionRect*out){F*f=x;assert(b==&f->body);if(!mark(f,'R'))return false;*out=(MOFallCollisionRect){0,f->ry,0,f->height};return true;}
static bool mask(void*x,MOJumpBody*b,uint32_t*out){F*f=x;assert(b==&f->body);if(!mark(f,'M'))return false;*out=UINT32_C(0x80000001);return true;}
static bool write_mask(void*x,MOJumpBody*b,uint32_t m){F*f=x;assert(b==&f->body&&m==UINT32_C(0x80000401));if(!mark(f,'W'))return false;++f->masks;return true;}
#undef A
static bool run(F*f){MOOriginalJumpOps o={.ctx=f,.get_sprint=sprint,.get_controller=ctl,.current_character_info=info,.position=pos,.body_component=body};MOOriginalJumpTickPrefixOps p={.shared=&o};MOOriginalJumpTickBodyOps b={.shared=&o};MOOriginalJumpTickSprintOps s={.shared=&o};MOOriginalJumpTickTailOps t={.shared=&o,.is_on_ground_virtual=ground,.is_flying=isflying,.should_jump=jump,.can_quick_toggle_to_flight_hero_virtual=quick,.flying=fly,.toggle_flying=toggle,.handle_jump_attack_virtual=attack,.check_power_attack_virtual=power,.check_special_attack_virtual=special,.fsm_field=fsm,.change_state=change};MOOriginalFallOps l={.shared=&o,.is_spawn_dropping_in=drop,.read_collision_mask=mask,.write_collision_mask=write_mask};MOOriginalUpdateFallOps u={.prefix=&p,.body=&b,.sprint=&s,.tail=&t,.fall=&l};MOOriginalUpdateFallTailOps q={.shared=&u,.owns_tail_boundary=own,.sprint_start=start,.sprint_update=update,.do_sprint_check=sprint_check,.is_visible_on_screen_virtual=visible,.scene=scene,.current_camera=camera,.camera_position_virtual=cam_pos,.camera_size_virtual=cam_size,.collision_rect=rect};return marvel_original_player_update_fall_tail(&q,&f->actor,&f->occ,.5f,f->moved);}
static unsigned tests;
static void test(F f,bool ok,const char*t,uint8_t state,unsigned toggles,unsigned masks){assert(run(&f)==ok&&!strcmp(f.log,t));assert(f.state==state&&f.toggles==toggles&&f.masks==masks);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
int main(void){F f={.moved=true,.ground1=true};test(f,true,"QSCaSuGLZ",10,0,0);fail_each(f,"QSCaSuGLZ");
 f.ground1=false;f.jump=true;f.quick=true;f.fly=true;test(f,true,"QSCaSuGFJIqIfTLZ",5,1,0);fail_each(f,"QSCaSuGFJIqIfTLZ");
 f.jump=false;f.ground2=true;test(f,true,"QSCaSuGFJGcLZ",10,0,0);
 f.sprint_check=true;f.attack=true;test(f,true,"QSCaSuGFJGcH",0,0,0);
 f.ground2=false;f.attack=false;f.power=true;test(f,true,"QSCaSuGFJGHP",0,0,0);
 f.power=false;f.special=true;test(f,true,"QSCaSuGFJGHPX",0,0,0);
 f.special=false;test(f,true,"QSCaSuGFJGHPXD",0,0,0);
 f.drop=true;f.visible=true;f.ay=0;f.ry=-1;f.cy=0;f.size=10;f.height=1;
 const char*top="QSCaSuGFJGHPXDVEpBREKyBMW";test(f,true,top,0,0,1);fail_each(f,top);
 f.ry=1;f.height=20;const char*bottom="QSCaSuGFJGHPXDVEpBREKypBRBREKyEKzBMW";test(f,true,bottom,0,0,1);fail_each(f,bottom);
 f.visible=false;test(f,true,"QSCaSuGFJGHPXDVpBRBREKyEKzBMW",0,0,1);
 f.height=9;test(f,true,"QSCaSuGFJGHPXDVpBRBREKyEKz",0,0,0);
 f.ay=NAN;test(f,true,"QSCaSuGFJGHPXDVpBRBREKyEKz",0,0,0);
 f.scene_null=true;f.visible=true;test(f,false,"QSCaSuGFJGHPXDVEpBRBRE",0,0,0);
 f=(F){.ground1=true,.controller_null=true};test(f,true,"QSCaSuGLZ",10,0,0);
 printf("PASS %u shared original UpdateFall tail host cases\n",tests);return 0;}
