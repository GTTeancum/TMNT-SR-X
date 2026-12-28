/* Abstract source callback trace linked to exact R167+R168 implementation.
 * No product actor, real Animator, body/attack/physics or replication. */
#include "marvel_original_character_update_attack.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

enum Event { OWN=1,ATTACK,ANIMATOR,FLAGS_OWN,MOVING,AIR,ALT,INFO,HOMING,HOMING_SET,BODY,DISP,SPEED,SET_SPEED,MAX,SET_MAX,
    REPL,REPL_SET,FINISHED,NAME,EQUAL,PHASE,EMPTY,ANTIC,PLAY,TIMER,FROZEN,SET_TIMER,RECOVERY };
enum Ref { ACTOR=1,ROW=2,ANIMATOR_REF=3,ANTIC_REF=4,LOOP_REF=5,RECOVERY_REF=6,OTHER_REF=7,BODY_REF=8,DISP_REF=9,REPL_REF=10 };
typedef struct Fixture {
    MarvelOriginalCharacterStartCall call;
    MarvelOriginalCharacterStartAttackOps shared;
    MarvelOriginalCharacterStopAttackOps homing_ops;
    MarvelOriginalCharacterUpdateAttackOps ops;
    int event[100],fail_at,attack_reads,wrong_attack_at,homing_reads,loop_reads,body_reads,disp_reads,homing_writes,
        loop_writes,speed_writes,max_writes,rep_writes,antic_calls,recovery_calls,play_calls;
    unsigned n;
    MarvelOriginalAttackNullableFloat homing,loop;
    bool wrong_displacement,body_finished,null_attack,null_animator,moving,air,frozen,loop_absent,recovery_absent,
        homing_second_absent,loop_second_absent;
    int32_t phase,counter,data_type,flags_seen;
    float dt;
    MarvelOriginalCharacterStartRef name,last_play;
    MarvelOriginalCharacterStartVec3 speed_written,max_written;
} Fixture;
static bool hit(Fixture*f,const MarvelOriginalCharacterStartCall*c,int e){assert(c==&f->call&&f->n<sizeof(f->event)/sizeof(*f->event));f->event[f->n++]=e;return f->fail_at!=(int)f->n;}
#define E(e) Fixture*f=u;if(!hit(f,c,e))return false
#define BGET(name,e,field) static bool name(void*u,const MarvelOriginalCharacterStartCall*c,bool*out){E(e);*out=f->field;return true;}
static bool own(void*u,const MarvelOriginalCharacterStartCall*c,float dt,int32_t type){E(OWN);return c->actor==ACTOR&&c->source_visit==31&&dt==f->dt&&type==f->data_type;}
static bool attack(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef*out){E(ATTACK);f->attack_reads++;*out=f->null_attack?0:f->attack_reads==f->wrong_attack_at?99:ROW;return true;}
static bool animator(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef row,MarvelOriginalCharacterStartRef*out){E(ANIMATOR);assert(row==ROW);*out=f->null_animator?0:ANIMATOR_REF;return true;}
static bool flags_own(void*u,const MarvelOriginalCharacterStartCall*c){E(FLAGS_OWN);return true;}
BGET(moving,MOVING,moving)
BGET(air,AIR,air)
static bool alt(void*u,const MarvelOriginalCharacterStartCall*c,int32_t*out){E(ALT);*out=f->counter;return true;}
static bool info(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef animator_ref,MarvelOriginalCharacterStartRef row,int32_t flags,MarvelOriginalAttackAnimationInfo*out){
    E(INFO);assert(animator_ref==(f->null_animator?0:ANIMATOR_REF)&&row==ROW);f->flags_seen=flags;
    *out=(MarvelOriginalAttackAnimationInfo){ANTIC_REF,f->loop_absent?0:LOOP_REF,{true,1.f},f->recovery_absent?0:RECOVERY_REF};return true;
}
static bool homing(void*u,const MarvelOriginalCharacterStartCall*c,int32_t type,MarvelOriginalAttackNullableFloat*out){
    E(HOMING);assert(type==f->data_type);f->homing_reads++;*out=f->homing_second_absent&&f->homing_reads==2?(MarvelOriginalAttackNullableFloat){false,0}:f->homing;return true;
}
static bool set_homing(void*u,const MarvelOriginalCharacterStartCall*c,int32_t type,MarvelOriginalAttackNullableFloat v){E(HOMING_SET);assert(type==f->data_type);f->homing=v;f->homing_writes++;return true;}
static bool body(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef*out){E(BODY);f->body_reads++;*out=BODY_REF;return true;}
static bool disp(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef b,MarvelOriginalCharacterStartRef*out){
    E(DISP);assert(b==BODY_REF);f->disp_reads++;*out=f->wrong_displacement&&f->disp_reads==2?99:DISP_REF;return true;
}
static bool speed(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartVec3*out){E(SPEED);assert(r==DISP_REF);*out=(MarvelOriginalCharacterStartVec3){1,2,3};return true;}
static bool max(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartVec3*out){E(MAX);assert(r==DISP_REF);*out=(MarvelOriginalCharacterStartVec3){4,5,6};return true;}
static bool set_speed(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartVec3 v){E(SET_SPEED);assert(r==DISP_REF);f->speed_written=v;f->speed_writes++;return true;}
static bool set_max(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartVec3 v){E(SET_MAX);assert(r==DISP_REF);f->max_written=v;f->max_writes++;return true;}
static bool repl(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef*out){E(REPL);*out=REPL_REF;return true;}
static bool repl_set(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,int32_t type,bool yes){E(REPL_SET);assert(r==REPL_REF&&type==f->data_type&&!yes);f->rep_writes++;return true;}
static bool finished(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef a,bool*out){E(FINISHED);assert(a==ANIMATOR_REF);*out=f->body_finished;return true;}
static bool name(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef a,MarvelOriginalCharacterStartRef*out){E(NAME);assert(a==ANIMATOR_REF);*out=f->name;return true;}
static bool equal(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef a,MarvelOriginalCharacterStartRef b,int32_t comp,bool*out){E(EQUAL);assert(comp==3);*out=a==b;return true;}
static bool phase(void*u,const MarvelOriginalCharacterStartCall*c,int32_t*out){E(PHASE);*out=f->phase;return true;}
static bool empty(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef s,bool*out){E(EMPTY);*out=!s;return true;}
static bool antic(void*u,const MarvelOriginalCharacterStartCall*c){E(ANTIC);f->antic_calls++;f->phase=2;return true;}
static bool recovery(void*u,const MarvelOriginalCharacterStartCall*c){E(RECOVERY);f->recovery_calls++;f->phase=3;return true;}
static bool play(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef row,MarvelOriginalCharacterStartRef s){E(PLAY);assert(row==ROW&&(s==LOOP_REF||s==RECOVERY_REF));f->play_calls++;f->last_play=f->name=s;return true;}
static bool timer(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalAttackNullableFloat*out){E(TIMER);f->loop_reads++;*out=f->loop_second_absent&&f->loop_reads==2?(MarvelOriginalAttackNullableFloat){false,0}:f->loop;return true;}
BGET(frozen,FROZEN,frozen)
static bool set_timer(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalAttackNullableFloat v){E(SET_TIMER);f->loop=v;f->loop_writes++;return true;}
#undef E
#undef BGET
static void init(Fixture*f){
    *f=(Fixture){0};f->call=(MarvelOriginalCharacterStartCall){ACTOR,31};
    f->shared=(MarvelOriginalCharacterStartAttackOps){.ctx=f,.started_in_movement=moving,.started_in_air=air,.alternate_counter=alt,
        .attack_animator=animator,.attack_animation_info=info,.body_component=body,.displacement=disp,.speed=speed,.set_speed=set_speed,
        .max_speed=max,.set_max_speed=set_max,.replication=repl,.set_replicate_homing_data=repl_set,.string_is_null_or_empty=empty,
        .play_attack_animation=play,.set_attack_loop_timer=set_timer};
    f->homing_ops=(MarvelOriginalCharacterStopAttackOps){.ctx=f,.set_homing_timer=set_homing};
    f->ops=(MarvelOriginalCharacterUpdateAttackOps){.ctx=f,.shared=&f->shared,.homing=&f->homing_ops,
        .owns_update_attack_body=own,.owns_current_animation_flags_body=flags_own,.current_attack=attack,.homing_timer=homing,
        .animator_finished=finished,.current_animation_name=name,.string_equals=equal,.current_attack_phase=phase,
        .on_attack_antic_end=antic,.on_attack_recovery_start=recovery,.attack_loop_timer=timer,.is_frozen=frozen};
    f->dt=0.125f;f->data_type=1;f->name=OTHER_REF;f->phase=2;f->air=f->moving=true;f->counter=2;
}
static bool run(Fixture*f,bool*out){return marvel_original_character_update_attack(&f->ops,&f->call,f->dt,f->data_type,out);}
static void expect(Fixture*f,const int*e,size_t n){assert(f->n==n&&!memcmp(f->event,e,n*sizeof(*e)));}
#define EXPECT(f,...) expect(f,(int[]){__VA_ARGS__},sizeof((int[]){__VA_ARGS__})/sizeof(int))
#define PREFIX OWN,ATTACK,ATTACK,ANIMATOR,FLAGS_OWN,MOVING,AIR,ALT,INFO
#define EXPIRE HOMING,HOMING,HOMING_SET,HOMING,BODY,DISP,BODY,DISP,SPEED,SET_SPEED,BODY,DISP,BODY,DISP,MAX,SET_MAX,HOMING_SET,REPL,REPL_SET
#define LOOP_RECOVERY NAME,EQUAL,TIMER,FROZEN,TIMER,SET_TIMER,TIMER,EMPTY,PHASE,RECOVERY,PLAY
int main(void){
    Fixture f;bool done;int32_t flags;unsigned n=0;
    init(&f);f.null_attack=true;assert(run(&f,&done)&&done);EXPECT(&f,OWN,ATTACK);n++;
    init(&f);assert(marvel_original_character_get_current_attack_animation_flags(&f.ops,&f.call,&flags)&&flags==3);EXPECT(&f,FLAGS_OWN,MOVING,AIR,ALT);n++;
    init(&f);assert(run(&f,&done)&&!done&&f.flags_seen==3);EXPECT(&f,PREFIX,HOMING,FINISHED,NAME,EQUAL);n++;
    init(&f);f.homing=(MarvelOriginalAttackNullableFloat){true,0.5f};assert(run(&f,&done)&&!done&&f.homing.present&&f.homing.value==0.375f&&f.homing_writes==1&&!f.speed_writes);
    EXPECT(&f,PREFIX,HOMING,HOMING,HOMING_SET,HOMING,FINISHED,NAME,EQUAL);n++;
    init(&f);f.homing=(MarvelOriginalAttackNullableFloat){true,0.125f};assert(run(&f,&done)&&!done&&!f.homing.present&&f.homing_writes==2&&f.speed_writes==1&&f.max_writes==1&&f.speed_written.x==1&&f.speed_written.y==0&&f.speed_written.z==3&&f.max_written.x==4&&f.max_written.y==0&&f.max_written.z==6&&f.rep_writes==1);
    EXPECT(&f,PREFIX,EXPIRE,FINISHED,NAME,EQUAL);n++;
    init(&f);f.homing=(MarvelOriginalAttackNullableFloat){true,0.5f};f.homing_second_absent=true;assert(run(&f,&done)&&!done&&!f.homing.present&&!f.speed_writes);n++;
    init(&f);f.homing=(MarvelOriginalAttackNullableFloat){true,NAN};assert(run(&f,&done)&&!done&&f.homing.present&&isnan(f.homing.value)&&!f.speed_writes);n++;
    init(&f);f.body_finished=true;f.name=ANTIC_REF;f.loop_absent=true;assert(run(&f,&done)&&done&&!f.play_calls);EXPECT(&f,PREFIX,HOMING,FINISHED,NAME,EQUAL,EMPTY);n++;
    init(&f);f.body_finished=true;f.name=ANTIC_REF;f.phase=1;assert(run(&f,&done)&&!done&&f.antic_calls==1&&f.play_calls==1&&f.last_play==LOOP_REF);
    EXPECT(&f,PREFIX,HOMING,FINISHED,NAME,EQUAL,EMPTY,PHASE,ANTIC,PLAY,NAME,EQUAL,TIMER);n++;
    init(&f);f.body_finished=true;f.name=OTHER_REF;f.phase=1;assert(run(&f,&done)&&!done&&f.antic_calls==1&&f.last_play==LOOP_REF);
    EXPECT(&f,PREFIX,HOMING,FINISHED,NAME,EQUAL,PHASE,EMPTY,PHASE,ANTIC,PLAY,NAME,EQUAL,TIMER);n++;
    init(&f);f.body_finished=true;f.name=ANTIC_REF;f.phase=2;assert(run(&f,&done)&&!done&&!f.antic_calls&&f.last_play==LOOP_REF);
    EXPECT(&f,PREFIX,HOMING,FINISHED,NAME,EQUAL,EMPTY,PHASE,PLAY,NAME,EQUAL,TIMER);n++;
    init(&f);f.body_finished=true;f.name=LOOP_REF;f.phase=3;f.recovery_absent=true;assert(run(&f,&done)&&done);
    EXPECT(&f,PREFIX,HOMING,FINISHED,NAME,EQUAL,PHASE,PHASE,NAME,EQUAL,EMPTY);n++;
    init(&f);f.body_finished=true;f.name=RECOVERY_REF;f.phase=3;assert(run(&f,&done)&&done);
    EXPECT(&f,PREFIX,HOMING,FINISHED,NAME,EQUAL,PHASE,PHASE,NAME,EQUAL,NAME,EQUAL);n++;
    init(&f);f.body_finished=true;f.name=RECOVERY_REF;f.phase=2;assert(run(&f,&done)&&done);
    EXPECT(&f,PREFIX,HOMING,FINISHED,NAME,EQUAL,PHASE,PHASE,NAME,EQUAL);n++;
    init(&f);f.name=LOOP_REF;assert(run(&f,&done)&&!done&&!f.loop_writes);
    EXPECT(&f,PREFIX,HOMING,FINISHED,NAME,EQUAL,TIMER);n++;
    init(&f);f.name=LOOP_REF;f.loop=(MarvelOriginalAttackNullableFloat){true,1.f};f.frozen=true;assert(run(&f,&done)&&!done&&!f.loop_writes);
    EXPECT(&f,PREFIX,HOMING,FINISHED,NAME,EQUAL,TIMER,FROZEN);n++;
    init(&f);f.name=LOOP_REF;f.loop=(MarvelOriginalAttackNullableFloat){true,1.f};assert(run(&f,&done)&&!done&&f.loop.value==0.875f&&f.loop_writes==1);
    EXPECT(&f,PREFIX,HOMING,FINISHED,NAME,EQUAL,TIMER,FROZEN,TIMER,SET_TIMER,TIMER);n++;
    init(&f);f.name=LOOP_REF;f.loop=(MarvelOriginalAttackNullableFloat){true,0.125f};f.recovery_absent=true;assert(run(&f,&done)&&done&&!f.recovery_calls);
    EXPECT(&f,PREFIX,HOMING,FINISHED,NAME,EQUAL,TIMER,FROZEN,TIMER,SET_TIMER,TIMER,EMPTY);n++;
    init(&f);f.name=LOOP_REF;f.loop=(MarvelOriginalAttackNullableFloat){true,0.125f};assert(run(&f,&done)&&!done&&f.recovery_calls==1&&f.last_play==RECOVERY_REF);
    EXPECT(&f,PREFIX,HOMING,FINISHED,LOOP_RECOVERY);n++;
    init(&f);f.name=LOOP_REF;f.loop=(MarvelOriginalAttackNullableFloat){true,0};f.phase=3;assert(run(&f,&done)&&!done&&!f.recovery_calls&&f.last_play==RECOVERY_REF);
    EXPECT(&f,PREFIX,HOMING,FINISHED,NAME,EQUAL,TIMER,FROZEN,TIMER,SET_TIMER,TIMER,EMPTY,PHASE,PLAY);n++;
    init(&f);f.name=LOOP_REF;f.loop=(MarvelOriginalAttackNullableFloat){true,0.5f};f.loop_second_absent=true;assert(run(&f,&done)&&!done&&!f.loop.present&&!f.recovery_calls);n++;
    init(&f);f.name=LOOP_REF;f.loop=(MarvelOriginalAttackNullableFloat){true,NAN};assert(run(&f,&done)&&!done&&isnan(f.loop.value)&&!f.recovery_calls);n++;
    init(&f);f.homing=(MarvelOriginalAttackNullableFloat){true,0.125f};f.name=LOOP_REF;f.loop=(MarvelOriginalAttackNullableFloat){true,0.125f};
    assert(run(&f,&done)&&!done&&f.recovery_calls==1&&f.rep_writes==1);EXPECT(&f,PREFIX,EXPIRE,FINISHED,LOOP_RECOVERY);n++;
    const int full=sizeof((int[]){PREFIX,EXPIRE,FINISHED,LOOP_RECOVERY})/sizeof(int);
    for(int k=1;k<=full;k++){
        init(&f);f.homing=(MarvelOriginalAttackNullableFloat){true,0.125f};f.name=LOOP_REF;f.loop=(MarvelOriginalAttackNullableFloat){true,0.125f};f.fail_at=k;
        assert(!run(&f,&done)&&!done&&f.n==(unsigned)k);n++;
    }
    init(&f);f.wrong_attack_at=2;assert(!run(&f,&done)&&!done&&!f.body_reads);n++;
    init(&f);f.homing=(MarvelOriginalAttackNullableFloat){true,0};f.wrong_displacement=true;assert(!run(&f,&done)&&!done&&!f.speed_writes);n++;
    init(&f);f.null_animator=true;assert(!run(&f,&done)&&!done);n++;
    init(&f);f.homing=(MarvelOriginalAttackNullableFloat){true,0.125f};f.ops.homing=NULL;assert(!run(&f,&done)&&!done&&!f.speed_writes);n++;
    init(&f);f.ops.homing=NULL;assert(run(&f,&done)&&!done);n++;
    init(&f);f.name=LOOP_REF;f.loop=(MarvelOriginalAttackNullableFloat){true,0.125f};f.ops.on_attack_recovery_start=NULL;assert(!run(&f,&done)&&!done&&!f.play_calls);n++;
    printf("PASS: %u exact original shared UpdateAttack/nullable homing/animation/loop callback checks; no actor, physics or effects\n",n);
}
