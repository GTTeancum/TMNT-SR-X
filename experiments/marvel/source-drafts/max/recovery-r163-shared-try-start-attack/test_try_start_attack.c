/* Abstract source owner fixture, linking the actual R161/R162 source code.
 * No product actor, input, AttackList row, state constructor or guest. */
#include "marvel_original_try_start_attack.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

enum Event { EOWN=1,AUTH,DROP,ROW_OWN,ROW_COST,HERO,ENERGY,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,SET_ENERGY,
    CFG,CUSTOM,HP,SETTINGS,SUPER,SET_HP,CHARACTER,AUDIO,SOUND,PLAYING,PLAYER,CTRL,MSG_SYS,EXTRA,ASSIGN,SEND,
    IDLE_OWN,SHOULD,STEP,SOWN,RESOLVE,LIST,COUNT,ITEM,HAMMER,SPECIAL,SET_STEP,FSM,CHANGE,MOVEMENT };
enum Ref { ACTOR=1,FIXED_HERO=2,PLAYER_INFO=3,CHAR_INFO=4,ROW=5,LIST_REF=6,
    STATUS_REF=7,CHEAT_REF=8,CFG_REF=9,SETTINGS_REF=10,MSG_SYS_REF=11,EXTRA_REF=12,FSM_REF=13,AUDIO_REF=14,SOUND_REF=15 };
typedef struct Fixture {
    MarvelOriginalPlayerEnergyCall call;
    MarvelOriginalPlayerEnergyOps energy;
    MarvelOriginalStandardAttackOps standard;
    MarvelOriginalTryStartAttackOps start;
    MarvelOriginalIdleAttackOps idle;
    int events[90],fail_at,auth_n,drop_n,changes,moves,step_writes,resource_writes;
    unsigned n;
    bool authority[2],dropping[2],requested,infinite,custom,empty_row,derived,unknown_method,wrong_row;
    int32_t energy_now,hp_now,cost,step,last_resource,last_step,last_state;
    float dt;bool select_idle;
} Fixture;
static bool event(Fixture*f,int e){assert(f->n<sizeof(f->events)/sizeof(*f->events));f->events[f->n++]=e;return f->fail_at!=(int)f->n;}
static bool here(Fixture*f,const MarvelOriginalPlayerEnergyCall*c,int e){assert(c==&f->call);return event(f,e);}
static bool selection_here(Fixture*f,const MarvelOriginalStandardAttackCall*c,int e){
    assert(c->actor==f->call.actor&&c->fixed_hero==f->call.fixed_hero&&c->character_info==f->call.character_info&&c->source_visit==f->call.source_visit);
    return event(f,e);
}
#define E(e) Fixture*f=u;if(!here(f,c,e))return false
#define S(e) Fixture*f=u;if(!selection_here(f,c,e))return false
static bool eown(void*u,const MarvelOriginalPlayerEnergyCall*c){E(EOWN);return true;}
static bool auth(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){E(AUTH);assert(f->auth_n<2);*out=f->authority[f->auth_n++];return true;}
static bool drop(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){E(DROP);assert(f->drop_n<2);*out=f->dropping[f->drop_n++];return true;}
static bool row_own(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalStandardAttackRef row){
    E(ROW_OWN);return row==ROW&&!f->wrong_row;
}
static bool row_cost(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalStandardAttackRef row,int32_t*out){
    E(ROW_COST);assert(row==ROW);*out=f->cost;return true;
}
static bool hero(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(HERO);*out=FIXED_HERO;return true;}
static bool energy(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef h,int32_t*out){E(ENERGY);assert(h==FIXED_HERO);*out=f->energy_now;return true;}
static bool factor(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef h,float*out){E(FACTOR);assert(h==FIXED_HERO);*out=1.0f;return true;}
static bool status_list(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(STATUS);*out=STATUS_REF;return true;}
static bool status(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int code,bool*out){E(HAS_STATUS);assert(r==STATUS_REF&&code==3);*out=f->infinite;return true;}
static bool cheat_mgr(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(CHEAT);*out=CHEAT_REF;return true;}
static bool cheat(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int code,bool*out){E(HAS_CHEAT);assert(r==CHEAT_REF&&code==36);*out=false;return true;}
static bool set_energy(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef h,int32_t value){E(SET_ENERGY);assert(h==FIXED_HERO);f->resource_writes++;f->last_resource=value;return true;}
static bool cfg(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(CFG);*out=CFG_REF;return true;}
static bool custom(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int code,bool*out){E(CUSTOM);assert(r==CFG_REF&&code==4);*out=f->custom;return true;}
static bool hp(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef h,int32_t*out){E(HP);assert(h==FIXED_HERO);*out=f->hp_now;return true;}
static bool settings(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(SETTINGS);*out=SETTINGS_REF;return true;}
static bool super(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int32_t*out){E(SUPER);assert(r==SETTINGS_REF);*out=8;return true;}
static bool set_hp(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef h,int32_t value){E(SET_HP);assert(h==FIXED_HERO);f->resource_writes++;f->last_resource=value;return true;}
static bool character(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(CHARACTER);*out=c->character_info;return true;}
static bool audio(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(AUDIO);*out=AUDIO_REF;return true;}
static bool sound(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,MarvelOriginalEnergyRef*out){E(SOUND);assert(r==CHAR_INFO);*out=SOUND_REF;return true;}
static bool playing(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef a,MarvelOriginalEnergyRef s,bool*out){E(PLAYING);assert(a==AUDIO_REF&&s==SOUND_REF);*out=true;return true;}
static bool player(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(PLAYER);*out=PLAYER_INFO;return true;}
static bool ctrl(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef p,MarvelOriginalEnergyRef*out){E(CTRL);assert(p==PLAYER_INFO);*out=0;return true;}
static bool msg_sys(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(MSG_SYS);*out=MSG_SYS_REF;return true;}
static bool extra(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(EXTRA);*out=EXTRA_REF;return true;}
static bool assign(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef x,MarvelOriginalEnergyRef p){E(ASSIGN);assert(x==EXTRA_REF&&p==PLAYER_INFO);return true;}
static bool send(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef sys,MarvelOriginalEnergyRef sender,int code,MarvelOriginalEnergyRef x,bool a,bool b){E(SEND);assert(sys==MSG_SYS_REF&&!sender&&code==40&&x==EXTRA_REF&&!a&&!b);return true;}
static bool idle_own(void*u,const MarvelOriginalPlayerEnergyCall*c,float dt,bool idle){E(IDLE_OWN);assert(dt==f->dt&&idle==f->select_idle);return true;}
static bool should(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){E(SHOULD);*out=f->requested;return true;}
static bool step(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t*out){E(STEP);*out=f->step;return true;}
static bool sown(void*u,const MarvelOriginalStandardAttackCall*c){S(SOWN);return true;}
static bool resolve(void*u,const MarvelOriginalStandardAttackCall*c,unsigned declared,unsigned*out){
    S(RESOLVE);assert(declared==MARVEL_SOURCE_METHOD_STANDARD_ATTACK_BASE);
    *out=f->unknown_method?1:f->derived?MARVEL_SOURCE_METHOD_STANDARD_ATTACK_HAMMER:declared;return true;
}
static bool hammer(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef*out){S(HAMMER);*out=0;return true;}
static bool special(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef*out){S(SPECIAL);*out=0;return true;}
static bool list(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackList kind,MarvelOriginalStandardAttackRef*out){
    S(LIST);assert(kind==(f->derived?MARVEL_ORIGINAL_HAMMER_COMBO:MARVEL_ORIGINAL_STANDARD_COMBO));*out=f->empty_row?0:LIST_REF;return true;
}
static bool count(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef r,int32_t*out){S(COUNT);assert(r==LIST_REF);*out=4;return true;}
static bool item(void*u,const MarvelOriginalStandardAttackCall*c,MarvelOriginalStandardAttackRef r,int32_t index,MarvelOriginalStandardAttackRef*out){S(ITEM);assert(r==LIST_REF&&index==f->step);*out=ROW;return true;}
static bool write_step(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t x){E(SET_STEP);f->step_writes++;f->last_step=x;return true;}
static bool fsm(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(FSM);*out=FSM_REF;return true;}
static bool change(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int32_t state){E(CHANGE);assert(r==FSM_REF);f->changes++;f->last_state=state;return true;}
static bool movement(void*u,const MarvelOriginalPlayerEnergyCall*c,float dt,bool idle){E(MOVEMENT);assert(dt==f->dt&&idle==f->select_idle);f->moves++;return true;}
#undef E
#undef S
static void init(Fixture*f){
    *f=(Fixture){0};
    f->call=(MarvelOriginalPlayerEnergyCall){ACTOR,FIXED_HERO,PLAYER_INFO,CHAR_INFO,19};
    f->energy=(MarvelOriginalPlayerEnergyOps){
        .ctx=f,.owns_call=eown,.authority=auth,.spawn_dropping_in=drop,.current_hero=hero,
        .hero_energy=energy,.hero_energy_factor=factor,.set_hero_energy=set_energy,
        .hero_hp=hp,.set_hero_hp=set_hp,.game_settings=settings,.old_school_super_cost=super,
        .custom_game_config=cfg,.custom_is_active=custom,.status_effect_list=status_list,
        .has_status_effect=status,.cheat_manager=cheat_mgr,.cheat_is_active=cheat,
        .current_character=character,.audio_manager=audio,.depleted_sound=sound,.sound_is_playing=playing,
        .current_player_info=player,.player_controller=ctrl,
        .message_system=msg_sys,.new_player_message_extra_info=extra,.set_message_player_info=assign,.send_message=send};
    f->standard=(MarvelOriginalStandardAttackOps){f,sown,resolve,hammer,special,list,count,item};
    f->start=(MarvelOriginalTryStartAttackOps){f,&f->energy,row_own,row_cost};
    f->idle=(MarvelOriginalIdleAttackOps){f,&f->standard,&f->start,idle_own,should,step,write_step,fsm,change,movement};
    f->authority[0]=f->authority[1]=true;f->requested=true;f->energy_now=50;f->hp_now=30;f->cost=17;f->step=2;f->dt=0.03125f;
}
static void expect(Fixture*f,const int*e,size_t n){assert(f->n==n&&!memcmp(f->events,e,n*sizeof(*e)));}
#define EXPECT(f,...) expect(f,(int[]){__VA_ARGS__},sizeof((int[]){__VA_ARGS__})/sizeof(int))
#define TRY_OK EOWN,AUTH,DROP,ROW_OWN,ROW_COST,EOWN,AUTH,DROP,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,HERO,HERO,ENERGY,HERO,FACTOR,SET_ENERGY
#define IDLE_PREFIX IDLE_OWN,SHOULD,STEP,SOWN,RESOLVE,LIST,LIST,COUNT,LIST,COUNT,LIST,ITEM
static bool run(Fixture*f,MarvelOriginalStandardAttackRef row,bool old,MarvelOriginalAttackStartResult*r){
    return marvel_original_player_try_start_attack(&f->start,&f->call,row,old,r);
}
static bool idle(Fixture*f,MarvelOriginalIdleAttackResult*r){
    return marvel_original_player_check_idle_attack(&f->idle,&f->call,f->dt,f->select_idle,r);
}
int main(void){
    Fixture f;MarvelOriginalAttackStartResult start;MarvelOriginalIdleAttackResult outcome;unsigned n=0;
    init(&f);f.authority[0]=false;assert(run(&f,ROW,false,&start)&&start.status==MARVEL_ORIGINAL_ATTACK_NO_AUTHORITY);EXPECT(&f,EOWN,AUTH);n++;
    init(&f);assert(run(&f,0,false,&start)&&start.status==MARVEL_ORIGINAL_ATTACK_NULL_ROW);EXPECT(&f,EOWN,AUTH);n++;
    init(&f);f.dropping[0]=true;assert(run(&f,ROW,false,&start)&&start.status==MARVEL_ORIGINAL_ATTACK_DROPPING_IN);EXPECT(&f,EOWN,AUTH,DROP);n++;
    init(&f);f.wrong_row=true;assert(!run(&f,ROW,false,&start)&&start.status==MARVEL_ORIGINAL_ATTACK_UNAVAILABLE);EXPECT(&f,EOWN,AUTH,DROP,ROW_OWN);n++;
    init(&f);assert(run(&f,ROW,false,&start)&&start.status==MARVEL_ORIGINAL_ATTACK_ACCEPTED&&start.energy==MARVEL_ORIGINAL_ENERGY_CONSUMED&&f.last_resource==33&&f.resource_writes==1);
    EXPECT(&f,TRY_OK);n++;
    init(&f);f.authority[1]=false;assert(run(&f,ROW,false,&start)&&start.status==MARVEL_ORIGINAL_ATTACK_ENERGY_REFUSED&&start.energy==MARVEL_ORIGINAL_ENERGY_NO_AUTHORITY);
    EXPECT(&f,EOWN,AUTH,DROP,ROW_OWN,ROW_COST,EOWN,AUTH);n++;
    init(&f);f.dropping[1]=true;assert(run(&f,ROW,false,&start)&&start.status==MARVEL_ORIGINAL_ATTACK_ENERGY_REFUSED&&start.energy==MARVEL_ORIGINAL_ENERGY_DROPPING_IN);
    EXPECT(&f,EOWN,AUTH,DROP,ROW_OWN,ROW_COST,EOWN,AUTH,DROP);n++;
    init(&f);f.infinite=true;assert(run(&f,ROW,false,&start)&&start.status==MARVEL_ORIGINAL_ATTACK_ACCEPTED&&start.energy==MARVEL_ORIGINAL_ENERGY_INFINITE&&!f.resource_writes);
    EXPECT(&f,EOWN,AUTH,DROP,ROW_OWN,ROW_COST,EOWN,AUTH,DROP,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS);n++;
    init(&f);f.custom=true;assert(run(&f,ROW,true,&start)&&start.status==MARVEL_ORIGINAL_ATTACK_ACCEPTED&&start.energy==MARVEL_ORIGINAL_ENERGY_HP_CONSUMED&&f.last_resource==22);
    EXPECT(&f,EOWN,AUTH,DROP,ROW_OWN,ROW_COST,EOWN,AUTH,DROP,CFG,CUSTOM,HERO,HP,SETTINGS,SUPER,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,CFG,CUSTOM,HERO,HERO,HP,SETTINGS,SUPER,SET_HP);n++;
    init(&f);f.energy_now=0;f.call.character_info=0;assert(run(&f,ROW,false,&start)&&start.status==MARVEL_ORIGINAL_ATTACK_ENERGY_REFUSED&&start.energy==MARVEL_ORIGINAL_ENERGY_INSUFFICIENT);
    EXPECT(&f,EOWN,AUTH,DROP,ROW_OWN,ROW_COST,EOWN,AUTH,DROP,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,CHARACTER,PLAYER,CTRL,MSG_SYS,EXTRA,PLAYER,ASSIGN,SEND);n++;
    init(&f);f.requested=false;assert(idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_NOT_REQUESTED&&!f.moves&&!f.changes);
    EXPECT(&f,IDLE_OWN,SHOULD);n++;
    init(&f);assert(idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_STARTED&&f.step_writes==1&&f.last_step==0&&f.last_state==11&&f.changes==1&&!f.moves&&f.resource_writes==1);
    EXPECT(&f,IDLE_PREFIX,TRY_OK,SET_STEP,FSM,CHANGE);n++;
    init(&f);f.derived=true;assert(idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_STARTED&&f.last_state==11);
    EXPECT(&f,IDLE_OWN,SHOULD,STEP,SOWN,RESOLVE,HAMMER,SPECIAL,LIST,LIST,COUNT,ITEM,TRY_OK,SET_STEP,FSM,CHANGE);n++;
    init(&f);f.authority[0]=false;f.select_idle=true;assert(idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_REFUSED_MOVEMENT&&f.moves==1&&!f.changes&&!f.step_writes);
    EXPECT(&f,IDLE_PREFIX,EOWN,AUTH,MOVEMENT);n++;
    init(&f);f.empty_row=true;assert(idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_REFUSED_MOVEMENT&&f.moves==1&&!f.changes);
    EXPECT(&f,IDLE_OWN,SHOULD,STEP,SOWN,RESOLVE,LIST,EOWN,AUTH,MOVEMENT);n++;
    init(&f);f.dropping[0]=true;assert(idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_REFUSED_MOVEMENT&&f.moves==1&&!f.changes);
    EXPECT(&f,IDLE_PREFIX,EOWN,AUTH,DROP,MOVEMENT);n++;
    init(&f);f.authority[1]=false;assert(idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_REFUSED_MOVEMENT&&f.moves==1&&!f.changes);
    EXPECT(&f,IDLE_PREFIX,EOWN,AUTH,DROP,ROW_OWN,ROW_COST,EOWN,AUTH,MOVEMENT);n++;
    init(&f);f.unknown_method=true;assert(!idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_UNAVAILABLE&&!f.moves&&!f.changes);
    EXPECT(&f,IDLE_OWN,SHOULD,STEP,SOWN,RESOLVE);n++;
    init(&f);f.wrong_row=true;assert(!idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_UNAVAILABLE&&!f.moves&&!f.changes);
    EXPECT(&f,IDLE_PREFIX,EOWN,AUTH,DROP,ROW_OWN);n++;
    init(&f);f.energy_now=0;f.select_idle=true;
    assert(idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_REFUSED_MOVEMENT&&f.moves==1&&!f.changes&&!f.resource_writes&&!f.step_writes);
    EXPECT(&f,IDLE_PREFIX,EOWN,AUTH,DROP,ROW_OWN,ROW_COST,EOWN,AUTH,DROP,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,CHARACTER,AUDIO,CHARACTER,SOUND,PLAYING,PLAYER,CTRL,MSG_SYS,EXTRA,PLAYER,ASSIGN,SEND,MOVEMENT);n++;
    /* Reject actual missing source feedback; never treat as genuine
     * insufficient refusal or activate fallback/state. */
    init(&f);f.energy_now=0;f.energy.audio_manager=NULL;
    assert(!idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_UNAVAILABLE&&!f.moves&&!f.changes);n++;
    /* Exhaustive reached callback errors on full successful path and
     * genuine rejected path. Mutations before late failures are not retried. */
    const int full=sizeof((int[]){IDLE_PREFIX,TRY_OK,SET_STEP,FSM,CHANGE})/sizeof(int);
    const int rejected=sizeof((int[]){IDLE_PREFIX,EOWN,AUTH,DROP,ROW_OWN,ROW_COST,EOWN,AUTH,MOVEMENT})/sizeof(int);
    for(int k=1;k<=full;k++){
        init(&f);f.fail_at=k;assert(!idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_UNAVAILABLE&&!f.moves&&!f.changes&&f.n==(unsigned)k);
        assert(f.resource_writes==(k>full-3?1:0));n++;
    }
    for(int k=1;k<=rejected;k++){
        init(&f);f.authority[1]=false;f.fail_at=k;assert(!idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_UNAVAILABLE&&!f.moves&&!f.changes&&!f.resource_writes&&f.n==(unsigned)k);n++;
    }
    init(&f);f.start.attack_energy_cost=NULL;assert(!idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_UNAVAILABLE&&!f.moves&&!f.changes);n++;
    init(&f);f.idle.change_state=NULL;assert(!idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_UNAVAILABLE&&f.step_writes==1&&f.resource_writes==1&&!f.changes&&!f.moves);n++;
    init(&f);f.idle.select_movement_state=NULL;f.authority[0]=false;assert(!idle(&f,&outcome)&&outcome==MARVEL_ORIGINAL_IDLE_ATTACK_UNAVAILABLE&&!f.moves&&!f.changes);n++;
    printf("PASS: %u shared TryStartAttack/CheckIdleInputs exact callback/order/negative fixture checks using actual R161/R162; no gameplay actor/input\n",n);
}
