/* Abstract source callback trace; no real roster, actor, input, network
 * message, audio or HUD. */
#include "marvel_original_switch_hero.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

enum Event{OWN=1,GRAB,CAST,RETAIN,Z,VISIBLE,PLAYER,WRITE_INDEX,PLAYER_SWAPPED,ACTIVE_SCENE,MAP,SEAT,BODY,OWN_BODY,
    AUDIO,CHARACTER,EXIT_SOUND,PLAY,MENU_SETTINGS,MENU_SOUND,ACTIVATE,SCENE,HUD,HUD_SWITCH,ROLE,NEW_EXTRA,SEND};
enum Ref{ACTOR=1,FIXED_HERO=2,PLAYER_INFO=3,CHAR_INFO=4,ENEMY=5,TARGET_PLAYER=6,SCENE_REF=7,MAP_REF=8,SEAT_REF=9,
    AUDIO_REF=10,EXIT_REF=11,MENU_REF=12,MENU_SOUND_REF=13,HUD_REF=14,EXTRA_REF=15};
typedef struct Fixture{
    MarvelOriginalPlayerEnergyCall call;MarvelOriginalPlayerEnergyOps audio_ops;
    MarvelOriginalHeroSwapOps swap;MarvelOriginalSwitchHeroOps ops;
    int events[64],fail_at,grab_reads,index_writes,swapped_writes,activations,plays,hud_switches,sends;
    unsigned n;
    int32_t index,team_help,last_index,last_help,role;
    MarvelOriginalEnergyRef grab[2],retained,activated_enemy;
    float z;
    bool visible,target_null,wrong_target,scene_null,hud_null,wrong_player,wrong_character,cast_fails;
} Fixture;
static bool hit(Fixture*f,const MarvelOriginalPlayerEnergyCall*c,int e){assert(c==&f->call&&f->n<sizeof(f->events)/sizeof(*f->events));f->events[f->n++]=e;return f->fail_at!=(int)f->n;}
#define E(e) Fixture*f=u;if(!hit(f,c,e))return false
#define REFGET(name,e,ref) static bool name(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(e);*out=ref;return true;}
static bool own(void*u,const MarvelOriginalPlayerEnergyCall*c){E(OWN);return c->actor==ACTOR&&c->fixed_hero==FIXED_HERO&&c->player_info==PLAYER_INFO&&c->source_visit==63;}
static bool grab(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef*out){E(GRAB);assert(f->grab_reads<2);*out=f->grab[f->grab_reads++];return true;}
static bool cast(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef inst,MarvelOriginalEnergyRef*out){E(CAST);if(f->cast_fails)return false;*out=inst;return true;}
REFGET(retained,RETAIN,f->retained)
static bool z(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef target,float*out){E(Z);assert(target==ENEMY);*out=f->z;return true;}
static bool visible(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef target,bool*out){E(VISIBLE);assert(target==ENEMY);*out=f->visible;return true;}
REFGET(player,PLAYER,f->wrong_player?99:PLAYER_INFO)
static bool write_index(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef p,int32_t i){E(WRITE_INDEX);assert(p==PLAYER_INFO);f->index_writes++;f->last_index=i;return true;}
static bool swapped(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef p,bool yes){E(PLAYER_SWAPPED);assert(p==PLAYER_INFO&&yes);f->swapped_writes++;return true;}
REFGET(active_scene,ACTIVE_SCENE,SCENE_REF)
static bool map(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef s,MarvelOriginalEnergyRef*out){E(MAP);assert(s==SCENE_REF);*out=MAP_REF;return true;}
static bool seat(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef m,MarvelOriginalEnergyRef p,MarvelOriginalEnergyRef*out){E(SEAT);assert(m==MAP_REF&&p==PLAYER_INFO);*out=SEAT_REF;return true;}
static bool body(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef s,int32_t i,MarvelOriginalEnergyRef*out){E(BODY);assert(s==SEAT_REF&&i==f->index);*out=f->target_null?0:TARGET_PLAYER;return true;}
static bool own_body(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef b,MarvelOriginalEnergyRef p,int32_t i){E(OWN_BODY);assert(b==TARGET_PLAYER&&p==PLAYER_INFO&&i==f->index);return !f->wrong_target;}
REFGET(audio,AUDIO,AUDIO_REF)
REFGET(character,CHARACTER,f->wrong_character?99:CHAR_INFO)
static bool exit_sound(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef ci,MarvelOriginalEnergyRef*out){E(EXIT_SOUND);assert(ci==CHAR_INFO);*out=EXIT_REF;return true;}
static bool play(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef a,MarvelOriginalEnergyRef snd,int slot){E(PLAY);assert(a==AUDIO_REF&&(snd==EXIT_REF||snd==MENU_SOUND_REF)&&slot==-1);f->plays++;return true;}
REFGET(menu,MENU_SETTINGS,MENU_REF)
static bool menu_sound(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef m,MarvelOriginalEnergyRef*out){E(MENU_SOUND);assert(m==MENU_REF);*out=MENU_SOUND_REF;return true;}
static bool activate(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef target,MarvelOriginalEnergyRef old,MarvelOriginalEnergyRef enemy,int32_t help){
    E(ACTIVATE);assert(target==TARGET_PLAYER&&old==ACTOR&&(enemy==0||enemy==ENEMY));f->activations++;f->activated_enemy=enemy;f->last_help=help;return true;
}
REFGET(scene,SCENE,f->scene_null?0:SCENE_REF)
static bool hud(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef s,MarvelOriginalEnergyRef*out){E(HUD);assert(s==SCENE_REF);*out=f->hud_null?0:HUD_REF;return true;}
static bool hud_switch(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef h,MarvelOriginalEnergyRef p){E(HUD_SWITCH);assert(h==HUD_REF&&p==PLAYER_INFO);f->hud_switches++;return true;}
static bool role(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t*out){E(ROLE);*out=f->role;return true;}
static bool extra(void*u,const MarvelOriginalPlayerEnergyCall*c,int32_t value,MarvelOriginalEnergyRef*out){E(NEW_EXTRA);assert(value==f->index);*out=EXTRA_REF;return true;}
static bool send(void*u,const MarvelOriginalPlayerEnergyCall*c,MarvelOriginalEnergyRef receiver,MarvelOriginalEnergyRef sender,int32_t code,MarvelOriginalEnergyRef x,bool a,bool b){
    E(SEND);assert(receiver==ACTOR&&sender==ACTOR&&code==77&&x==EXTRA_REF&&a&&b);f->sends++;return true;
}
#undef E
#undef REFGET
static void init(Fixture*f){
    *f=(Fixture){0};f->call=(MarvelOriginalPlayerEnergyCall){ACTOR,FIXED_HERO,PLAYER_INFO,CHAR_INFO,63};
    f->audio_ops=(MarvelOriginalPlayerEnergyOps){.ctx=f,.current_character=character,.audio_manager=audio,.play_sound=play};
    f->swap=(MarvelOriginalHeroSwapOps){.ctx=f,.energy=&f->audio_ops,.owns_call=own,.current_player_info=player,
        .active_scene=active_scene,.scene_players=map,.scene_player_list=seat,.scene_player_at=body,.current_scene=scene,.scene_main_hud=hud};
    f->ops=(MarvelOriginalSwitchHeroOps){f,&f->swap,grab,cast,retained,z,visible,write_index,swapped,own_body,exit_sound,menu,menu_sound,activate,hud_switch,role,extra,send};
    f->retained=ENEMY;f->z=0.f;f->visible=true;f->index=1;
}
static bool run(Fixture*f,bool sounds){return marvel_original_player_switch_hero(&f->ops,&f->call,f->index,sounds,f->team_help);}
static void expect(Fixture*f,const int*e,size_t n){assert(f->n==n&&!memcmp(f->events,e,n*sizeof(*e)));}
#define EXPECT(f,...) expect(f,(int[]){__VA_ARGS__},sizeof((int[]){__VA_ARGS__})/sizeof(int))
#define RETAINED OWN,GRAB,RETAIN,Z,VISIBLE
#define SET_AND_LOOKUP PLAYER,WRITE_INDEX,PLAYER,PLAYER_SWAPPED,ACTIVE_SCENE,MAP,PLAYER,SEAT,BODY
#define SOUNDS AUDIO,CHARACTER,EXIT_SOUND,PLAY,AUDIO,MENU_SETTINGS,MENU_SOUND,PLAY
#define TAIL SCENE,HUD,PLAYER,HUD_SWITCH,ROLE
int main(void){
    Fixture f;MarvelOriginalEnergyRef target;unsigned n=0;
    init(&f);assert(marvel_original_player_get_team_swap_target(&f.ops,&f.call,&target)&&target==ENEMY);EXPECT(&f,OWN,GRAB,RETAIN);n++;
    init(&f);f.grab[0]=f.grab[1]=ENEMY;assert(marvel_original_player_get_team_swap_target(&f.ops,&f.call,&target)&&target==ENEMY);EXPECT(&f,OWN,GRAB,GRAB,CAST);n++;
    init(&f);f.grab[0]=ENEMY;f.grab[1]=0;assert(marvel_original_player_get_team_swap_target(&f.ops,&f.call,&target)&&!target);EXPECT(&f,OWN,GRAB,GRAB,CAST);n++;
    init(&f);f.grab[0]=f.grab[1]=ENEMY;f.cast_fails=true;assert(!marvel_original_player_get_team_swap_target(&f.ops,&f.call,&target)&&!target);n++;
    init(&f);assert(marvel_original_player_validate_team_swap_target(&f.ops,&f.call,0,&target)&&!target);EXPECT(&f,OWN);n++;
    init(&f);f.z=-10.1f;assert(marvel_original_player_validate_team_swap_target(&f.ops,&f.call,ENEMY,&target)&&!target);EXPECT(&f,OWN,Z);n++;
    init(&f);f.z=-10.f;assert(marvel_original_player_validate_team_swap_target(&f.ops,&f.call,ENEMY,&target)&&target==ENEMY);EXPECT(&f,OWN,Z,VISIBLE);n++;
    init(&f);f.z=NAN;assert(marvel_original_player_validate_team_swap_target(&f.ops,&f.call,ENEMY,&target)&&target==ENEMY);EXPECT(&f,OWN,Z,VISIBLE);n++;
    init(&f);f.visible=false;assert(marvel_original_player_validate_team_swap_target(&f.ops,&f.call,ENEMY,&target)&&!target);EXPECT(&f,OWN,Z,VISIBLE);n++;
    init(&f);assert(run(&f,true)&&f.index_writes==1&&f.last_index==1&&f.swapped_writes==1&&f.activations==1&&f.activated_enemy==ENEMY&&f.last_help==0&&f.plays==2&&f.hud_switches==1&&!f.sends);
    EXPECT(&f,RETAINED,SET_AND_LOOKUP,OWN_BODY,SOUNDS,ACTIVATE,TAIL);n++;
    init(&f);f.team_help=7;assert(run(&f,false)&&f.last_help==7&&!f.plays&&f.activations==1);EXPECT(&f,RETAINED,SET_AND_LOOKUP,OWN_BODY,ACTIVATE,TAIL);n++;
    init(&f);f.retained=0;assert(run(&f,true)&&!f.activated_enemy);EXPECT(&f,OWN,GRAB,RETAIN,SET_AND_LOOKUP,OWN_BODY,SOUNDS,ACTIVATE,TAIL);n++;
    init(&f);f.z=-11.f;assert(run(&f,true)&&!f.activated_enemy);EXPECT(&f,OWN,GRAB,RETAIN,Z,SET_AND_LOOKUP,OWN_BODY,SOUNDS,ACTIVATE,TAIL);n++;
    init(&f);f.grab[0]=f.grab[1]=ENEMY;assert(run(&f,true)&&f.activated_enemy==ENEMY);EXPECT(&f,OWN,GRAB,GRAB,CAST,Z,VISIBLE,SET_AND_LOOKUP,OWN_BODY,SOUNDS,ACTIVATE,TAIL);n++;
    init(&f);f.target_null=true;assert(run(&f,true)&&f.index_writes==1&&f.swapped_writes==1&&!f.activations&&!f.plays&&f.hud_switches==1);EXPECT(&f,RETAINED,SET_AND_LOOKUP,TAIL);n++;
    init(&f);f.wrong_target=true;assert(!run(&f,true)&&f.index_writes==1&&f.swapped_writes==1&&!f.activations&&!f.plays&&!f.hud_switches);EXPECT(&f,RETAINED,SET_AND_LOOKUP,OWN_BODY);n++;
    init(&f);f.wrong_player=true;assert(!run(&f,true)&&!f.index_writes);EXPECT(&f,RETAINED,PLAYER);n++;
    init(&f);f.wrong_character=true;assert(!run(&f,true)&&f.index_writes==1&&!f.plays&&!f.activations);EXPECT(&f,RETAINED,SET_AND_LOOKUP,OWN_BODY,AUDIO,CHARACTER);n++;
    init(&f);f.scene_null=true;assert(run(&f,false)&&f.activations==1&&!f.hud_switches);EXPECT(&f,RETAINED,SET_AND_LOOKUP,OWN_BODY,ACTIVATE,SCENE,ROLE);n++;
    init(&f);f.hud_null=true;assert(run(&f,false)&&f.activations==1&&!f.hud_switches);EXPECT(&f,RETAINED,SET_AND_LOOKUP,OWN_BODY,ACTIVATE,SCENE,HUD,ROLE);n++;
    init(&f);f.role=4;assert(run(&f,true)&&f.sends==1);EXPECT(&f,RETAINED,SET_AND_LOOKUP,OWN_BODY,SOUNDS,ACTIVATE,TAIL,NEW_EXTRA,SEND);n++;
    init(&f);f.role=4;f.target_null=true;assert(run(&f,true)&&f.sends==1&&!f.activations);EXPECT(&f,RETAINED,SET_AND_LOOKUP,TAIL,NEW_EXTRA,SEND);n++;
    init(&f);f.role=4;f.ops.send_actor_message=NULL;assert(!run(&f,true)&&f.activations==1&&f.hud_switches==1&&!f.sends);n++;
    init(&f);f.ops.activate=NULL;assert(!run(&f,true)&&f.index_writes==1&&f.plays==2&&!f.activations&&!f.hud_switches);n++;
    init(&f);f.swap.energy=NULL;assert(run(&f,false)&&f.activations==1&&!f.plays);n++;
    init(&f);f.swap.energy=NULL;assert(!run(&f,true)&&!f.activations);n++;
    const int full=sizeof((int[]){RETAINED,SET_AND_LOOKUP,OWN_BODY,SOUNDS,ACTIVATE,TAIL,NEW_EXTRA,SEND})/sizeof(int);
    for(int k=1;k<=full;k++){
        init(&f);f.role=4;f.fail_at=k;assert(!run(&f,true)&&!f.sends&&f.n==(unsigned)k);n++;
    }
    printf("PASS: %u exact original SwitchHero/target/source call-order/negative fixture checks; no gameplay actor/roster/network\n",n);
}
