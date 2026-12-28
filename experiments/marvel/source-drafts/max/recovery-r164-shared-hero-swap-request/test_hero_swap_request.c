/* Abstract callback-order fixture linking actual R161 and shared input
 * release code. Opaque tokens only, no product actor/input/roster. */
#include "marvel_original_hero_swap_request.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

struct MarvelSourceReleaseController { unsigned sentinel; };
struct MarvelSourceReleaseActionId { unsigned sentinel; };
struct MarvelSourceReleaseAction { unsigned sentinel; };
enum Event { OWN=1,PLAYER,LIMIT,INDEX,BUFFER,CLEAR,CTRL,TEAM_ACTION,SCENE,HUD,PAUSED,TYPE,ID_BODY,ACTION_REF,ACTION_BODY,RESET,TRIGGERED,PRESSED,
    CUTSCENE,JUST,HEROES,ROW,DISABLED,HCOUNT,CHAR_INDEX,MANAGER,CHARACTERS,CCOUNT,HP,ACTIVE_SCENE,PLAYERS,SEAT,BODY,OWN_BODY,ACTIVE,
    SETTINGS,SWAP_COST,EOWN,EAUTH,EDROP,EHERO,ENERGY,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,SET_ENERGY,
    AUDIO,CHARACTER,KO_SOUND,PLAY,DEPLETED,PLAYING,ECTRL,MSG_SYS,EXTRA,ASSIGN,SEND,SWITCH };
enum Ref { ACTOR=1,FIXED_HERO=2,PLAYER_INFO=3,CHAR_INFO=4,HERO_LIST=5,TARGET_HERO=6,CHAR_MANAGER=7,CHAR_LIST=8,
    ACTIVE_SCENE_REF=9,PLAYER_MAP=10,SEAT_LIST=11,TARGET_BODY=12,SCENE_REF=13,HUD_REF=14,SETTINGS_REF=15,
    STATUS_REF=16,CHEAT_REF=17,AUDIO_REF=18,KO_SOUND_REF=19,DEPLETED_REF=20,MSG_SYS_REF=21,EXTRA_REF=22 };
typedef struct Fixture {
    MarvelOriginalPlayerEnergyCall call;
    MarvelOriginalHeroSwapOps ops;
    MarvelSourceInputReleaseOps release_ops;
    MarvelOriginalPlayerEnergyOps energy_ops;
    struct MarvelSourceReleaseController controller;
    struct MarvelSourceReleaseActionId id;
    struct MarvelSourceReleaseAction action;
    int event[160],fail_at,ctrl_reads,null_ctrl_at,index_reads,limit_reads,hero_reads,wrong_hero_at,
        clears,resource_writes,switches,ko_plays,depleted_plays;
    unsigned n;
    int32_t limit[3],indices[3],count,target_index,hp,character_index,character_count,energy,cost,last_energy,last_switch;
    int32_t input_type;
    float buffered;
    bool paused,scene_absent,hud_absent,reset,triggered,action_absent,id_absent,pressed,
        cutscene,just_swapped,disabled,target_absent,target_active,wrong_target,infinite,auth,drop;
} Fixture;
static bool hit(Fixture*f,int e){assert(f->n<sizeof(f->event)/sizeof(*f->event));f->event[f->n++]=e;return f->fail_at!=(int)f->n;}
static bool h(Fixture*f,const MarvelOriginalPlayerEnergyCall*c,int e){assert(c==&f->call);return hit(f,e);}
#define E(e) Fixture*f=u;if(!h(f,c,e))return false
#define BREF(name,e,r) static bool name(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(e);*out=r;return true;}
#define BOOLREF(name,e,r,field) static bool name(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ref,bool*out){E(e);assert(ref==r);*out=f->field;return true;}
#define INTREF(name,e,r,field) static bool name(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ref,int32_t*out){E(e);assert(ref==r);*out=f->field;return true;}
static bool own(void*u,const MarvelOriginalPlayerEnergyCall*c){E(OWN);return true;}
BREF(player,PLAYER,PLAYER_INFO)
static bool limit(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int32_t*out){E(LIMIT);assert(r==PLAYER_INFO&&f->limit_reads<3);*out=f->limit[f->limit_reads++];return true;}
static bool index(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int32_t*out){E(INDEX);assert(r==PLAYER_INFO&&f->index_reads<3);*out=f->indices[f->index_reads++];return true;}
static bool buffer(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t i,float*out){E(BUFFER);assert(i==5);*out=f->buffered;return true;}
static bool clear(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t i){E(CLEAR);assert(i==5);f->buffered=0;f->clears++;return true;}
static bool controller(void*u,const MarvelOriginalPlayerEnergyCall*c,const MarvelSourceReleaseController**out){E(CTRL);f->ctrl_reads++;*out=f->ctrl_reads==f->null_ctrl_at?NULL:&f->controller;return true;}
static bool team(void*u,const MarvelOriginalPlayerEnergyCall*c,const MarvelSourceReleaseController*ctrl,const MarvelSourceReleaseActionId**out){E(TEAM_ACTION);assert(ctrl==&f->controller);*out=f->id_absent?NULL:&f->id;return true;}
BREF(scene,SCENE,f->scene_absent?0:SCENE_REF)
static bool main_hud(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,MarvelOriginalEnergyRef*out){E(HUD);assert(r==SCENE_REF);*out=f->hud_absent?0:HUD_REF;return true;}
BOOLREF(paused,PAUSED,HUD_REF,paused)
static bool type(void*u,const MarvelSourceReleaseController*c,int32_t*out){Fixture*f=u;assert(c==&f->controller);if(!hit(f,TYPE))return false;*out=f->input_type;return true;}
static bool id_body(void*u,const MarvelSourceReleaseActionId*i,MarvelSourceReleaseIdBody*out){Fixture*f=u;assert(i==&f->id);if(!hit(f,ID_BODY))return false;*out=MARVEL_SOURCE_RELEASE_ID_INPUT_ACTION;return true;}
static bool action_ref(void*u,const MarvelSourceReleaseActionId*i,const MarvelSourceReleaseAction**out){Fixture*f=u;assert(i==&f->id);if(!hit(f,ACTION_REF))return false;*out=f->action_absent?NULL:&f->action;return true;}
static bool action_body(void*u,const MarvelSourceReleaseAction*a,MarvelSourceReleaseActionBody*out){Fixture*f=u;assert(a==&f->action);if(!hit(f,ACTION_BODY))return false;*out=MARVEL_SOURCE_RELEASE_ACTION_BASE;return true;}
static bool reset(void*u,const MarvelSourceReleaseAction*a,bool*out){Fixture*f=u;assert(a==&f->action);if(!hit(f,RESET))return false;*out=f->reset;return true;}
static bool triggered(void*u,const MarvelSourceReleaseAction*a,int32_t type_value,int32_t combo,bool*out){Fixture*f=u;assert(a==&f->action&&type_value==f->input_type&&combo==-1);if(!hit(f,TRIGGERED))return false;*out=f->triggered;return true;}
static bool pressed(void*u,const MarvelSourceReleaseActionId*i,bool*out){Fixture*f=u;assert(i==&f->id);if(!hit(f,PRESSED))return false;*out=f->pressed;return true;}
BREF(cutscene,CUTSCENE,f->cutscene?99:0)
BOOLREF(just,JUST,PLAYER_INFO,just_swapped)
static bool heroes(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef p,MarvelOriginalEnergyRef*out){E(HEROES);assert(p==PLAYER_INFO);*out=HERO_LIST;return true;}
static bool row(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef l,int32_t i,MarvelOriginalEnergyRef*out){
    E(ROW);assert(l==HERO_LIST);if(i<0||i!=f->target_index)return false;
    f->hero_reads++;*out=f->hero_reads==f->wrong_hero_at?99:TARGET_HERO;return true;
}
BOOLREF(disabled,DISABLED,TARGET_HERO,disabled)
INTREF(hcount,HCOUNT,HERO_LIST,count)
INTREF(char_index,CHAR_INDEX,TARGET_HERO,character_index)
BREF(manager,MANAGER,CHAR_MANAGER)
static bool characters(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,MarvelOriginalEnergyRef*out){E(CHARACTERS);assert(r==CHAR_MANAGER);*out=CHAR_LIST;return true;}
INTREF(ccount,CCOUNT,CHAR_LIST,character_count)
INTREF(hp,HP,TARGET_HERO,hp)
BREF(active_scene,ACTIVE_SCENE,ACTIVE_SCENE_REF)
static bool players(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,MarvelOriginalEnergyRef*out){E(PLAYERS);assert(r==ACTIVE_SCENE_REF);*out=PLAYER_MAP;return true;}
static bool seat(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,MarvelOriginalEnergyRef p,MarvelOriginalEnergyRef*out){E(SEAT);assert(r==PLAYER_MAP&&p==PLAYER_INFO);*out=SEAT_LIST;return true;}
static bool body(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int32_t i,MarvelOriginalEnergyRef*out){E(BODY);assert(r==SEAT_LIST&&i==f->target_index);*out=f->target_absent?0:TARGET_BODY;return true;}
static bool own_body(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef b,MarvelOriginalEnergyRef hero,int32_t index_arg){E(OWN_BODY);assert(b==TARGET_BODY&&hero==TARGET_HERO&&index_arg==f->target_index);return !f->wrong_target;}
BOOLREF(active,ACTIVE,TARGET_BODY,target_active)
BREF(settings,SETTINGS,SETTINGS_REF)
INTREF(swap_cost,SWAP_COST,SETTINGS_REF,cost)
static bool eown(void*u,const MarvelOriginalPlayerEnergyCall*c){E(EOWN);return true;}
static bool eauth(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){E(EAUTH);*out=f->auth;return true;}
static bool edrop(void*u,const MarvelOriginalPlayerEnergyCall*c,bool*out){E(EDROP);*out=f->drop;return true;}
BREF(ehero,EHERO,FIXED_HERO)
INTREF(energy,ENERGY,FIXED_HERO,energy)
static bool factor(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef harg,float*out){E(FACTOR);assert(harg==FIXED_HERO);*out=1.0f;return true;}
BREF(status_ref,STATUS,STATUS_REF)
static bool status(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int code,bool*out){E(HAS_STATUS);assert(r==STATUS_REF&&code==3);*out=f->infinite;return true;}
BREF(cheat_ref,CHEAT,CHEAT_REF)
static bool cheat(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int code,bool*out){E(HAS_CHEAT);assert(r==CHEAT_REF&&code==36);*out=false;return true;}
static bool set_energy(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,int32_t value){E(SET_ENERGY);assert(r==FIXED_HERO);f->resource_writes++;f->last_energy=value;return true;}
BREF(audio,AUDIO,AUDIO_REF)
BREF(character,CHARACTER,CHAR_INFO)
static bool ko_sound(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,MarvelOriginalEnergyRef*out){E(KO_SOUND);assert(r==CHAR_INFO);*out=KO_SOUND_REF;return true;}
static bool depleted(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef r,MarvelOriginalEnergyRef*out){E(DEPLETED);assert(r==CHAR_INFO);*out=DEPLETED_REF;return true;}
static bool playing(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef a,MarvelOriginalEnergyRef s,bool*out){E(PLAYING);assert(a==AUDIO_REF&&s==DEPLETED_REF);*out=true;return true;}
static bool play(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef a,MarvelOriginalEnergyRef s,int slot){E(PLAY);assert(a==AUDIO_REF&&slot==-1);if(s==KO_SOUND_REF)f->ko_plays++;else if(s==DEPLETED_REF)f->depleted_plays++;else assert(false);return true;}
static bool ectrl(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef p,MarvelOriginalEnergyRef*out){E(ECTRL);assert(p==PLAYER_INFO);*out=0;return true;}
BREF(msgsys,MSG_SYS,MSG_SYS_REF)
BREF(extra,EXTRA,EXTRA_REF)
static bool assign(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef x,MarvelOriginalEnergyRef p){E(ASSIGN);assert(x==EXTRA_REF&&p==PLAYER_INFO);return true;}
static bool send(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef sys,MarvelOriginalEnergyRef sender,int code,MarvelOriginalEnergyRef x,bool a,bool b){E(SEND);assert(sys==MSG_SYS_REF&&!sender&&code==40&&x==EXTRA_REF&&!a&&!b);return true;}
static bool switch_hero(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t i,bool sounds,int32_t team_help){E(SWITCH);assert(sounds&&team_help==0);f->switches++;f->last_switch=i;return true;}
#undef E
#undef BREF
#undef BOOLREF
#undef INTREF
static void init(Fixture*f){
    *f=(Fixture){0};f->call=(MarvelOriginalPlayerEnergyCall){ACTOR,FIXED_HERO,PLAYER_INFO,CHAR_INFO,77};
    f->release_ops=(MarvelSourceInputReleaseOps){f,type,id_body,action_ref,action_body,reset,triggered,pressed};
    f->energy_ops=(MarvelOriginalPlayerEnergyOps){
        .ctx=f,.owns_call=eown,.authority=eauth,.spawn_dropping_in=edrop,.current_hero=ehero,
        .hero_energy=energy,.hero_energy_factor=factor,.set_hero_energy=set_energy,.game_settings=settings,
        .status_effect_list=status_ref,.has_status_effect=status,.cheat_manager=cheat_ref,.cheat_is_active=cheat,
        .current_character=character,.audio_manager=audio,.depleted_sound=depleted,.sound_is_playing=playing,.play_sound=play,
        .current_player_info=player,.player_controller=ectrl,.message_system=msgsys,.new_player_message_extra_info=extra,
        .set_message_player_info=assign,.send_message=send};
    f->ops=(MarvelOriginalHeroSwapOps){
        .ctx=f,.energy=&f->energy_ops,.release=&f->release_ops,.owns_call=own,
        .current_player_info=player,.hero_limit=limit,.current_hero_index=index,
        .read_back_buffer=buffer,.clear_back_buffer=clear,.current_controller=controller,.team_swap_action=team,
        .current_scene=scene,.scene_main_hud=main_hud,.hud_paused=paused,.current_cutscene=cutscene,
        .just_swapped=just,.heroes=heroes,.heroes_count=hcount,.hero_at=row,.hero_disabled=disabled,
        .hero_hp=hp,.hero_character_index=char_index,.character_manager=manager,.characters=characters,
        .characters_count=ccount,.active_scene=active_scene,.scene_players=players,.scene_player_list=seat,
        .scene_player_at=body,.owns_target_body=own_body,.body_active=active,
        .hero_swap_energy_cost=swap_cost,.hero_swap_partner_ko_sound=ko_sound,.switch_hero=switch_hero};
    f->limit[0]=f->limit[1]=f->limit[2]=2;f->count=2;f->target_index=1;f->hp=20;
    f->character_index=4;f->character_count=15;f->energy=40;f->cost=15;f->buffered=0.5f;f->auth=true;
}
static bool run(Fixture*f,MarvelOriginalHeroSwapResult*r){return marvel_original_player_check_hero_swap(&f->ops,&f->call,r);}
static bool ready(Fixture*f,int32_t i,bool*r){return marvel_original_player_hero_ready_for_team_swap_or_help(&f->ops,&f->call,i,r);}
static void expect(Fixture*f,const int*events,size_t n){assert(f->n==n&&!memcmp(f->event,events,n*sizeof(*events)));}
#define EXPECT(f,...) expect(f,(int[]){__VA_ARGS__},sizeof((int[]){__VA_ARGS__})/sizeof(int))
#define RELEASE_PREFIX OWN,PLAYER,LIMIT,BUFFER,CTRL,TEAM_ACTION,CTRL,SCENE,HUD,PAUSED,CTRL,TYPE,ID_BODY,ACTION_REF,ACTION_REF,ACTION_BODY,RESET,TRIGGERED
#define CLEAR_INDEX CLEAR,PLAYER,INDEX,PLAYER,LIMIT
#define READY CUTSCENE,PLAYER,JUST,PLAYER,HEROES,ROW,DISABLED,PLAYER,HEROES,HCOUNT,PLAYER,HEROES,ROW,CHAR_INDEX,CHAR_INDEX,MANAGER,CHARACTERS,CCOUNT,HP,ACTIVE_SCENE,PLAYERS,PLAYER,SEAT,BODY,OWN_BODY,ACTIVE
#define ENERGY_SUCCESS SETTINGS,SWAP_COST,EOWN,EAUTH,EDROP,EHERO,ENERGY,EHERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,EHERO,EHERO,ENERGY,EHERO,FACTOR,SET_ENERGY
#define SWITCH_TAIL PLAYER,INDEX,PLAYER,LIMIT,SWITCH
#define FAILURE_HEALTH PLAYER,HEROES,PLAYER,INDEX,PLAYER,LIMIT,ROW,CHAR_INDEX,CHAR_INDEX,MANAGER,CHARACTERS,CCOUNT,HP
int main(void){
    Fixture f;MarvelOriginalHeroSwapResult r;bool yes;unsigned n=0;
    init(&f);f.limit[0]=1;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_NOT_REQUESTED&&!f.clears);EXPECT(&f,OWN,PLAYER,LIMIT);n++;
    init(&f);f.buffered=0;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_NOT_REQUESTED&&!f.clears);EXPECT(&f,OWN,PLAYER,LIMIT,BUFFER);n++;
    init(&f);f.buffered=NAN;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_NOT_REQUESTED&&!f.clears);EXPECT(&f,OWN,PLAYER,LIMIT,BUFFER);n++;
    init(&f);f.triggered=true;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_NOT_REQUESTED&&!f.clears);EXPECT(&f,RELEASE_PREFIX);n++;
    init(&f);f.reset=true;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_NOT_REQUESTED&&!f.clears);
    EXPECT(&f,OWN,PLAYER,LIMIT,BUFFER,CTRL,TEAM_ACTION,CTRL,SCENE,HUD,PAUSED,CTRL,TYPE,ID_BODY,ACTION_REF,ACTION_REF,ACTION_BODY,RESET);n++;
    init(&f);f.action_absent=true;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_NOT_REQUESTED&&!f.clears);
    EXPECT(&f,OWN,PLAYER,LIMIT,BUFFER,CTRL,TEAM_ACTION,CTRL,SCENE,HUD,PAUSED,CTRL,TYPE,ID_BODY,ACTION_REF);n++;
    init(&f);f.paused=true;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_NOT_REQUESTED&&!f.clears);
    EXPECT(&f,OWN,PLAYER,LIMIT,BUFFER,CTRL,TEAM_ACTION,CTRL,SCENE,HUD,PAUSED);n++;
    init(&f);f.null_ctrl_at=2;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_NOT_REQUESTED&&!f.clears);
    EXPECT(&f,OWN,PLAYER,LIMIT,BUFFER,CTRL,TEAM_ACTION,CTRL);n++;
    init(&f);f.null_ctrl_at=1;assert(!run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_UNAVAILABLE&&!f.clears);n++;
    init(&f);f.id_absent=true;assert(!run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_UNAVAILABLE&&!f.clears);n++;
    init(&f);f.scene_absent=true;f.triggered=true;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_NOT_REQUESTED);
    EXPECT(&f,OWN,PLAYER,LIMIT,BUFFER,CTRL,TEAM_ACTION,CTRL,SCENE,CTRL,TYPE,ID_BODY,ACTION_REF,ACTION_REF,ACTION_BODY,RESET,TRIGGERED);n++;
    init(&f);f.input_type=13;f.pressed=true;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_NOT_REQUESTED&&!f.clears);
    EXPECT(&f,OWN,PLAYER,LIMIT,BUFFER,CTRL,TEAM_ACTION,CTRL,SCENE,HUD,PAUSED,CTRL,TYPE,ID_BODY,ACTION_REF,ACTION_REF,RESET,PRESSED);n++;
    init(&f);assert(ready(&f,1,&yes)&&yes);EXPECT(&f,OWN,READY);n++;
    init(&f);f.cutscene=true;assert(ready(&f,1,&yes)&&!yes);EXPECT(&f,OWN,CUTSCENE);n++;
    init(&f);f.just_swapped=true;assert(ready(&f,1,&yes)&&!yes);EXPECT(&f,OWN,CUTSCENE,PLAYER,JUST);n++;
    init(&f);f.disabled=true;assert(ready(&f,1,&yes)&&!yes);EXPECT(&f,OWN,CUTSCENE,PLAYER,JUST,PLAYER,HEROES,ROW,DISABLED);n++;
    init(&f);f.count=1;assert(ready(&f,1,&yes)&&!yes);EXPECT(&f,OWN,CUTSCENE,PLAYER,JUST,PLAYER,HEROES,ROW,DISABLED,PLAYER,HEROES,HCOUNT);n++;
    init(&f);f.character_index=-1;assert(ready(&f,1,&yes)&&!yes);EXPECT(&f,OWN,CUTSCENE,PLAYER,JUST,PLAYER,HEROES,ROW,DISABLED,PLAYER,HEROES,HCOUNT,PLAYER,HEROES,ROW,CHAR_INDEX);n++;
    init(&f);f.character_index=15;assert(ready(&f,1,&yes)&&!yes);EXPECT(&f,OWN,CUTSCENE,PLAYER,JUST,PLAYER,HEROES,ROW,DISABLED,PLAYER,HEROES,HCOUNT,PLAYER,HEROES,ROW,CHAR_INDEX,CHAR_INDEX,MANAGER,CHARACTERS,CCOUNT);n++;
    init(&f);f.hp=0;assert(ready(&f,1,&yes)&&!yes);n++;
    init(&f);f.target_absent=true;assert(ready(&f,1,&yes)&&!yes);n++;
    init(&f);f.target_active=true;assert(ready(&f,1,&yes)&&!yes);EXPECT(&f,OWN,READY);n++;
    init(&f);f.wrong_target=true;assert(!ready(&f,1,&yes)&&!yes);n++;
    init(&f);f.wrong_hero_at=2;assert(!ready(&f,1,&yes)&&!yes);n++;
    init(&f);assert(!ready(&f,-1,&yes)&&!yes);n++;
    init(&f);assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_SWITCHED&&r.energy==MARVEL_ORIGINAL_ENERGY_CONSUMED&&f.clears==1&&f.resource_writes==1&&f.last_energy==25&&f.switches==1&&f.last_switch==1);
    EXPECT(&f,RELEASE_PREFIX,CLEAR_INDEX,READY,ENERGY_SUCCESS,SWITCH_TAIL);n++;
    init(&f);f.indices[1]=1;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_SWITCHED&&f.last_switch==0);n++;
    init(&f);f.infinite=true;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_SWITCHED&&r.energy==MARVEL_ORIGINAL_ENERGY_INFINITE&&!f.resource_writes&&f.switches==1);n++;
    init(&f);f.cutscene=true;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_NOT_READY&&f.clears==1&&!f.resource_writes&&!f.switches&&!f.ko_plays);
    EXPECT(&f,RELEASE_PREFIX,CLEAR_INDEX,CUTSCENE,FAILURE_HEALTH);n++;
    init(&f);f.cutscene=true;f.hp=0;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_NOT_READY&&f.clears==1&&f.ko_plays==1&&!f.switches);
    EXPECT(&f,RELEASE_PREFIX,CLEAR_INDEX,CUTSCENE,FAILURE_HEALTH,AUDIO,CHARACTER,KO_SOUND,PLAY);n++;
    init(&f);f.cutscene=true;f.character_index=-1;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_NOT_READY&&f.clears==1&&!f.ko_plays);
    EXPECT(&f,RELEASE_PREFIX,CLEAR_INDEX,CUTSCENE,PLAYER,HEROES,PLAYER,INDEX,PLAYER,LIMIT,ROW,CHAR_INDEX);n++;
    init(&f);f.auth=false;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_ENERGY_REFUSED&&r.energy==MARVEL_ORIGINAL_ENERGY_NO_AUTHORITY&&f.clears==1&&!f.switches);
    EXPECT(&f,RELEASE_PREFIX,CLEAR_INDEX,READY,SETTINGS,SWAP_COST,EOWN,EAUTH,FAILURE_HEALTH);n++;
    init(&f);f.energy=0;assert(run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_ENERGY_REFUSED&&r.energy==MARVEL_ORIGINAL_ENERGY_INSUFFICIENT&&f.clears==1&&!f.switches&&!f.resource_writes);
    EXPECT(&f,RELEASE_PREFIX,CLEAR_INDEX,READY,SETTINGS,SWAP_COST,EOWN,EAUTH,EDROP,EHERO,ENERGY,EHERO,FACTOR,STATUS,HAS_STATUS,CHEAT,HAS_CHEAT,CHARACTER,AUDIO,CHARACTER,DEPLETED,PLAYING,PLAYER,ECTRL,MSG_SYS,EXTRA,PLAYER,ASSIGN,SEND,FAILURE_HEALTH);n++;
    /* Every reached callback failure on full success and KO feedback is
     * unavailable, not an alternate source branch. A prior actual clear
     * or energy write is not retried. */
    const int full=sizeof((int[]){RELEASE_PREFIX,CLEAR_INDEX,READY,ENERGY_SUCCESS,SWITCH_TAIL})/sizeof(int);
    const int refusal=sizeof((int[]){RELEASE_PREFIX,CLEAR_INDEX,CUTSCENE,FAILURE_HEALTH,AUDIO,CHARACTER,KO_SOUND,PLAY})/sizeof(int);
    for(int k=1;k<=full;k++){
        init(&f);f.fail_at=k;assert(!run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_UNAVAILABLE&&!f.switches&&f.n==(unsigned)k);
        assert(f.clears==(k>19?1:0));n++;
    }
    for(int k=1;k<=refusal;k++){
        init(&f);f.cutscene=true;f.hp=0;f.fail_at=k;
        assert(!run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_UNAVAILABLE&&!f.switches&&!f.ko_plays&&f.n==(unsigned)k);n++;
    }
    init(&f);f.ops.release=NULL;assert(!run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_UNAVAILABLE&&!f.clears);n++;
    init(&f);f.ops.clear_back_buffer=NULL;assert(!run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_UNAVAILABLE&&!f.clears);n++;
    init(&f);f.ops.switch_hero=NULL;assert(!run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_UNAVAILABLE&&f.clears==1&&f.resource_writes==1&&!f.switches);n++;
    init(&f);f.cutscene=true;f.hp=0;f.ops.hero_swap_partner_ko_sound=NULL;assert(!run(&f,&r)&&r.status==MARVEL_ORIGINAL_SWAP_UNAVAILABLE&&f.clears==1&&!f.switches);n++;
    printf("PASS: %u original shared HeroSwap/readiness/release/energy callback checks; no gameplay actor/input/roster\n",n);
}
