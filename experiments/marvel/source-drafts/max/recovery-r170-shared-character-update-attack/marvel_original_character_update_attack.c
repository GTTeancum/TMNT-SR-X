#include "marvel_original_character_update_attack.h"
#include <math.h>

#define CALL(o,name,c,...) ((o)->name && (o)->name((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,name,c) ((o)->name && (o)->name((o)->ctx,(c)))

static bool qualified(const MarvelOriginalCharacterUpdateAttackOps *o,const MarvelOriginalCharacterStartCall *c)
{return o && c && c->actor && c->source_visit;}
static bool flags(const MarvelOriginalCharacterUpdateAttackOps *o,const MarvelOriginalCharacterStartCall *c,int32_t *out)
{
    bool moving,air;
    int32_t counter;
    return o->shared && CALL0(o,owns_current_animation_flags_body,c) &&
        CALL(o->shared,started_in_movement,c,&moving) && CALL(o->shared,started_in_air,c,&air) &&
        CALL(o->shared,alternate_counter,c,&counter) &&
        ((*out=marvel_original_character_get_attack_animation_flags(moving,air,counter%2==0)),true);
}
bool marvel_original_character_get_current_attack_animation_flags(const MarvelOriginalCharacterUpdateAttackOps *o,
    const MarvelOriginalCharacterStartCall *c,int32_t *out)
{
    if (!out) return false;
    *out=0;
    return qualified(o,c) && flags(o,c,out);
}
/* Original nullable subtraction; an absent value is not present zero.
 * Actual second/third getter occurrences are retained independently. */
static MarvelOriginalAttackNullableFloat decay(MarvelOriginalAttackNullableFloat timer,float dt)
{
    if (timer.present) timer.value-=dt;
    else timer.value=0.f;
    return timer;
}
static bool expired(MarvelOriginalAttackNullableFloat timer)
{return timer.present && timer.value<=0.f;}
static bool read_displacement(const MarvelOriginalCharacterStartAttackOps *s,const MarvelOriginalCharacterStartCall *c,MarvelOriginalCharacterStartRef *out)
{
    MarvelOriginalCharacterStartRef body=0;
    *out=0;
    return CALL(s,body_component,c,&body) && body && CALL(s,displacement,c,body,out) && *out;
}
/* #5461 00b0..0123: actual setter receiver and second actual source
 * body/displacement getter for speed, then separate same for max-speed.
 * Source WithY(0) only. Do not clear retained target or homing speed. */
static bool expire_homing(const MarvelOriginalCharacterUpdateAttackOps *o,
    const MarvelOriginalCharacterStartCall *c,int32_t data_type)
{
    const MarvelOriginalCharacterStartAttackOps *s=o->shared;
    MarvelOriginalCharacterStartRef target,source,replication=0;
    MarvelOriginalCharacterStartVec3 v;
    if (!read_displacement(s,c,&target) || !read_displacement(s,c,&source) || source!=target ||
        !CALL(s,speed,c,source,&v)) return false;
    v.y=0.f;
    if (!CALL(s,set_speed,c,target,v) ||
        !read_displacement(s,c,&target) || !read_displacement(s,c,&source) || source!=target ||
        !CALL(s,max_speed,c,source,&v)) return false;
    v.y=0.f;
    return CALL(s,set_max_speed,c,target,v) && o->homing &&
        CALL(o->homing,set_homing_timer,c,data_type,((MarvelOriginalAttackNullableFloat){false,0.f})) &&
        CALL(s,replication,c,&replication) && replication &&
        CALL(s,set_replicate_homing_data,c,replication,data_type,false);
}
static bool update_homing(const MarvelOriginalCharacterUpdateAttackOps *o,
    const MarvelOriginalCharacterStartCall *c,float dt,int32_t data_type)
{
    MarvelOriginalAttackNullableFloat timer;
    if (!CALL(o,homing_timer,c,data_type,&timer)) return false;
    if (!timer.present) return true;
    if (!CALL(o,homing_timer,c,data_type,&timer) || !o->homing ||
        !CALL(o->homing,set_homing_timer,c,data_type,decay(timer,dt)) ||
        !CALL(o,homing_timer,c,data_type,&timer)) return false;
    return !expired(timer) || expire_homing(o,c,data_type);
}
static bool name_equals(const MarvelOriginalCharacterUpdateAttackOps *o,
    const MarvelOriginalCharacterStartCall *c,MarvelOriginalCharacterStartRef animator,MarvelOriginalCharacterStartRef name,bool *yes)
{
    MarvelOriginalCharacterStartRef current=0;
    return CALL(o,current_animation_name,c,animator,&current) && CALL(o,string_equals,c,current,name,3,yes);
}
/* #5461 0124..01ba. Return distinct genuine completed result; if not
 * completed, next source occurrence is loop-name/nullable timer below. */
static bool finished_animation(const MarvelOriginalCharacterUpdateAttackOps *o,
    const MarvelOriginalCharacterStartCall *c,MarvelOriginalCharacterStartRef row,MarvelOriginalCharacterStartRef animator,
    const MarvelOriginalAttackAnimationInfo *info,bool *done)
{
    bool yes;
    int32_t phase;
    *done=false;
    if (!animator || !CALL(o,animator_finished,c,animator,&yes)) return false;
    if (!yes) return true;
    if (!name_equals(o,c,animator,info->attack_anim,&yes)) return false;
    if (!yes) {
        if (!CALL(o,current_attack_phase,c,&phase)) return false;
        yes=phase==1;
    }
    if (yes) {
        if (!CALL(o->shared,string_is_null_or_empty,c,info->attack_anim_loop,&yes)) return false;
        if (yes) {
            *done=true;
            return true;
        }
        if (!CALL(o,current_attack_phase,c,&phase) ||
            (phase!=2 && !CALL0(o,on_attack_antic_end,c))) return false;
        return CALL(o->shared,play_attack_animation,c,row,info->attack_anim_loop);
    }
    if (!CALL(o,current_attack_phase,c,&phase)) return false;
    if (phase==3) {
        if (!name_equals(o,c,animator,info->attack_anim_loop,&yes)) return false;
        if (yes) {
            if (!CALL(o->shared,string_is_null_or_empty,c,info->attack_anim_recovery,&yes)) return false;
            if (yes) {
                *done=true;
                return true;
            }
        }
    }
    if (!name_equals(o,c,animator,info->attack_anim_recovery,&yes)) return false;
    *done=yes;
    return true;
}
/* #5461 01bb..027b; original current name/loop timer and frozen gates,
 * real second/third nullable timer getter occurrences and recovery. */
static bool update_loop(const MarvelOriginalCharacterUpdateAttackOps *o,
    const MarvelOriginalCharacterStartCall *c,MarvelOriginalCharacterStartRef row,MarvelOriginalCharacterStartRef animator,
    const MarvelOriginalAttackAnimationInfo *info,float dt,bool *done)
{
    bool yes;
    MarvelOriginalAttackNullableFloat timer;
    *done=false;
    if (!name_equals(o,c,animator,info->attack_anim_loop,&yes)) return false;
    if (!yes) return true;
    if (!CALL(o,attack_loop_timer,c,&timer)) return false;
    if (!timer.present) return true;
    if (!CALL(o,is_frozen,c,&yes)) return false;
    if (yes) return true;
    if (!CALL(o,attack_loop_timer,c,&timer) ||
        !CALL(o->shared,set_attack_loop_timer,c,decay(timer,dt)) ||
        !CALL(o,attack_loop_timer,c,&timer)) return false;
    if (!expired(timer)) return true;
    if (!CALL(o->shared,string_is_null_or_empty,c,info->attack_anim_recovery,&yes)) return false;
    if (yes) {
        *done=true;
        return true;
    }
    int32_t phase;
    return CALL(o,current_attack_phase,c,&phase) &&
        (phase==3 || CALL0(o,on_attack_recovery_start,c)) &&
        CALL(o->shared,play_attack_animation,c,row,info->attack_anim_recovery);
}
bool marvel_original_character_update_attack(const MarvelOriginalCharacterUpdateAttackOps *o,
    const MarvelOriginalCharacterStartCall *c,float dt,int32_t data_type,bool *finished)
{
    if (!finished) return false;
    *finished=false;
    if (!qualified(o,c) || !isfinite(dt) || dt<0.f ||
        !CALL(o,owns_update_attack_body,c,dt,data_type)) return false;
    MarvelOriginalCharacterStartRef row=0,again=0,animator=0;
    if (!CALL(o,current_attack,c,&row)) return false;
    if (!row) {
        *finished=true;
        return true; /* original immediate true */
    }
    if (!o->shared || !CALL(o,current_attack,c,&again) || again!=row ||
        !CALL(o->shared,attack_animator,c,again,&animator)) return false;
    int32_t f;
    MarvelOriginalAttackAnimationInfo info={0};
    if (!flags(o,c,&f) || !CALL(o->shared,attack_animation_info,c,animator,row,f,&info) ||
        !update_homing(o,c,dt,data_type)) return false;
    bool done;
    if (!finished_animation(o,c,row,animator,&info,&done)) return false;
    if (done) {
        *finished=true;
        return true;
    }
    if (!update_loop(o,c,row,animator,&info,dt,&done)) return false;
    *finished=done;
    return true;
}

#undef CALL
#undef CALL0
