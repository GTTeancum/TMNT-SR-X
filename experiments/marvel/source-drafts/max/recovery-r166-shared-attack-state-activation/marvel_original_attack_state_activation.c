#include "marvel_original_attack_state_activation.h"
#include <math.h>

#define CALL(o,name,c,...) ((o)->name && (o)->name((o)->ctx,(c),__VA_ARGS__))

static bool qualified(const MarvelOriginalAttackStateOps *o,const MarvelOriginalPlayerEnergyCall *c)
{
    return o && c && c->actor && c->fixed_hero && c->player_info && c->source_visit &&
        o->owns_player_method && o->owns_player_method(o->ctx,c);
}
/* #9703 actual GetDirection; FNA Vector2.Length positive AND X nonzero
 * before virtual setter. Preserve zero/vertical/unordered early skips. */
static bool check_direction(const MarvelOriginalAttackStateOps *o,const MarvelOriginalPlayerEnergyCall *c)
{
    MarvelOriginalAttackDirection d;
    float length;
    if (!CALL(o,direction,c,&d) || !CALL(o,direction_length,c,d,&length)) return false;
    if (!(length>0.f) || d.x==0.f) return true;
    return CALL(o,set_flipped,c,d.x<0.f);
}
bool marvel_original_player_check_change_direction(const MarvelOriginalAttackStateOps *o,
    const MarvelOriginalPlayerEnergyCall *c)
{
    return qualified(o,c) && check_direction(o,c);
}
/* #9728 actual original direction then two retained field writes. */
static bool setup_heavy(const MarvelOriginalAttackStateOps *o,const MarvelOriginalPlayerEnergyCall *c)
{
    MarvelOriginalAttackDirection d;
    return CALL(o,direction,c,&d) && CALL(o,set_initial_input_direction,c,d) &&
        CALL(o,set_waiting_release_direction,c,false);
}
bool marvel_original_player_setup_check_heavy_attack(const MarvelOriginalAttackStateOps *o,
    const MarvelOriginalPlayerEnergyCall *c)
{
    return qualified(o,c) && setup_heavy(o,c);
}
/* #9793 ctor. Actual direction read occurs before Nullable<bool> test,
 * even when its movement override is present. The actual StartAttack
 * virtual has its own original row guards and mechanics, not implemented
 * or simulated here. */
static bool base_ctor(const MarvelOriginalAttackStateOps *o,const MarvelOriginalPlayerEnergyCall *c,
    float dt,bool arg3,MarvelOriginalAttackNullableBool movement,bool arg5)
{
    if (!CALL(o,owns_base_attack_constructor,c,dt,arg3,movement,arg5)) return false;
    MarvelOriginalAttackDirection d;
    MarvelOriginalStandardAttackRef attack=0;
    if (!CALL(o,direction,c,&d)) return false;
    bool moving=movement.present?movement.value:(d.x!=0.f || d.y!=0.f);
    if (!CALL(o,current_attack,c,&attack) || !CALL(o,start_attack,c,attack,moving,false,true,true) ||
        !setup_heavy(o,c)) return false;
    MarvelOriginalEnergyRef info=0,again=0;
    bool swapped;
    if (!CALL(o,current_attack_damage_info,c,&info)) return false;
    if (info) {
        if (!CALL(o,current_attack_damage_info,c,&again) || again!=info ||
            !CALL(o,hero_swap_attacked,c,&swapped) || !CALL(o,set_was_hero_swap_attack,c,again,swapped)) return false;
    }
    /* Original independently reads actor _heroSwapAttacked again. */
    if (!CALL(o,hero_swap_attacked,c,&swapped)) return false;
    if (!swapped && !CALL(o,set_time_since_last_attack,c,0.f)) return false;

    /* GetDirection again, source Math.Sign(X), actual virtual flipped
     * getter used by HorizontalValue #9437. NaN Math.Sign would fault;
     * do not turn it into a sign or movement state. */
    if (!CALL(o,direction,c,&d) || isnan(d.x)) return false;
    int sign=(d.x>0.f)-(d.x<0.f);
    bool flipped;
    if (!CALL(o,read_flipped,c,&flipped)) return false;
    return CALL(o,set_attack_movement_state,c,sign==(flipped?-1:1)?1:4);
}
bool marvel_original_player_base_attack_constructor(const MarvelOriginalAttackStateOps *o,
    const MarvelOriginalPlayerEnergyCall *c,float dt,bool arg3,MarvelOriginalAttackNullableBool movement,bool arg5)
{
    return qualified(o,c) && isfinite(dt) && dt>=0.f && base_ctor(o,c,dt,arg3,movement,arg5);
}
static bool finisher_sound(const MarvelOriginalAttackStateOps *o,const MarvelOriginalPlayerEnergyCall *c)
{
    const MarvelOriginalPlayerEnergyOps *a=o->audio;
    MarvelOriginalEnergyRef manager=0,ci=0,sound=0;
    return a && CALL(a,audio_manager,c,&manager) && manager &&
        CALL(a,current_character,c,&ci) && ci && ci==c->character_info &&
        CALL(o,combo_finisher_sound,c,ci,&sound) && CALL(a,play_sound,c,manager,sound,-1);
}
bool marvel_original_player_state_attack(const MarvelOriginalAttackStateOps *o,
    const MarvelOriginalPlayerEnergyCall *c,int32_t phase,float dt)
{
    if (!qualified(o,c) || !isfinite(dt) || dt<0.f ||
        !CALL(o,owns_state_attack,c,phase,dt)) return false;
    /* #9794 constructor (phase0). Source rereads same current step and
     * invokes the true virtual Count after assigning CurrentAttack. */
    if (phase==0) {
        if (!check_direction(o,c)) return false;
        const MarvelOriginalStandardAttackCall selection={c->actor,c->fixed_hero,c->character_info,c->source_visit};
        int32_t step,count;
        MarvelOriginalStandardAttackRef row;
        if (!CALL(o,current_attack_step,c,&step) ||
            !marvel_original_player_get_standard_attack(o->standard,&selection,step,&row) ||
            !CALL(o,set_current_attack,c,row) ||
            !CALL(o,current_attack_step,c,&step) ||
            !marvel_original_player_get_standard_attack_count(o->standard,&selection,&count)) return false;
        if (step==count-1 && !finisher_sound(o,c)) return false;
        if (!CALL(o,set_local_timer,c,0.02f) || !CALL(o,set_was_state_interrupted,c,true)) return false;
        /* Exact original BaseStateAttack(phase,dt,true,null,true). */
        return base_ctor(o,c,dt,true,(MarvelOriginalAttackNullableBool){false,false},true);
    }
    if (phase==1) {
        bool changed;
        if (!CALL(o,check_power_attack,c,false,&changed)) return false;
        if (changed) return true;
    }
    /* Original remaining phases (including default) invoke the shared
     * base method with this same original tuple; provider is external. */
    return CALL(o,base_attack_nonconstructor,c,phase,dt,true,((MarvelOriginalAttackNullableBool){false,false}),true);
}

#undef CALL
