/* Abstract callback trace linked to actual R162 standard selector.
 * No product actor, selected input, row construction, state mutation,
 * damage effect, native/guest or game execution. */
#include "marvel_original_attack_state_activation.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

enum Event{OWN=1,STATE_OWN,DIR,LENGTH,SET_FLIP,GET_FLIP,STEP,SOWN,RESOLVE,LIST,COUNT,ITEM,HAMMER,SPECIAL,
    SET_ATTACK,AUDIO,CHARACTER,SOUND,PLAY,TIMER,INTERRUPTED,BASE_OWN,GET_ATTACK,START,
    INITIAL,WAITING,INFO,SWAPPED,SET_SWAP,TIME,MOVE_STATE,POWER,BASE_NONCTOR};
enum Ref{ACTOR=1,HERO=2,PLAYER=3,CHAR_INFO=4,LIST_REF=5,ROW=6,INFO_REF=7,AUDIO_REF=8,SOUND_REF=9};
typedef struct Fixture{
    MarvelOriginalPlayerEnergyCall call;MarvelOriginalStandardAttackOps standard;MarvelOriginalPlayerEnergyOps audio;
    MarvelOriginalAttackStateOps ops;MarvelOriginalAttackDirection directions[4],initial;
    int events[90],fail_at,dirs,steps,info_reads,swaps,flip_writes,attack_writes,start_calls,move_writes,sound_calls,nonctor_calls;
    unsigned n;
    int32_t phase,step[2],count,move_state;
    float dt,last_timer;
    MarvelOriginalStandardAttackRef current,started;
    MarvelOriginalAttackNullableBool movement_arg;
    bool arg3,arg5,flipped,last_flip,has_info,wrong_info,hero_swap[2],derived,row_null,power_changed,last_moving;
} Fixture;
static bool event(Fixture*f,int e){assert(f->n<sizeof(f->events)/sizeof(*f->events));f->events[f->n++]=e;return f->fail_at!=(int)f->n;}
static bool e(Fixture*f,const MarvelOriginalPlayerEnergyCall*c,int k){assert(c==&f->call);return event(f,k);}
static bool s(Fixture*f,const MarvelOriginalStandardAttackCall*c,int k){
    assert(c->actor==f->call.actor&&c->fixed_hero==f->call.fixed_hero&&c->character_info==f->call.character_info&&c->source_visit==f->call.source_visit);
    return event(f,k);
}
#define E(k) Fixture*f=u;if(!e(f,c,k))return false
#define S(k) Fixture*f=u;if(!s(f,c,k))return false
static bool own(void*u,const MarvelOriginalPlayerEnergyCall*c){E(OWN);return c->actor==ACTOR&&c->fixed_hero==HERO&&c->player_info==PLAYER&&c->source_visit==42;}
static bool state_own(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t phase,float dt){E(STATE_OWN);return phase==f->phase&&dt==f->dt;}
static bool base_own(void*u,const MarvelOriginalPlayerEnergyCall*c,float dt,bool a,MarvelOriginalAttackNullableBool m,bool b){E(BASE_OWN);return dt==f->dt&&a==f->arg3&&m.present==f->movement_arg.present&&m.value==f->movement_arg.value&&b==f->arg5;}
static bool direction(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalAttackDirection*out){E(DIR);assert(f->dirs<4);*out=f->directions[f->dirs++];return true;}
static bool length(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalAttackDirection d,float*out){E(LENGTH);assert(f->dirs>0);*out=sqrtf(d.x*d.x+d.y*d.y);return true;}
static bool flip(void*u,const MarvelOriginalPlayerEnergyCall*c,bool value){E(SET_FLIP);f->flip_writes++;f->last_flip=f->flipped=value;return true;}
static bool get_flip(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){E(GET_FLIP);*out=f->flipped;return true;}
static bool step(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t*out){E(STEP);assert(f->steps<2);*out=f->step[f->steps++];return true;}
static bool sown(void*u,const MarvelOriginalStandardAttackCall*c){S(SOWN);return true;}
static bool resolve(void*u,const MarvelOriginalStandardAttackCall*c,unsigned declared,unsigned*out){S(RESOLVE);
    assert(declared==MARVEL_SOURCE_METHOD_STANDARD_ATTACK_BASE||declared==MARVEL_SOURCE_METHOD_STANDARD_COUNT_BASE);
    if(!f->derived)*out=declared;
    else *out=declared==MARVEL_SOURCE_METHOD_STANDARD_ATTACK_BASE?MARVEL_SOURCE_METHOD_STANDARD_ATTACK_HAMMER:MARVEL_SOURCE_METHOD_STANDARD_COUNT_HAMMER;
    return true;
}
static bool list(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackList kind,MarvelOriginalStandardAttackRef*out){S(LIST);assert(kind==(f->derived?MARVEL_ORIGINAL_HAMMER_COMBO:MARVEL_ORIGINAL_STANDARD_COMBO));*out=LIST_REF;return true;}
static bool count(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef r,int32_t*out){S(COUNT);assert(r==LIST_REF);*out=f->count;return true;}
static bool item(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef r,int32_t i,MarvelOriginalStandardAttackRef*out){S(ITEM);assert(r==LIST_REF&&i>=0&&i<f->count);*out=f->row_null?0:ROW;return true;}
static bool hammer(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef*out){S(HAMMER);*out=0;return true;}
static bool special(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef*out){S(SPECIAL);*out=0;return true;}
static bool set_attack(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalStandardAttackRef row){E(SET_ATTACK);assert(row==0||row==ROW);f->attack_writes++;f->current=row;return true;}
static bool get_attack(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalStandardAttackRef*out){E(GET_ATTACK);*out=f->current;return true;}
static bool audio(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(AUDIO);*out=AUDIO_REF;return true;}
static bool character(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(CHARACTER);*out=CHAR_INFO;return true;}
static bool sound(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,MarvelOriginalEnergyRef*out){E(SOUND);assert(r==CHAR_INFO);*out=SOUND_REF;return true;}
static bool play(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef a,MarvelOriginalEnergyRef sound_ref,int slot){E(PLAY);assert(a==AUDIO_REF&&sound_ref==SOUND_REF&&slot==-1);f->sound_calls++;return true;}
static bool timer(void*u,const MarvelOriginalPlayerEnergyCall*c,float value){E(TIMER);f->last_timer=value;return true;}
static bool interrupted(void*u,const MarvelOriginalPlayerEnergyCall*c,bool value){E(INTERRUPTED);assert(value);return true;}
static bool power(void*u,const MarvelOriginalPlayerEnergyCall*c,bool arg,bool*out){E(POWER);assert(!arg);*out=f->power_changed;return true;}
static bool start(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalStandardAttackRef row,bool movement,bool a,bool b,bool d){E(START);assert(!a&&b&&d);f->start_calls++;f->started=row;f->last_moving=movement;return true;}
static bool initial(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalAttackDirection d){E(INITIAL);f->initial=d;return true;}
static bool waiting(void*u,const MarvelOriginalPlayerEnergyCall*c,bool value){E(WAITING);assert(!value);return true;}
static bool info(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(INFO);f->info_reads++;*out=f->has_info?(f->wrong_info&&f->info_reads==2?99:INFO_REF):0;return true;}
static bool swapped(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){E(SWAPPED);assert(f->swaps<2);*out=f->hero_swap[f->swaps++];return true;}
static bool set_swap(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ref,bool value){E(SET_SWAP);assert(ref==INFO_REF&&value==f->hero_swap[0]);return true;}
static bool time(void*u,const MarvelOriginalPlayerEnergyCall*c,float value){E(TIME);assert(value==0.f);return true;}
static bool move(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t state){E(MOVE_STATE);f->move_writes++;f->move_state=state;return true;}
static bool base_nonctor(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t phase,float dt,bool a,MarvelOriginalAttackNullableBool m,bool b){E(BASE_NONCTOR);assert(phase==f->phase&&dt==f->dt&&a&&!m.present&&b);f->nonctor_calls++;return true;}
#undef E
#undef S
static void init(Fixture*f){
    *f=(Fixture){0};f->call=(MarvelOriginalPlayerEnergyCall){ACTOR,HERO,PLAYER,CHAR_INFO,42};
    f->standard=(MarvelOriginalStandardAttackOps){f,sown,resolve,hammer,special,list,count,item};
    f->audio=(MarvelOriginalPlayerEnergyOps){.ctx=f,.audio_manager=audio,.current_character=character,.play_sound=play};
    f->ops=(MarvelOriginalAttackStateOps){.ctx=f,.standard=&f->standard,.audio=&f->audio,.owns_player_method=own,.owns_state_attack=state_own,
        .owns_base_attack_constructor=base_own,.direction=direction,.direction_length=length,.set_flipped=flip,.read_flipped=get_flip,.current_attack_step=step,
        .set_current_attack=set_attack,.current_attack=get_attack,.combo_finisher_sound=sound,.set_local_timer=timer,.set_was_state_interrupted=interrupted,
        .check_power_attack=power,.start_attack=start,.set_initial_input_direction=initial,.set_waiting_release_direction=waiting,
        .current_attack_damage_info=info,.hero_swap_attacked=swapped,.set_was_hero_swap_attack=set_swap,
        .set_time_since_last_attack=time,.set_attack_movement_state=move,.base_attack_nonconstructor=base_nonctor};
    f->count=3;f->dt=0.03125f;f->arg3=f->arg5=true;f->has_info=true;f->current=ROW;
    f->directions[0]=(MarvelOriginalAttackDirection){-1,0};
    f->directions[1]=(MarvelOriginalAttackDirection){1,0};
    f->directions[2]=(MarvelOriginalAttackDirection){0,1};
    f->directions[3]=(MarvelOriginalAttackDirection){-1,0};
}
static bool run(Fixture*f){return marvel_original_player_state_attack(&f->ops,&f->call,f->phase,f->dt);}
static bool base(Fixture*f){return marvel_original_player_base_attack_constructor(&f->ops,&f->call,f->dt,f->arg3,f->movement_arg,f->arg5);}
static void expect(Fixture*f,const int*events,size_t n){assert(f->n==n&&!memcmp(f->events,events,n*sizeof(*events)));}
#define EXPECT(f,...) expect(f,(int[]){__VA_ARGS__},sizeof((int[]){__VA_ARGS__})/sizeof(int))
#define PREFIX OWN,STATE_OWN,DIR,LENGTH,SET_FLIP,STEP,SOWN,RESOLVE,LIST,LIST,COUNT,LIST,COUNT,LIST,ITEM,SET_ATTACK,STEP,SOWN,RESOLVE,LIST,LIST,COUNT
#define DERIVED_PREFIX OWN,STATE_OWN,DIR,LENGTH,SET_FLIP,STEP,SOWN,RESOLVE,HAMMER,SPECIAL,LIST,LIST,COUNT,ITEM,SET_ATTACK,STEP,SOWN,RESOLVE,HAMMER,SPECIAL,LIST,COUNT
#define BASE BASE_OWN,DIR,GET_ATTACK,START,DIR,INITIAL,WAITING,INFO,INFO,SWAPPED,SET_SWAP,SWAPPED,TIME,DIR,GET_FLIP,MOVE_STATE
int main(void){
    Fixture f;unsigned n=0;
    init(&f);assert(marvel_original_player_check_change_direction(&f.ops,&f.call)&&f.last_flip&&f.flip_writes==1);EXPECT(&f,OWN,DIR,LENGTH,SET_FLIP);n++;
    init(&f);f.directions[0]=(MarvelOriginalAttackDirection){1,1};assert(marvel_original_player_check_change_direction(&f.ops,&f.call)&&!f.last_flip&&f.flip_writes==1);EXPECT(&f,OWN,DIR,LENGTH,SET_FLIP);n++;
    init(&f);f.directions[0]=(MarvelOriginalAttackDirection){0,1};assert(marvel_original_player_check_change_direction(&f.ops,&f.call)&&!f.flip_writes);EXPECT(&f,OWN,DIR,LENGTH);n++;
    init(&f);f.directions[0]=(MarvelOriginalAttackDirection){0,0};assert(marvel_original_player_check_change_direction(&f.ops,&f.call)&&!f.flip_writes);EXPECT(&f,OWN,DIR,LENGTH);n++;
    init(&f);f.directions[0]=(MarvelOriginalAttackDirection){NAN,1};assert(marvel_original_player_check_change_direction(&f.ops,&f.call)&&!f.flip_writes);EXPECT(&f,OWN,DIR,LENGTH);n++;
    init(&f);assert(marvel_original_player_setup_check_heavy_attack(&f.ops,&f.call)&&f.initial.x==-1&&f.initial.y==0);EXPECT(&f,OWN,DIR,INITIAL,WAITING);n++;
    init(&f);assert(run(&f)&&f.attack_writes==1&&f.current==ROW&&f.started==ROW&&f.start_calls==1&&f.last_moving&&f.last_timer==0.02f&&f.move_state==1&&!f.sound_calls&&f.initial.y==1);
    EXPECT(&f,PREFIX,TIMER,INTERRUPTED,BASE);n++;
    init(&f);f.step[0]=f.step[1]=2;assert(run(&f)&&f.sound_calls==1&&f.move_state==1);EXPECT(&f,PREFIX,AUDIO,CHARACTER,SOUND,PLAY,TIMER,INTERRUPTED,BASE);n++;
    init(&f);f.derived=true;assert(run(&f)&&f.started==ROW&&f.move_state==1);EXPECT(&f,DERIVED_PREFIX,TIMER,INTERRUPTED,BASE);n++;
    init(&f);f.row_null=true;assert(run(&f)&&f.attack_writes==1&&!f.current&&!f.started&&f.start_calls==1);n++;
    init(&f);f.step[1]=2;assert(run(&f)&&f.sound_calls==1);EXPECT(&f,PREFIX,AUDIO,CHARACTER,SOUND,PLAY,TIMER,INTERRUPTED,BASE);n++;
    init(&f);f.has_info=false;assert(run(&f)&&f.info_reads==1&&f.swaps==1);
    EXPECT(&f,PREFIX,TIMER,INTERRUPTED,BASE_OWN,DIR,GET_ATTACK,START,DIR,INITIAL,WAITING,INFO,SWAPPED,TIME,DIR,GET_FLIP,MOVE_STATE);n++;
    init(&f);f.hero_swap[0]=f.hero_swap[1]=true;assert(run(&f)&&f.swaps==2);
    EXPECT(&f,PREFIX,TIMER,INTERRUPTED,BASE_OWN,DIR,GET_ATTACK,START,DIR,INITIAL,WAITING,INFO,INFO,SWAPPED,SET_SWAP,SWAPPED,DIR,GET_FLIP,MOVE_STATE);n++;
    init(&f);f.hero_swap[0]=true;assert(run(&f)&&f.swaps==2);EXPECT(&f,PREFIX,TIMER,INTERRUPTED,BASE);n++;
    init(&f);f.wrong_info=true;assert(!run(&f)&&!f.move_writes);n++;
    init(&f);f.directions[3]=(MarvelOriginalAttackDirection){1,0};assert(run(&f)&&f.move_state==4);n++;
    init(&f);f.directions[3]=(MarvelOriginalAttackDirection){0,0};assert(run(&f)&&f.move_state==4);n++;
    init(&f);f.directions[3]=(MarvelOriginalAttackDirection){NAN,0};assert(!run(&f)&&!f.move_writes);n++;
    init(&f);f.movement_arg=(MarvelOriginalAttackNullableBool){true,false};assert(base(&f)&&!f.last_moving&&f.dirs==3);EXPECT(&f,OWN,BASE);n++;
    init(&f);f.movement_arg=(MarvelOriginalAttackNullableBool){true,true};f.directions[0]=(MarvelOriginalAttackDirection){0,0};assert(base(&f)&&f.last_moving&&f.dirs==3);EXPECT(&f,OWN,BASE);n++;
    init(&f);f.movement_arg=(MarvelOriginalAttackNullableBool){false,false};f.directions[0]=(MarvelOriginalAttackDirection){0,0};assert(base(&f)&&!f.last_moving);n++;
    init(&f);f.phase=1;f.power_changed=true;assert(run(&f)&&!f.nonctor_calls);EXPECT(&f,OWN,STATE_OWN,POWER);n++;
    init(&f);f.phase=1;assert(run(&f)&&f.nonctor_calls==1);EXPECT(&f,OWN,STATE_OWN,POWER,BASE_NONCTOR);n++;
    for(int phase=2;phase<=5;phase++){init(&f);f.phase=phase;assert(run(&f)&&f.nonctor_calls==1);EXPECT(&f,OWN,STATE_OWN,BASE_NONCTOR);n++;}
    const int full=sizeof((int[]){PREFIX,AUDIO,CHARACTER,SOUND,PLAY,TIMER,INTERRUPTED,BASE})/sizeof(int);
    for(int k=1;k<=full;k++){
        init(&f);f.step[0]=f.step[1]=2;f.fail_at=k;
        assert(!run(&f)&&!f.move_writes&&f.n==(unsigned)k);n++;
    }
    init(&f);f.ops.audio=NULL;assert(run(&f));n++;
    init(&f);f.ops.audio=NULL;f.step[0]=f.step[1]=2;assert(!run(&f)&&!f.start_calls);n++;
    init(&f);f.ops.start_attack=NULL;assert(!run(&f)&&f.attack_writes==1&&!f.move_writes);n++;
    init(&f);f.phase=1;f.ops.base_attack_nonconstructor=NULL;assert(!run(&f)&&!f.nonctor_calls);n++;
    init(&f);f.phase=1;f.power_changed=true;f.ops.base_attack_nonconstructor=NULL;assert(run(&f)&&!f.nonctor_calls);n++;
    printf("PASS: %u original shared StateAttack/base constructor/direction/setup callback checks using actual R162; no product actor/input/state\n",n);
}
