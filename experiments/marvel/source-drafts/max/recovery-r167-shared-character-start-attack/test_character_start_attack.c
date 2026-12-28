/* Abstract source callback fixture only, no product actor/attack effect. */
#include "marvel_original_character_start_attack.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

enum Event { COWN=1,POWN,ROW_OWN,KEEP,KEEP_COMBO,FROM_COMBO,BODY,DISP,MAX_SPEED,SET_MAX,HARD_STOP,SPEED,SET_SPEED,
    VERTICAL,APPLY_VERTICAL,ALT,SET_ALT,SET_MOVING,IN_AIR,SET_AIR,SET_SHOT,GET_MOVING,GET_AIR,ANIMATOR,ANIM_INFO,
    LOOP,DAMAGE_AUTH,GENERATE_DAMAGE,SET_DAMAGE,AUTH,SETUP_HOMING,REPLICATION,SET_REPLICATE,APPLY_HOMING,PUSHBACK,
    RESET_PUSHBACK,SET_PHASE,SET_ATTACK,SET_ARMOR,STRING_EMPTY,PLAY_ANIM,MSG_SYSTEM,NEW_MESSAGE,SEND };
enum Ref { ACTOR=1,ATTACK=2,BODY_REF=3,DISP_REF=4,ANIMATOR_REF=5,DAMAGE_REF=6,REPL_REF=7,PUSHBACK_REF=8,
    ANIM_REF=9,LOOP_REF=10,MSG_REF=11,EXTRA_REF=12 };
typedef struct Fixture {
    MarvelOriginalCharacterStartCall call;MarvelOriginalCharacterStartAttackOps ops;
    int events[90],fail_at,max_writes,speed_writes,vertical_calls,damage_writes,rep_writes,homing_calls,push_reset,
        phase_writes,attack_writes,armor_writes,anim_calls,msg_calls;
    unsigned n;
    int32_t counter,data_type,phase,flags,last_phase;
    bool keep,keep_combo,from_combo,hard_stop,vertical,air,moving,started_moving,started_air,damage_auth,auth,homing_set,
        check_homing,anim_absent,loop_absent,damage_null,animator_null,wrong_row;
    float loop_timer;
    MarvelOriginalCharacterStartVec3 max,speed,max_written,speed_written;
    MarvelOriginalCharacterStartRef animation,damage;
} Fixture;
static bool hit(Fixture*f,const MarvelOriginalCharacterStartCall*c,int e){assert(c==&f->call&&f->n<sizeof(f->events)/sizeof(*f->events));f->events[f->n++]=e;return f->fail_at!=(int)f->n;}
#define E(k) Fixture*f=u;if(!hit(f,c,k))return false
#define OWN(name,k) static bool name(void*u,const MarvelOriginalCharacterStartCall*c){E(k);return c->actor==ACTOR&&c->source_visit==17;}
#define BOOLGET(name,k,field) static bool name(void*u,const MarvelOriginalCharacterStartCall*c,bool*out){E(k);*out=f->field;return true;}
#define ATTBOOL(name,k,field) static bool name(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,bool*out){E(k);assert(r==ATTACK);*out=f->field;return true;}
#define REFGET(name,k,ref) static bool name(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef*out){E(k);*out=ref;return true;}
OWN(cown,COWN)
OWN(pown,POWN)
static bool row(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r){E(ROW_OWN);return r==ATTACK&&!f->wrong_row;}
ATTBOOL(keep,KEEP,keep)
ATTBOOL(keep_combo,KEEP_COMBO,keep_combo)
BOOLGET(from_combo,FROM_COMBO,from_combo)
REFGET(body,BODY,BODY_REF)
static bool disp(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartRef*out){E(DISP);assert(r==BODY_REF);*out=DISP_REF;return true;}
static bool max_speed(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartVec3*out){E(MAX_SPEED);assert(r==DISP_REF);*out=f->max;return true;}
static bool set_max(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartVec3 v){E(SET_MAX);assert(r==DISP_REF);f->max_writes++;f->max_written=v;return true;}
ATTBOOL(hard,HARD_STOP,hard_stop)
static bool speed(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartVec3*out){E(SPEED);assert(r==DISP_REF);*out=f->speed;return true;}
static bool set_speed(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartVec3 v){E(SET_SPEED);assert(r==DISP_REF);f->speed_writes++;f->speed_written=v;return true;}
ATTBOOL(vertical,VERTICAL,vertical)
static bool apply_vertical(void*u,const MarvelOriginalCharacterStartCall*c){E(APPLY_VERTICAL);f->vertical_calls++;return true;}
static bool alt(void*u,const MarvelOriginalCharacterStartCall*c,int32_t*out){E(ALT);*out=f->counter;return true;}
static bool set_alt(void*u,const MarvelOriginalCharacterStartCall*c,int32_t n){E(SET_ALT);f->counter=n;return true;}
static bool set_moving(void*u,const MarvelOriginalCharacterStartCall*c,bool v){E(SET_MOVING);assert(v==f->moving);f->started_moving=v;return true;}
BOOLGET(in_air,IN_AIR,air)
static bool set_air(void*u,const MarvelOriginalCharacterStartCall*c,bool v){E(SET_AIR);assert(v==f->air);f->started_air=v;return true;}
static bool set_shot(void*u,const MarvelOriginalCharacterStartCall*c,int32_t n){E(SET_SHOT);assert(n==0);return true;}
BOOLGET(get_moving,GET_MOVING,started_moving)
BOOLGET(get_air,GET_AIR,started_air)
static bool animator(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartRef*out){E(ANIMATOR);assert(r==ATTACK);*out=f->animator_null?0:ANIMATOR_REF;return true;}
static bool animation_info(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef a,MarvelOriginalCharacterStartRef r,int32_t flags,MarvelOriginalAttackAnimationInfo*out){
    E(ANIM_INFO);assert(a==(f->animator_null?0:ANIMATOR_REF)&&r==ATTACK);f->flags=flags;
    *out=(MarvelOriginalAttackAnimationInfo){f->anim_absent?0:ANIM_REF,f->loop_absent?0:LOOP_REF,0.125f};return true;
}
static bool loop(void*u,const MarvelOriginalCharacterStartCall*c,float x){E(LOOP);f->loop_timer=x;return true;}
BOOLGET(damage_auth,DAMAGE_AUTH,damage_auth)
static bool gen_damage(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartRef*out){E(GENERATE_DAMAGE);assert(r==ATTACK);*out=f->damage_null?0:DAMAGE_REF;return true;}
static bool set_damage(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r){E(SET_DAMAGE);f->damage_writes++;f->damage=r;return true;}
BOOLGET(auth,AUTH,auth)
static bool setup(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,int32_t type,bool*out){E(SETUP_HOMING);assert(r==ATTACK&&type==f->data_type);*out=f->homing_set;return true;}
REFGET(replication,REPLICATION,REPL_REF)
static bool set_repl(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,int32_t type,bool v){E(SET_REPLICATE);assert(r==REPL_REF&&type==f->data_type&&v);f->rep_writes++;return true;}
static bool homing(void*u,const MarvelOriginalCharacterStartCall*c,int32_t type){E(APPLY_HOMING);assert(type==f->data_type);f->homing_calls++;return true;}
REFGET(pushback,PUSHBACK,PUSHBACK_REF)
static bool reset_pushback(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r){E(RESET_PUSHBACK);assert(r==PUSHBACK_REF);f->push_reset++;return true;}
static bool set_phase(void*u,const MarvelOriginalCharacterStartCall*c,int32_t p){E(SET_PHASE);f->phase_writes++;f->last_phase=p;return true;}
static bool set_attack(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r){E(SET_ATTACK);assert(r==ATTACK);f->attack_writes++;return true;}
static bool armor(void*u,const MarvelOriginalCharacterStartCall*c,bool v){E(SET_ARMOR);assert(v);f->armor_writes++;return true;}
static bool empty(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,bool*out){E(STRING_EMPTY);assert(!r||r==ANIM_REF||r==LOOP_REF);*out=!r;return true;}
static bool play_anim(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartRef name){E(PLAY_ANIM);assert(r==ATTACK&&(name==ANIM_REF||name==LOOP_REF));f->anim_calls++;f->animation=name;return true;}
REFGET(message_system,MSG_SYSTEM,MSG_REF)
static bool new_message(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartRef*out){E(NEW_MESSAGE);assert(!r||r==ATTACK);*out=EXTRA_REF;return true;}
static bool send(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef sys,MarvelOriginalCharacterStartRef sender,int32_t code,MarvelOriginalCharacterStartRef extra,bool a,bool b){E(SEND);assert(sys==MSG_REF&&sender==ACTOR&&code==38&&extra==EXTRA_REF&&!a&&!b);f->msg_calls++;return true;}
#undef E
#undef OWN
#undef BOOLGET
#undef ATTBOOL
#undef REFGET
static void init(Fixture*f){
    *f=(Fixture){0};f->call=(MarvelOriginalCharacterStartCall){ACTOR,17};
    f->ops=(MarvelOriginalCharacterStartAttackOps){.ctx=f,.owns_character_body=cown,.owns_player_body=pown,.owns_typed_melee_attack=row,
        .keep_speed_during_antic=keep,.keep_speed_from_combo=keep_combo,.current_attack_from_combo=from_combo,.body_component=body,.displacement=disp,.max_speed=max_speed,.set_max_speed=set_max,
        .hard_stop_on_start=hard,.speed=speed,.set_speed=set_speed,.vertical_movement_antic=vertical,.apply_attack_vertical_movement=apply_vertical,
        .alternate_counter=alt,.set_alternate_counter=set_alt,.set_started_in_movement=set_moving,.in_air=in_air,.set_started_in_air=set_air,
        .set_shot_index=set_shot,.started_in_movement=get_moving,.started_in_air=get_air,.attack_animator=animator,.attack_animation_info=animation_info,
        .set_attack_loop_timer=loop,.damage_authority=damage_auth,.generate_damage_info=gen_damage,.set_current_attack_damage_info=set_damage,
        .authority=auth,.setup_homing_target=setup,.replication=replication,.set_replicate_homing_data=set_repl,.apply_homing_speed_y=homing,
        .pushback=pushback,.reset_mirrored_pushback=reset_pushback,.set_current_attack_phase=set_phase,.set_current_attack=set_attack,
        .set_attack_armor_active=armor,.string_is_null_or_empty=empty,.play_attack_animation=play_anim,
        .message_system=message_system,.new_player_start_attack_message=new_message,.send_message=send};
    f->max=(MarvelOriginalCharacterStartVec3){3,-4,5};f->speed=(MarvelOriginalCharacterStartVec3){-2,7,-8};f->counter=1;
    f->data_type=2;f->phase=1;f->moving=f->air=f->hard_stop=f->vertical=f->damage_auth=f->auth=f->check_homing=f->homing_set=true;
}
static bool run(Fixture*f,MarvelOriginalCharacterStartRef r,bool player){
    return player?marvel_original_player_start_attack(&f->ops,&f->call,r,f->moving,f->data_type,f->check_homing,f->phase):
      marvel_original_character_start_attack(&f->ops,&f->call,r,f->moving,f->data_type,f->check_homing,f->phase);
}
static void expect(Fixture*f,const int*e,size_t n){assert(f->n==n&&!memcmp(f->events,e,n*sizeof(*e)));}
#define EXPECT(f,...) expect(f,(int[]){__VA_ARGS__},sizeof((int[]){__VA_ARGS__})/sizeof(int))
#define FULL COWN,ROW_OWN,KEEP,KEEP_COMBO,BODY,DISP,MAX_SPEED,SET_MAX,HARD_STOP,BODY,DISP,SPEED,SET_SPEED,VERTICAL,APPLY_VERTICAL,ALT,SET_ALT,SET_MOVING,IN_AIR,SET_AIR,SET_SHOT,GET_MOVING,GET_AIR,ALT,ANIMATOR,ANIM_INFO,LOOP,DAMAGE_AUTH,GENERATE_DAMAGE,SET_DAMAGE,AUTH,SETUP_HOMING,REPLICATION,SET_REPLICATE,APPLY_HOMING,PUSHBACK,RESET_PUSHBACK,SET_PHASE,SET_ATTACK,SET_ARMOR,STRING_EMPTY,PLAY_ANIM
int main(void){
    Fixture f;unsigned n=0;
    init(&f);assert(run(&f,0,false));EXPECT(&f,COWN);n++;
    init(&f);assert(run(&f,0,true)&&f.msg_calls==1);EXPECT(&f,POWN,COWN,MSG_SYSTEM,NEW_MESSAGE,SEND);n++;
    init(&f);assert(run(&f,ATTACK,false)&&f.max_writes==1&&f.max_written.x==0&&f.max_written.y==0&&f.max_written.z==5&&f.speed_writes==1&&f.speed_written.z==-8&&f.vertical_calls==1&&f.counter==2&&f.flags==3&&f.loop_timer==0.125f&&f.damage==DAMAGE_REF&&f.rep_writes==1&&f.homing_calls==1&&f.push_reset==1&&f.last_phase==1&&f.animation==ANIM_REF);
    EXPECT(&f,FULL);n++;
    init(&f);assert(run(&f,ATTACK,true)&&f.msg_calls==1);EXPECT(&f,POWN,FULL,MSG_SYSTEM,NEW_MESSAGE,SEND);n++;
    init(&f);f.keep=true;assert(run(&f,ATTACK,false)&&!f.max_writes&&f.speed_writes==1);n++;
    init(&f);f.keep_combo=f.from_combo=true;assert(run(&f,ATTACK,false)&&!f.max_writes);n++;
    init(&f);f.keep_combo=true;assert(run(&f,ATTACK,false)&&f.max_writes==1);n++;
    init(&f);f.hard_stop=false;f.vertical=false;assert(run(&f,ATTACK,false)&&!f.speed_writes&&!f.vertical_calls);n++;
    init(&f);f.damage_auth=false;f.auth=false;assert(run(&f,ATTACK,false)&&!f.damage_writes&&!f.rep_writes&&!f.homing_calls&&!f.push_reset&&f.phase_writes==1);n++;
    init(&f);f.check_homing=false;assert(run(&f,ATTACK,false)&&!f.rep_writes&&!f.homing_calls&&f.push_reset==1);n++;
    init(&f);f.homing_set=false;assert(run(&f,ATTACK,false)&&!f.rep_writes&&!f.homing_calls&&f.push_reset==1);n++;
    init(&f);f.damage_null=true;assert(run(&f,ATTACK,false)&&f.damage_writes==1&&!f.damage);n++;
    init(&f);f.animator_null=true;assert(run(&f,ATTACK,false)&&f.anim_calls==1);n++;
    init(&f);f.phase=2;assert(run(&f,ATTACK,false)&&f.animation==LOOP_REF&&f.last_phase==2);n++;
    init(&f);f.anim_absent=true;assert(run(&f,ATTACK,false)&&f.animation==LOOP_REF);n++;
    init(&f);f.anim_absent=f.loop_absent=true;assert(run(&f,ATTACK,false)&&!f.anim_calls);n++;
    init(&f);f.counter=INT32_MAX;f.air=false;assert(run(&f,ATTACK,false)&&f.counter==INT32_MIN&&f.flags==2);n++;
    init(&f);f.counter=0;f.air=false;assert(run(&f,ATTACK,false)&&f.flags==0);n++;
    for(unsigned k=0;k<8;k++){assert(marvel_original_character_get_attack_animation_flags(k&1,k&2,k&4)==((k&2?1:0)|(k&4?2:0)));n++;}
    init(&f);f.wrong_row=true;assert(!run(&f,ATTACK,true)&&!f.msg_calls&&!f.max_writes);EXPECT(&f,POWN,COWN,ROW_OWN);n++;
    const int full=sizeof((int[]){POWN,FULL,MSG_SYSTEM,NEW_MESSAGE,SEND})/sizeof(int);
    for(int k=1;k<=full;k++){init(&f);f.fail_at=k;assert(!run(&f,ATTACK,true)&&!f.msg_calls&&f.n==(unsigned)k);n++;}
    init(&f);f.ops.setup_homing_target=NULL;f.check_homing=false;assert(run(&f,ATTACK,false)&&f.push_reset==1);n++;
    init(&f);f.ops.setup_homing_target=NULL;assert(!run(&f,ATTACK,false)&&!f.phase_writes);n++;
    init(&f);f.ops.send_message=NULL;assert(!run(&f,ATTACK,true)&&f.anim_calls==1&&!f.msg_calls);n++;
    printf("PASS: %u original shared Character/Player StartAttack callback/order/negative fixture checks; no gameplay actor, effects or packets\n",n);
}
