/* Source-only abstract callback/order fixture; no product actor, input,
 * game resource owner, audio, messages, or guest execution. */
#include "marvel_original_player_energy.h"
#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

enum Event { OWN=1,AUTH,DROP,HERO,ENERGY,FACTOR,SET_E,HP,SET_HP,SETTINGS,SUPER,
    CFG,CUSTOM,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,CHAR,AUDIO,SOUND,PLAYING,PLAY,
    PLAYER,CTRL,RUMBLE,MSG_SYSTEM,NEW_EXTRA,ASSIGN,SEND };
enum Ref { ACTOR=1,FIXED_HERO=2,PLAYER_INFO=3,CHAR_INFO=4,CONFIG=5,GAME_SETTINGS=6,
    STATUS_LIST=7,CHEAT_MANAGER=8,AUDIO_MANAGER=9,SOUND_VALUE=10,CONTROLLER=11,
    MESSAGE_SYSTEM=12,EXTRA=13 };
typedef struct Fixture {
    MarvelOriginalPlayerEnergyCall call;
    MarvelOriginalPlayerEnergyOps ops;
    int event[80];size_t n;
    int fail_at,hero_reads,wrong_hero_at,custom_reads,status_reads;
    int32_t energy,hp,super_cost,last_set;
    float factor;
    bool auth,drop,custom[2],status[2],cheat,playing,controller,wrong_player;
    int mutations;
} Fixture;
static bool hit(Fixture*f,int e,const MarvelOriginalPlayerEnergyCall*c){
    assert(c==&f->call&&f->n<sizeof(f->event)/sizeof(*f->event));
    f->event[f->n++]=e;
    return f->fail_at!=(int)f->n;
}
static bool own(void*u,const MarvelOriginalPlayerEnergyCall*c){
    Fixture*f=u;return hit(f,OWN,c)&&c->actor==ACTOR&&c->fixed_hero==FIXED_HERO&&c->player_info==PLAYER_INFO&&c->source_visit==17;
}
#define BEGIN(e) Fixture*f=u;if(!hit(f,e,c))return false
#define BGET(name,e,field) static bool name(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){BEGIN(e);*out=f->field;return true;}
#define REFGET(name,e,ref) static bool name(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){BEGIN(e);*out=ref;return true;}
#define HEROG(name,e,type,field) static bool name(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ref,type*out){BEGIN(e);assert(ref==FIXED_HERO);*out=f->field;return true;}
BGET(authority,AUTH,auth)
BGET(dropping,DROP,drop)
static bool get_hero(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){
    BEGIN(HERO);f->hero_reads++;*out=f->hero_reads==f->wrong_hero_at?99:FIXED_HERO;return true;
}
HEROG(get_energy,ENERGY,int32_t,energy)
HEROG(get_factor,FACTOR,float,factor)
HEROG(get_hp,HP,int32_t,hp)
static bool set_energy(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ref,int32_t value){
    BEGIN(SET_E);assert(ref==FIXED_HERO);f->last_set=value;f->mutations++;return true;
}
static bool set_hp(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ref,int32_t value){
    BEGIN(SET_HP);assert(ref==FIXED_HERO);f->last_set=value;f->mutations++;return true;
}
REFGET(settings,SETTINGS,GAME_SETTINGS)
static bool super(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ref,int32_t*out){
    BEGIN(SUPER);assert(ref==GAME_SETTINGS);*out=f->super_cost;return true;
}
REFGET(config,CFG,CONFIG)
static bool custom(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ref,int code,bool*out){
    BEGIN(CUSTOM);assert(ref==CONFIG&&code==4&&f->custom_reads<2);*out=f->custom[f->custom_reads++];return true;
}
REFGET(status,STATUS,STATUS_LIST)
static bool has_status(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ref,int code,bool*out){
    BEGIN(HAS_STATUS);assert(ref==STATUS_LIST&&code==3&&f->status_reads<2);*out=f->status[f->status_reads++];return true;
}
REFGET(cheat_manager,CHEAT,CHEAT_MANAGER)
static bool cheat(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ref,int code,bool*out){
    BEGIN(HAS_CHEAT);assert(ref==CHEAT_MANAGER&&code==36);*out=f->cheat;return true;
}
static bool get_char(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){
    BEGIN(CHAR);*out=c->character_info;return true;
}
REFGET(audio,AUDIO,AUDIO_MANAGER)
static bool sound(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ref,MarvelOriginalEnergyRef*out){
    BEGIN(SOUND);assert(ref==CHAR_INFO);*out=SOUND_VALUE;return true;
}
static bool playing(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef a,MarvelOriginalEnergyRef s,bool*out){
    BEGIN(PLAYING);assert(a==AUDIO_MANAGER&&s==SOUND_VALUE);*out=f->playing;return true;
}
static bool play(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef a,MarvelOriginalEnergyRef s,int slot){
    BEGIN(PLAY);assert(a==AUDIO_MANAGER&&s==SOUND_VALUE&&slot==-1);return true;
}
static bool get_player(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){
    BEGIN(PLAYER);*out=f->wrong_player?99:PLAYER_INFO;return true;
}
static bool ctrl(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef p,MarvelOriginalEnergyRef*out){
    BEGIN(CTRL);assert(p==PLAYER_INFO);*out=f->controller?CONTROLLER:0;return true;
}
static bool rumble(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ref,int mode,float duration){
    BEGIN(RUMBLE);assert(ref==CONTROLLER&&mode==0&&duration==0.3f);return true;
}
REFGET(msg_system,MSG_SYSTEM,MESSAGE_SYSTEM)
REFGET(new_extra,NEW_EXTRA,EXTRA)
static bool assign(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef extra,MarvelOriginalEnergyRef p){
    BEGIN(ASSIGN);assert(extra==EXTRA&&p==PLAYER_INFO);return true;
}
static bool send(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef system,MarvelOriginalEnergyRef sender,int code,MarvelOriginalEnergyRef extra,bool a,bool b){
    BEGIN(SEND);assert(system==MESSAGE_SYSTEM&&!sender&&code==40&&extra==EXTRA&&!a&&!b);return true;
}
#undef BEGIN
#undef BGET
#undef REFGET
#undef HEROG

static void init(Fixture*f){
    *f=(Fixture){0};
    f->call=(MarvelOriginalPlayerEnergyCall){ACTOR,FIXED_HERO,PLAYER_INFO,CHAR_INFO,17};
    f->ops=(MarvelOriginalPlayerEnergyOps){
        .ctx=f,.owns_call=own,.authority=authority,.spawn_dropping_in=dropping,
        .current_hero=get_hero,.hero_energy=get_energy,.hero_energy_factor=get_factor,
        .set_hero_energy=set_energy,.hero_hp=get_hp,.set_hero_hp=set_hp,
        .game_settings=settings,.old_school_super_cost=super,.custom_game_config=config,
        .custom_is_active=custom,.status_effect_list=status,.has_status_effect=has_status,
        .cheat_manager=cheat_manager,.cheat_is_active=cheat,.current_character=get_char,
        .audio_manager=audio,.depleted_sound=sound,.sound_is_playing=playing,.play_sound=play,
        .current_player_info=get_player,.player_controller=ctrl,.rumble=rumble,
        .message_system=msg_system,.new_player_message_extra_info=new_extra,
        .set_message_player_info=assign,.send_message=send};
    f->auth=true;f->controller=true;f->energy=100;f->factor=1.5f;f->hp=30;f->super_cost=8;
}
static void expect(const Fixture*f,const int*events,size_t n){
    assert(f->n==n&&!memcmp(f->event,events,n*sizeof(*events)));
}
#define EXPECT(f,...) expect(f,(const int[]){__VA_ARGS__},sizeof((int[]){__VA_ARGS__})/sizeof(int))
static bool run(Fixture*f,int32_t cost,bool old,MarvelOriginalPlayerEnergyResult*r){
    return marvel_original_player_try_consume_energy(&f->ops,&f->call,cost,old,r);
}
static bool required(Fixture*f,int32_t cost,bool old,bool*r){
    return marvel_original_player_has_energy_required(&f->ops,&f->call,cost,old,r);
}
int main(void){
    Fixture f;MarvelOriginalPlayerEnergyResult result;bool req;unsigned n=0;
    init(&f);f.auth=false;assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_NO_AUTHORITY&&!f.mutations);EXPECT(&f,OWN,AUTH);n++;
    init(&f);f.drop=true;assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_DROPPING_IN&&!f.mutations);EXPECT(&f,OWN,AUTH,DROP);n++;
    init(&f);assert(required(&f,30,false,&req)&&req);EXPECT(&f,OWN,HERO,ENERGY,HERO,FACTOR);n++;
    init(&f);f.energy=44;assert(required(&f,30,false,&req)&&!req);EXPECT(&f,OWN,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT);n++;
    init(&f);f.energy=44;f.status[0]=true;assert(required(&f,30,false,&req)&&req);EXPECT(&f,OWN,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS);n++;
    init(&f);assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_CONSUMED&&f.mutations==1&&f.last_set==55);
    EXPECT(&f,OWN,AUTH,DROP,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,HERO,HERO,ENERGY,HERO,FACTOR,SET_E);n++;
    init(&f);f.energy=45;assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_CONSUMED&&f.last_set==0&&f.mutations==1);n++;
    init(&f);f.energy=100;f.factor=1.5f;assert(run(&f,3,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_CONSUMED&&f.last_set==96);n++;
    init(&f);f.status[0]=true;assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_INFINITE&&!f.mutations);
    EXPECT(&f,OWN,AUTH,DROP,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS);n++;
    init(&f);f.energy=0;f.status[0]=true;f.status[1]=true;assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_INFINITE&&!f.mutations);
    EXPECT(&f,OWN,AUTH,DROP,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS,STATUS,HAS_STATUS);n++;
    init(&f);f.energy=0;f.cheat=true;assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_INFINITE&&!f.mutations);
    EXPECT(&f,OWN,AUTH,DROP,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT);n++;
    init(&f);f.energy=0;f.status[0]=true;assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_CONSUMED&&f.last_set==0&&f.mutations==1);
    EXPECT(&f,OWN,AUTH,DROP,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,HERO,HERO,ENERGY,HERO,FACTOR,SET_E);n++;
    init(&f);f.energy=0;assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_INSUFFICIENT&&!f.mutations);
    EXPECT(&f,OWN,AUTH,DROP,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,CHAR,AUDIO,CHAR,SOUND,PLAYING,AUDIO,CHAR,SOUND,PLAY,PLAYER,CTRL,RUMBLE,MSG_SYSTEM,NEW_EXTRA,PLAYER,ASSIGN,SEND);n++;
    init(&f);f.energy=0;f.playing=true;assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_INSUFFICIENT&&!f.mutations);
    EXPECT(&f,OWN,AUTH,DROP,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,CHAR,AUDIO,CHAR,SOUND,PLAYING,PLAYER,CTRL,RUMBLE,MSG_SYSTEM,NEW_EXTRA,PLAYER,ASSIGN,SEND);n++;
    init(&f);f.energy=0;f.call.character_info=0;f.controller=false;assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_INSUFFICIENT&&!f.mutations);
    EXPECT(&f,OWN,AUTH,DROP,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,CHAR,PLAYER,CTRL,MSG_SYSTEM,NEW_EXTRA,PLAYER,ASSIGN,SEND);n++;
    init(&f);f.custom[0]=f.custom[1]=true;assert(run(&f,30,true,&result)&&result==MARVEL_ORIGINAL_ENERGY_HP_CONSUMED&&f.mutations==1&&f.last_set==22);
    EXPECT(&f,OWN,AUTH,DROP,CFG,CUSTOM,HERO,HP,SETTINGS,SUPER,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,CFG,CUSTOM,HERO,HERO,HP,SETTINGS,SUPER,SET_HP);n++;
    init(&f);f.custom[0]=true;f.hp=f.super_cost;f.cheat=true;assert(required(&f,30,true,&req)&&!req);EXPECT(&f,OWN,CFG,CUSTOM,HERO,HP,SETTINGS,SUPER);n++;
    init(&f);f.custom[0]=true;f.hp=f.super_cost;f.call.character_info=0;f.controller=false;
    assert(run(&f,30,true,&result)&&result==MARVEL_ORIGINAL_ENERGY_INSUFFICIENT&&!f.mutations);
    EXPECT(&f,OWN,AUTH,DROP,CFG,CUSTOM,HERO,HP,SETTINGS,SUPER,CHAR,PLAYER,CTRL,MSG_SYSTEM,NEW_EXTRA,PLAYER,ASSIGN,SEND);n++;
    init(&f);assert(run(&f,30,true,&result)&&result==MARVEL_ORIGINAL_ENERGY_CONSUMED&&f.last_set==55);
    EXPECT(&f,OWN,AUTH,DROP,CFG,CUSTOM,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,CFG,CUSTOM,HERO,HERO,ENERGY,HERO,FACTOR,SET_E);n++;
    init(&f);f.custom[0]=true;assert(run(&f,30,true,&result)&&result==MARVEL_ORIGINAL_ENERGY_CONSUMED&&f.last_set==55);
    EXPECT(&f,OWN,AUTH,DROP,CFG,CUSTOM,HERO,HP,SETTINGS,SUPER,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,CFG,CUSTOM,HERO,HERO,ENERGY,HERO,FACTOR,SET_E);n++;
    init(&f);f.custom[1]=true;assert(run(&f,30,true,&result)&&result==MARVEL_ORIGINAL_ENERGY_HP_CONSUMED&&f.last_set==22);
    EXPECT(&f,OWN,AUTH,DROP,CFG,CUSTOM,HERO,ENERGY,HERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,CFG,CUSTOM,HERO,HERO,HP,SETTINGS,SUPER,SET_HP);n++;
    init(&f);f.custom[0]=true;f.status[0]=true;assert(run(&f,30,true,&result)&&result==MARVEL_ORIGINAL_ENERGY_INFINITE&&!f.mutations);
    EXPECT(&f,OWN,AUTH,DROP,CFG,CUSTOM,HERO,HP,SETTINGS,SUPER,STATUS,HAS_STATUS);n++;
    /* Every reached transport failure in ordinary mutation, rejection
     * feedback and old-school mutation is independently unavailable. */
    const int lengths[]={17,28,20};
    for(unsigned scenario=0;scenario<3;scenario++)for(int k=1;k<=lengths[scenario];k++){
        init(&f);if(scenario==1)f.energy=0;if(scenario==2)f.custom[0]=f.custom[1]=true;
        f.fail_at=k;assert(!run(&f,30,scenario==2,&result)&&result==MARVEL_ORIGINAL_ENERGY_UNAVAILABLE&&!f.mutations&&(int)f.n==k);n++;
    }
    for(int k=1;k<=5;k++){
        init(&f);f.wrong_hero_at=k;assert(!run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_UNAVAILABLE&&!f.mutations);n++;
    }
    init(&f);f.energy=0;f.wrong_player=true;assert(!run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_UNAVAILABLE&&!f.mutations);n++;
    init(&f);f.factor=NAN;assert(!run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_UNAVAILABLE&&!f.mutations);n++;
    init(&f);f.factor=INFINITY;assert(!required(&f,30,false,&req)&&!req);n++;
    init(&f);f.factor=1.0f;assert(!run(&f,INT32_MAX,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_UNAVAILABLE&&!f.mutations);n++;
    init(&f);f.factor=1.0f;assert(run(&f,INT32_MIN,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_CONSUMED&&f.last_set==0);n++;
    init(&f);f.ops.custom_game_config=NULL;assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_CONSUMED);n++;
    init(&f);f.ops.custom_game_config=NULL;assert(!run(&f,30,true,&result)&&result==MARVEL_ORIGINAL_ENERGY_UNAVAILABLE&&!f.mutations);n++;
    init(&f);f.custom[0]=f.custom[1]=true;f.ops.set_hero_hp=NULL;assert(!run(&f,30,true,&result)&&result==MARVEL_ORIGINAL_ENERGY_UNAVAILABLE&&!f.mutations);n++;
    init(&f);f.energy=0;f.ops.rumble=NULL;assert(!run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_UNAVAILABLE&&!f.mutations);n++;
    init(&f);f.energy=0;f.controller=false;f.ops.rumble=NULL;assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_INSUFFICIENT);n++;
    init(&f);f.energy=0;f.playing=true;f.ops.play_sound=NULL;assert(run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_INSUFFICIENT);n++;
    init(&f);f.energy=0;f.ops.play_sound=NULL;assert(!run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_UNAVAILABLE);n++;
    init(&f);f.call.actor=0;assert(!run(&f,30,false,&result)&&result==MARVEL_ORIGINAL_ENERGY_UNAVAILABLE&&!f.n);n++;
    printf("PASS: %u exact original Player energy callback/order/negative fixture checks; no gameplay actor, input or native run\n",n);
    return 0;
}
