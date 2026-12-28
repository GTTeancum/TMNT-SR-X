/* Abstract actual-source callback trace; no product attack, actor, damage
 * reset, homing behavior, passive use, input or packets. */
#include "marvel_original_character_stop_attack.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

enum Event{COWN=1,POWN,HOWN,ROWN,KEEP,SET_ATTACK,GET_DAMAGE,RESET_DAMAGE,SET_DAMAGE,PHASE,TIMER,
    HOMING_TIMER,HOMING_TARGET,HOMING_SPEED,REPLICATION,REPLICATE,SHOT,ARMOR,TEAM,USE,READY,UNLOCKED,SPECIAL,
    GET_ATTACK,STEPS,COUNT,CONSUME};
enum Ref{ACTOR=1,ATTACK_REF=2,DAMAGE_REF=3,REPL_REF=4,STEP_LIST=5};
typedef struct Fixture{
    MarvelOriginalCharacterStartCall call;MarvelOriginalCharacterStartAttackOps shared;MarvelOriginalCharacterStopAttackOps ops;
    int event[64],fail_at,stores,damage_resets,phase_writes,timer_writes,homing_slot,homing_writes,replication_writes,
        armor_writes,team_writes,consume_calls;
    unsigned n;
    int32_t last_phase,step_count;
    bool keep,damage_null,attack_null,use,ready,unlocked,special;
} Fixture;
static bool hit(Fixture*f,const MarvelOriginalCharacterStartCall*c,int k){assert(c==&f->call&&f->n<sizeof(f->event)/sizeof(*f->event));f->event[f->n++]=k;return f->fail_at!=(int)f->n;}
#define E(k) Fixture*f=u;if(!hit(f,c,k))return false
#define OWN(name,k) static bool name(void*u,const MarvelOriginalCharacterStartCall*c){E(k);return c->actor==ACTOR&&c->source_visit==31;}
#define BGET(name,k,field) static bool name(void*u,const MarvelOriginalCharacterStartCall*c,bool*out){E(k);*out=f->field;return true;}
OWN(cown,COWN)
OWN(pown,POWN)
OWN(hown,HOWN)
OWN(rown,ROWN)
BGET(keep,KEEP,keep)
static bool set_attack(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r){E(SET_ATTACK);assert(!r);f->stores++;return true;}
static bool get_damage(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef*out){E(GET_DAMAGE);*out=f->damage_null?0:DAMAGE_REF;return true;}
static bool reset_damage(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r){E(RESET_DAMAGE);assert(r==DAMAGE_REF);f->damage_resets++;return true;}
static bool set_damage(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r){E(SET_DAMAGE);assert(!r);return true;}
static bool phase(void*u,const MarvelOriginalCharacterStartCall*c,int32_t v){E(PHASE);f->phase_writes++;f->last_phase=v;return true;}
static bool timer(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalAttackNullableFloat v){E(TIMER);assert(!v.present&&v.value==0.f);f->timer_writes++;return true;}
static bool homing_timer(void*u,const MarvelOriginalCharacterStartCall*c,int32_t slot,MarvelOriginalAttackNullableFloat v){E(HOMING_TIMER);assert(slot==f->homing_slot&&!v.present&&v.value==0.f);f->homing_writes++;return true;}
static bool homing_target(void*u,const MarvelOriginalCharacterStartCall*c,int32_t slot,MarvelOriginalCharacterStartRef r){E(HOMING_TARGET);assert(slot==f->homing_slot&&!r);f->homing_writes++;return true;}
static bool homing_speed(void*u,const MarvelOriginalCharacterStartCall*c,int32_t slot,float v){E(HOMING_SPEED);assert(slot==f->homing_slot&&v==0.f);f->homing_writes++;return true;}
static bool replication(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef*out){E(REPLICATION);*out=REPL_REF;return true;}
static bool replicate(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,int32_t slot,bool v){E(REPLICATE);assert(r==REPL_REF&&slot==f->homing_slot&&!v);f->replication_writes++;f->homing_slot++;return true;}
static bool shot(void*u,const MarvelOriginalCharacterStartCall*c,int32_t v){E(SHOT);assert(!v);return true;}
static bool armor(void*u,const MarvelOriginalCharacterStartCall*c,bool v){E(ARMOR);assert(v);f->armor_writes++;return true;}
static bool team(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r){E(TEAM);assert(!r);f->team_writes++;return true;}
BGET(use,USE,use)
BGET(ready,READY,ready)
BGET(unlocked,UNLOCKED,unlocked)
BGET(special,SPECIAL,special)
static bool get_attack(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef*out){E(GET_ATTACK);*out=f->attack_null?0:ATTACK_REF;return true;}
static bool steps(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartRef*out){E(STEPS);assert(r==ATTACK_REF);*out=STEP_LIST;return true;}
static bool count(void*u,const MarvelOriginalCharacterStartCall*c,MarvelOriginalCharacterStartRef r,int32_t*out){E(COUNT);assert(r==STEP_LIST);*out=f->step_count;return true;}
static bool consume(void*u,const MarvelOriginalCharacterStartCall*c,bool special_arg){E(CONSUME);assert(!special_arg);f->consume_calls++;return true;}
#undef E
#undef OWN
#undef BGET
static void init(Fixture*f){
    *f=(Fixture){0};f->call=(MarvelOriginalCharacterStartCall){ACTOR,31};
    f->shared=(MarvelOriginalCharacterStartAttackOps){.ctx=f,.set_current_attack=set_attack,.set_current_attack_damage_info=set_damage,
        .set_current_attack_phase=phase,.set_attack_loop_timer=timer,.replication=replication,.set_replicate_homing_data=replicate,
        .set_shot_index=shot,.set_attack_armor_active=armor};
    f->ops=(MarvelOriginalCharacterStopAttackOps){.ctx=f,.shared=&f->shared,.owns_character_stop_body=cown,.owns_player_stop_body=pown,
        .owns_clear_homing_body=hown,.owns_recovery_start_body=rown,.keep_attack_data_on_packet_read=keep,.current_attack_damage_info=get_damage,
        .reset_damage_info=reset_damage,.set_homing_timer=homing_timer,.set_homing_target=homing_target,.set_homing_speed_y=homing_speed,
        .set_current_team_swap_settings=team,.use_passive_on_first_melee_attack=use,.is_passive_ability_ready=ready,.is_passive_unlocked=unlocked,
        .is_in_special_attack=special,.current_attack=get_attack,.projectile_attack_steps=steps,.projectile_attack_step_count=count,.consume_passive_ability=consume};
    f->use=f->ready=f->unlocked=true;
}
static bool run(Fixture*f,bool player,bool continuing){
    return player?marvel_original_player_stop_attack(&f->ops,&f->call,continuing):marvel_original_character_stop_attack(&f->ops,&f->call,continuing);
}
static void expect(Fixture*f,const int*e,size_t n){assert(f->n==n&&!memcmp(f->event,e,n*sizeof(*e)));}
#define EXPECT(f,...) expect(f,(int[]){__VA_ARGS__},sizeof((int[]){__VA_ARGS__})/sizeof(int))
#define HOMING HOWN,HOMING_TIMER,HOMING_TARGET,HOMING_SPEED,REPLICATION,REPLICATE,HOMING_TIMER,HOMING_TARGET,HOMING_SPEED,REPLICATION,REPLICATE
#define BASE COWN,KEEP,SET_ATTACK,GET_DAMAGE,RESET_DAMAGE,SET_DAMAGE,PHASE,TIMER,HOMING,SHOT,ARMOR
#define PLAYER POWN,TEAM,USE,READY,UNLOCKED,SPECIAL,GET_ATTACK,STEPS,COUNT,CONSUME
int main(void){
    Fixture f;unsigned n=0;
    init(&f);f.keep=true;assert(run(&f,false,false)&&!f.stores&&!f.damage_resets&&!f.homing_writes);EXPECT(&f,COWN,KEEP);n++;
    init(&f);assert(run(&f,false,false)&&f.stores==1&&f.damage_resets==1&&f.phase_writes==1&&f.last_phase==0&&f.timer_writes==1&&f.homing_writes==6&&f.replication_writes==2&&f.armor_writes==1);EXPECT(&f,BASE);n++;
    init(&f);assert(run(&f,false,true)&&!f.stores&&f.damage_resets==1);EXPECT(&f,COWN,KEEP,GET_DAMAGE,RESET_DAMAGE,SET_DAMAGE,PHASE,TIMER,HOMING,SHOT,ARMOR);n++;
    init(&f);f.damage_null=true;assert(run(&f,false,false)&&!f.damage_resets&&f.timer_writes==1);EXPECT(&f,COWN,KEEP,SET_ATTACK,GET_DAMAGE,SET_DAMAGE,PHASE,TIMER,HOMING,SHOT,ARMOR);n++;
    init(&f);assert(marvel_original_character_clear_attack_homing(&f.ops,&f.call)&&f.homing_slot==2&&f.homing_writes==6&&f.replication_writes==2);EXPECT(&f,HOMING);n++;
    init(&f);assert(marvel_original_character_on_attack_recovery_start(&f.ops,&f.call)&&f.last_phase==3&&f.phase_writes==1);EXPECT(&f,ROWN,PHASE);n++;
    init(&f);assert(run(&f,true,false)&&f.team_writes==1&&f.consume_calls==1&&f.stores==1&&f.damage_resets==1);EXPECT(&f,PLAYER,BASE);n++;
    init(&f);f.keep=true;assert(run(&f,true,false)&&f.team_writes==1&&f.consume_calls==1&&!f.stores&&!f.homing_writes);EXPECT(&f,PLAYER,COWN,KEEP);n++;
    init(&f);f.use=false;assert(run(&f,true,false)&&!f.consume_calls);EXPECT(&f,POWN,TEAM,USE,BASE);n++;
    init(&f);f.ready=false;assert(run(&f,true,false)&&!f.consume_calls);EXPECT(&f,POWN,TEAM,USE,READY,BASE);n++;
    init(&f);f.unlocked=false;assert(run(&f,true,false)&&!f.consume_calls);EXPECT(&f,POWN,TEAM,USE,READY,UNLOCKED,BASE);n++;
    init(&f);f.special=true;assert(run(&f,true,false)&&!f.consume_calls);EXPECT(&f,POWN,TEAM,USE,READY,UNLOCKED,SPECIAL,BASE);n++;
    init(&f);f.attack_null=true;assert(run(&f,true,false)&&!f.consume_calls);EXPECT(&f,POWN,TEAM,USE,READY,UNLOCKED,SPECIAL,GET_ATTACK,BASE);n++;
    init(&f);f.step_count=2;assert(run(&f,true,false)&&!f.consume_calls);EXPECT(&f,POWN,TEAM,USE,READY,UNLOCKED,SPECIAL,GET_ATTACK,STEPS,COUNT,BASE);n++;
    init(&f);f.step_count=-1;assert(!run(&f,true,false)&&!f.consume_calls&&!f.phase_writes);EXPECT(&f,POWN,TEAM,USE,READY,UNLOCKED,SPECIAL,GET_ATTACK,STEPS,COUNT);n++;
    init(&f);assert(run(&f,true,true)&&f.consume_calls==1&&!f.stores);n++;
    const int full=sizeof((int[]){PLAYER,BASE})/sizeof(int);
    for(int k=1;k<=full;k++){init(&f);f.fail_at=k;assert(!run(&f,true,false)&&f.n==(unsigned)k);n++;}
    init(&f);f.ops.shared=NULL;f.keep=true;assert(run(&f,false,false));n++;
    init(&f);f.ops.shared=NULL;assert(!run(&f,false,false));n++;
    init(&f);f.ops.reset_damage_info=NULL;f.damage_null=true;assert(run(&f,false,false));n++;
    init(&f);f.ops.reset_damage_info=NULL;assert(!run(&f,false,false)&&!f.phase_writes);n++;
    init(&f);f.ops.consume_passive_ability=NULL;f.step_count=1;assert(run(&f,true,false)&&!f.consume_calls);n++;
    init(&f);f.ops.consume_passive_ability=NULL;assert(!run(&f,true,false)&&!f.phase_writes);n++;
    printf("PASS: %u exact original shared StopAttack/ClearHoming/RecoveryStart callback/order/negative fixture checks; no actor, damage, effects or packets\n",n);
}
