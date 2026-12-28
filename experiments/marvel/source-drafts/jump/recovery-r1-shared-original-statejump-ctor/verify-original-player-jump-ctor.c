#include "marvel_original_player_jump_ctor.h"
#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{char token;};struct MOJumpBody{char token;};struct MOJumpDisplacement{char token;};struct MOJumpAnimation{char token;};struct MOJumpController{char token;};struct MOJumpAction{char token;};struct MOJumpCharacterInfo{char token;};struct MOJumpPlayerInfo{char token;};struct MOJumpSettings{char token;};struct MOJumpSprint{char token;};struct MOActionBuffer{char token;};
typedef struct{
 MOJumpActor actor;MOJumpBody body,other_body;MOJumpDisplacement disp,other_disp;
 MOJumpAnimation anim;MOJumpController ctl;MOJumpAction action;MOJumpCharacterInfo ci;MOJumpPlayerInfo info,other_info;MOJumpSettings settings;MOJumpSprint sprint;MOActionBuffer buffer;
 char log[256];size_t n,fail_at;unsigned body_reads,mismatch_body_read,info_reads,walk_reads,position_reads,prev_reads;
 uint8_t previous;bool can_double,aerial,web,held,has_info,bad_info,null_action;
 bool flags[4];float fields[3],slots[10];MOJumpVec2 dir;float sprint_dir;MOJumpVec3 speed,acceleration;int32_t jumps;
} Fixture;
static bool ev(Fixture*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->fail_at!=f->n;}
#define ACT Fixture*f=v;assert(a==&f->actor)
#define REF(type,obj) Fixture*f=v;assert(type==&f->obj)
static bool owns_ctor(void*v,MOJumpActor*a){ACT;return ev(f,'Q');}
static bool owns_start(void*v,MOJumpActor*a){ACT;return ev(f,'J');}
static bool owns_clear(void*v,MOJumpActor*a,MOClearMethod m){ACT;return ev(f,m==MO_CLEAR_PLAYER_BASE?'q':'x');}
static bool buffers(void*v,MOJumpActor*a,MOActionBuffer**out){ACT;if(!ev(f,'c'))return false;*out=&f->buffer;return true;}
static bool write_cell(void*v,MOActionBuffer*p,int32_t idx,float x){REF(p,buffer);assert(idx>=0&&idx<10&&x==0);if(!ev(f,(char)('0'+idx)))return false;f->slots[idx]=x;return true;}
static MOOriginalClearOps clear_ops(Fixture*f){return(MOOriginalClearOps){f,owns_clear,buffers,write_cell};}
static bool clear_virtual(void*v,MOJumpActor*a,int32_t idx){ACT;MOOriginalClearOps c=clear_ops(f);if(!ev(f,'C'))return false;return f->web?marvel_original_web_clear_back_buffer(&c,a,idx):marvel_original_player_clear_back_buffer(&c,a,idx);}
static bool position(void*v,MOJumpActor*a,MOJumpVec3*out){ACT;if(!ev(f,'P'))return false;*out=(MOJumpVec3){1,2,(float)(31+f->position_reads++)};return true;}
static bool write_float(void*v,MOJumpActor*a,MOJumpFloatField k,float x){ACT;assert(k<=MO_EXTRA_JUMP_DOUBLE_TAP_TIMER);if(!ev(f,"zht"[k]))return false;f->fields[k]=x;return true;}
static bool write_bool(void*v,MOJumpActor*a,MOJumpBoolField k,bool x){ACT;assert(k<=MO_IS_JUMP_HELD);if(!ev(f,"sdSH"[k]))return false;f->flags[k]=x;return true;}
static bool read_bool(void*v,MOJumpActor*a,MOJumpBoolField k,bool*out){ACT;assert(k==MO_IS_SPRINT_JUMP||k==MO_IS_SUPER_JUMP);if(!ev(f,k==MO_IS_SPRINT_JUMP?'u':'v'))return false;*out=f->flags[k];return true;}
#define GET_ACT(name,type,field,tok) static bool name(void*v,MOJumpActor*a,type**out){ACT;if(!ev(f,tok))return false;*out=&f->field;return true;}
GET_ACT(jump_anim,MOJumpAnimation,anim,'A')
GET_ACT(character_info,MOJumpCharacterInfo,ci,'K')
GET_ACT(sprint,MOJumpSprint,sprint,'N')
GET_ACT(controller,MOJumpController,ctl,'O')
static bool anim_id(void*v,MOJumpAnimation*p,const char**out){REF(p,anim);if(!ev(f,'I'))return false;*out="fixture-authored-id";return true;}
static bool play(void*v,MOJumpActor*a,const char*id,bool keep,float speed){ACT;assert(id&&!strcmp(id,"fixture-authored-id")&&!keep&&speed==1);return ev(f,'L');}
static bool movement(void*v,MOJumpActor*a,float dt,bool p,bool q,bool*out){ACT;assert(dt==0&&p&&q);if(!ev(f,'M'))return false;*out=false;return true;}
static bool previous(void*v,MOJumpActor*a,uint8_t*out){ACT;if(!ev(f,'F'))return false;f->prev_reads++;*out=f->previous;return true;}
static bool can_double(void*v,MOJumpCharacterInfo*p,bool*out){REF(p,ci);if(!ev(f,'D'))return false;*out=f->can_double;return true;}
static bool aerial(void*v,MOJumpActor*a,bool*out){ACT;if(!ev(f,'R'))return false;*out=f->aerial;return true;}
static bool direction(void*v,MOJumpActor*a,MOJumpVec2*out){ACT;if(!ev(f,'G'))return false;*out=f->dir;return true;}
static bool sprint_dir(void*v,MOJumpSprint*p,float*out){REF(p,sprint);if(!ev(f,'n'))return false;*out=f->sprint_dir;return true;}
static bool length(void*v,MOJumpVec2 d,float*out){Fixture*f=v;if(!ev(f,'l'))return false;*out=sqrtf(d.x*d.x+d.y*d.y);return true;}
static bool body(void*v,MOJumpActor*a,MOJumpBody**out){ACT;if(!ev(f,'B'))return false;*out=++f->body_reads==f->mismatch_body_read?&f->other_body:&f->body;return true;}
static bool displacement(void*v,MOJumpBody*p,MOJumpDisplacement**out){Fixture*f=v;assert(p==&f->body||p==&f->other_body);if(!ev(f,'p'))return false;*out=p==&f->body?&f->disp:&f->other_disp;return true;}
static bool walk(void*v,MOJumpActor*a,float*out){ACT;if(!ev(f,'w'))return false;*out=++f->walk_reads==1?4.0f:6.0f;return true;}
static bool read_speed(void*v,MOJumpDisplacement*p,MOJumpVec3*out){REF(p,disp);if(!ev(f,'e'))return false;*out=f->speed;return true;}
static bool write_speed(void*v,MOJumpDisplacement*p,MOJumpVec3 x){REF(p,disp);if(!ev(f,'E'))return false;f->speed=x;return true;}
static bool read_accel(void*v,MOJumpDisplacement*p,MOJumpVec3*out){REF(p,disp);if(!ev(f,'a'))return false;*out=f->acceleration;return true;}
static bool write_accel(void*v,MOJumpDisplacement*p,MOJumpVec3 x){REF(p,disp);if(!ev(f,'b'))return false;f->acceleration=x;return true;}
static bool gravity(void*v,MOJumpActor*a,float*out){ACT;if(!ev(f,'g'))return false;*out=-23;return true;}
static bool action(void*v,MOJumpController*p,MOJumpAction**out){REF(p,ctl);if(!ev(f,'X'))return false;*out=f->null_action?NULL:&f->action;return true;}
static bool triggered(void*v,MOJumpActor*a,MOJumpAction*p,bool*out){ACT;assert(p==(f->null_action?NULL:&f->action));if(!ev(f,'T'))return false;*out=f->held;return true;}
static bool settings(void*v,MOJumpSettings**out){Fixture*f=v;if(!ev(f,'$'))return false;*out=&f->settings;return true;}
#define SET_VAL(name,value,tok) static bool name(void*v,MOJumpSettings*p,float*out){REF(p,settings);if(!ev(f,tok))return false;*out=value;return true;}
SET_VAL(super_impulse,17,'i')
SET_VAL(impulse,11,'j')
SET_VAL(timer,.75f,'f')
static bool player_info(void*v,MOJumpActor*a,MOJumpPlayerInfo**out){ACT;if(!ev(f,'U'))return false;++f->info_reads;*out=!f->has_info?NULL:f->bad_info&&f->info_reads>1?&f->other_info:&f->info;return true;}
static bool count(void*v,MOJumpPlayerInfo*p,int32_t*out){REF(p,info);if(!ev(f,'V'))return false;*out=f->jumps;return true;}
static bool write_count(void*v,MOJumpPlayerInfo*p,int32_t x){REF(p,info);if(!ev(f,'W'))return false;f->jumps=x;return true;}
#undef ACT
#undef REF
static MOOriginalJumpOps ops(Fixture*f){return(MOOriginalJumpOps){
 .ctx=f,.owns_player_jump_ctor=owns_ctor,.owns_character_start_jump=owns_start,
 .position=position,.write_float=write_float,.write_bool=write_bool,.read_bool=read_bool,
 .clear_back_buffer_virtual=clear_virtual,.jump_up_anim=jump_anim,.animation_id=anim_id,
 .play_animation_virtual=play,.handle_movement=movement,.previous_state=previous,
 .current_character_info=character_info,.can_double_jump=can_double,.was_in_aerial_attack=aerial,
 .get_direction=direction,.get_sprint=sprint,.sprint_dir=sprint_dir,.direction_length=length,
 .body_component=body,.displacement=displacement,.current_walk_speed=walk,
 .read_speed=read_speed,.write_speed=write_speed,.read_acceleration=read_accel,.write_acceleration=write_accel,
 .jump_gravity_acceleration_virtual=gravity,.get_controller=controller,.controller_jump_action=action,
 .is_triggered=triggered,.game_settings=settings,.super_jump_impulse_sprint=super_impulse,.jump_impulse=impulse,
 .extra_jump_double_tap_time=timer,.get_player_info=player_info,.jumps_performed=count,.write_jumps_performed=write_count};}
static Fixture initial(void){Fixture f={0};f.speed=(MOJumpVec3){2,3,4};f.acceleration=(MOJumpVec3){5,6,7};for(int i=0;i<10;i++)f.slots[i]=1;return f;}
static bool run(Fixture*f){MOOriginalJumpOps o=ops(f);return marvel_original_player_state_jump_ctor(&o,&f->actor);}
static Fixture sprint_case(void){Fixture f=initial();f.previous=7;f.can_double=true;f.dir=(MOJumpVec2){1,1};f.sprint_dir=-1;f.held=true;f.has_info=true;f.jumps=INT32_MAX;return f;}
static Fixture web_case(void){Fixture f=initial();f.previous=8;f.can_double=true;f.web=true;f.dir=(MOJumpVec2){1,-1};f.null_action=true;return f;}
static size_t fail_each(Fixture(*init)(void),const char*expect){size_t n=strlen(expect);for(size_t i=1;i<=n;i++){Fixture f=init();f.fail_at=i;assert(!run(&f));assert(f.n==i&&!strncmp(f.log,expect,i));}return n;}
int main(void){
 const char *neutral="QPzCqc3AILM" "FsKDduS" "Gul" "OXTH" "Fv$j" "JBpBpeEBpBpagbPh" "U$ft";
 const char *sprinting="QPzCqc3AILM" "FsKDFFRduS" "GuNnl" "BpwwBpeE" "OXTH" "Fv$i" "JBpBpeEBpBpagbPh" "UUVW$ft";
 const char *webdoubling="QPzCxqc3c9AILM" "FsKDFduS" "Gul" "BpwwBpeE" "OXTH" "Fv$j" "JBpBpeEBpBpagbPh" "U$ft";
 size_t checks=0;Fixture f=initial();assert(run(&f)&&!strcmp(f.log,neutral));assert(f.fields[0]==31&&f.fields[1]==32&&f.fields[2]==.75f);assert(f.speed.x==2&&f.speed.y==3&&f.speed.z==11&&f.acceleration.x==5&&f.acceleration.y==6&&f.acceleration.z==-23);assert(f.slots[3]==0&&f.slots[7]==1&&f.slots[9]==1&&f.prev_reads==2);++checks;
 f=sprint_case();assert(run(&f)&&!strcmp(f.log,sprinting));assert(f.flags[MO_IS_SPRINT_JUMP]&&f.flags[MO_IS_SUPER_JUMP]&&!f.flags[MO_IS_DOUBLE_JUMP]&&f.flags[MO_IS_JUMP_HELD]);assert(f.speed.x==-4&&f.speed.y==0&&f.speed.z==17&&f.jumps==INT32_MIN&&f.prev_reads==4&&f.walk_reads==2);++checks;
 f=web_case();assert(run(&f)&&!strcmp(f.log,webdoubling));assert(f.flags[MO_IS_DOUBLE_JUMP]&&!f.flags[MO_IS_SPRINT_JUMP]&&!f.flags[MO_IS_SUPER_JUMP]&&f.slots[3]==0&&f.slots[9]==0&&f.slots[7]==1&&f.speed.x==4&&f.speed.y==-6);++checks;
 f=initial();f.previous=3;f.dir=(MOJumpVec2){-1,1};assert(run(&f));assert(!strchr(f.log,'J')&&!strchr(f.log,'i')&&!strchr(f.log,'j')&&f.speed.x==-4&&f.speed.y==6&&f.speed.z==4&&f.acceleration.z==7&&f.position_reads==1);++checks;
 f=initial();f.can_double=true;f.previous=9;assert(run(&f)&&f.flags[MO_IS_DOUBLE_JUMP]&&f.prev_reads==4&&!strchr(f.log,'R'));++checks;
 f=initial();f.can_double=true;f.aerial=true;assert(run(&f)&&f.flags[MO_IS_DOUBLE_JUMP]&&f.prev_reads==4&&strchr(f.log,'R'));++checks;
 f=sprint_case();f.mismatch_body_read=2;assert(!run(&f));assert(f.body_reads==2&&!strchr(f.log,'E')&&!strchr(f.log,'O'));++checks;
 f=initial();f.has_info=true;f.bad_info=true;assert(!run(&f));assert(f.info_reads==2&&!strchr(f.log,'V')&&!strchr(f.log,'f'));++checks;
 f=initial();f.dir=(MOJumpVec2){NAN,1};assert(!run(&f)&&f.walk_reads==1&&!strchr(f.log,'E'));++checks;
 f=initial();MOOriginalClearOps c=clear_ops(&f);assert(marvel_original_web_clear_back_buffer(&c,&f.actor,7)&&!strcmp(f.log,"xqc7")&&f.slots[7]==0&&f.slots[9]==1);++checks;
 f=initial();c=clear_ops(&f);assert(marvel_original_web_clear_back_buffer(&c,&f.actor,3)&&!strcmp(f.log,"xqc3c9")&&f.slots[3]==0&&f.slots[9]==0&&f.slots[7]==1);++checks;
 checks+=fail_each(initial,neutral);checks+=fail_each(sprint_case,sprinting);checks+=fail_each(web_case,webdoubling);
 printf("PASS %zu isolated original StateJump/StartJump/virtual clear tests; no actual gameplay input or selected actor\n",checks);return 0;
}
