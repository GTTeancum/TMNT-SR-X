#include "marvel_original_character_start_attack.h"
#include <limits.h>

#define CALL(o,name,c,...) ((o)->name && (o)->name((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,name,c) ((o)->name && (o)->name((o)->ctx,(c)))

static bool qualified(const MarvelOriginalCharacterStartAttackOps *o,const MarvelOriginalCharacterStartCall *c)
{return o && c && c->actor && c->source_visit;}
/* Original #5460 movement branch returns 0 on either path; air bit1,
 * alternate bit2. Preserve the source's odd unused movement bit. */
int32_t marvel_original_character_get_attack_animation_flags(bool in_movement,bool in_air,bool alternate)
{
    (void)in_movement;
    return (in_air?1:0)|(alternate?2:0);
}
static int32_t increment(int32_t old)
{
    uint32_t bits=(uint32_t)old+UINT32_C(1);
    return bits<=(uint32_t)INT32_MAX?(int32_t)bits:(int32_t)((int64_t)bits-INT64_C(4294967296));
}
static bool displacement(const MarvelOriginalCharacterStartAttackOps *o,const MarvelOriginalCharacterStartCall *c,MarvelOriginalCharacterStartRef *out)
{
    MarvelOriginalCharacterStartRef body=0;
    *out=0;
    return CALL(o,body_component,c,&body) && body && CALL(o,displacement,c,body,out) && *out;
}
/* Source Vector3 * Vector3.UnitZ componentwise, not a new solver. */
static MarvelOriginalCharacterStartVec3 unit_z(MarvelOriginalCharacterStartVec3 v)
{return (MarvelOriginalCharacterStartVec3){v.x*0.f,v.y*0.f,v.z*1.f};}
bool marvel_original_character_start_attack(const MarvelOriginalCharacterStartAttackOps *o,
    const MarvelOriginalCharacterStartCall *c,MarvelOriginalCharacterStartRef attack,bool in_movement,int32_t data_type,bool check_homing,int32_t phase)
{
    if (!qualified(o,c) || !CALL0(o,owns_character_body,c)) return false;
    if (!attack) return true; /* original #5454 0000..0003 */
    if (!CALL(o,owns_typed_melee_attack,c,attack)) return false;
    bool yes,keep=false;
    MarvelOriginalCharacterStartRef disp,animator=0,damage=0,replication=0,pushback=0;
    MarvelOriginalCharacterStartVec3 v;
    if (!CALL(o,keep_speed_during_antic,c,attack,&keep)) return false;
    if (!keep) {
        if (!CALL(o,keep_speed_from_combo,c,attack,&yes)) return false;
        if (yes && !CALL(o,current_attack_from_combo,c,&keep)) return false;
    }
    if (!keep) {
        if (!displacement(o,c,&disp) || !CALL(o,max_speed,c,disp,&v) ||
            !CALL(o,set_max_speed,c,disp,unit_z(v))) return false;
    }
    if (!CALL(o,hard_stop_on_start,c,attack,&yes)) return false;
    if (yes && (!displacement(o,c,&disp) || !CALL(o,speed,c,disp,&v) ||
        !CALL(o,set_speed,c,disp,unit_z(v)))) return false;
    if (!CALL(o,vertical_movement_antic,c,attack,&yes)) return false;
    if (yes && !CALL0(o,apply_attack_vertical_movement,c)) return false;

    int32_t counter;
    bool moving,air;
    if (!CALL(o,alternate_counter,c,&counter) || !CALL(o,set_alternate_counter,c,increment(counter)) ||
        !CALL(o,set_started_in_movement,c,in_movement) || !CALL(o,in_air,c,&air) ||
        !CALL(o,set_started_in_air,c,air) || !CALL(o,set_shot_index,c,0) ||
        !CALL(o,started_in_movement,c,&moving) || !CALL(o,started_in_air,c,&air) ||
        !CALL(o,alternate_counter,c,&counter)) return false;
    int32_t flags=marvel_original_character_get_attack_animation_flags(moving,air,counter%2==0);
    MarvelOriginalAttackAnimationInfo info={0};
    if (!CALL(o,attack_animator,c,attack,&animator) ||
        !CALL(o,attack_animation_info,c,animator,attack,flags,&info) ||
        !CALL(o,set_attack_loop_timer,c,info.loop_duration) ||
        !CALL(o,damage_authority,c,&yes)) return false;
    if (yes && (!CALL(o,generate_damage_info,c,attack,&damage) ||
        !CALL(o,set_current_attack_damage_info,c,damage))) return false;

    if (!CALL(o,authority,c,&yes)) return false;
    if (yes) {
        if (check_homing) {
            bool set;
            if (!CALL(o,setup_homing_target,c,attack,data_type,&set)) return false;
            if (set && (!CALL(o,replication,c,&replication) || !replication ||
                !CALL(o,set_replicate_homing_data,c,replication,data_type,true) ||
                !CALL(o,apply_homing_speed_y,c,data_type))) return false;
        }
        if (!CALL(o,pushback,c,&pushback) || !pushback || !CALL(o,reset_mirrored_pushback,c,pushback)) return false;
    }
    if (!CALL(o,set_current_attack_phase,c,phase) || !CALL(o,set_current_attack,c,attack) ||
        !CALL(o,set_attack_armor_active,c,true) ||
        !CALL(o,string_is_null_or_empty,c,info.attack_anim,&yes)) return false;
    if (!yes && phase==1) return CALL(o,play_attack_animation,c,attack,info.attack_anim);
    if (!CALL(o,string_is_null_or_empty,c,info.attack_anim_loop,&yes)) return false;
    return yes || CALL(o,play_attack_animation,c,attack,info.attack_anim_loop);
}
bool marvel_original_player_start_attack(const MarvelOriginalCharacterStartAttackOps *o,
    const MarvelOriginalCharacterStartCall *c,MarvelOriginalCharacterStartRef attack,bool in_movement,int32_t data_type,bool check_homing,int32_t phase)
{
    if (!qualified(o,c) || !CALL0(o,owns_player_body,c) ||
        !marvel_original_character_start_attack(o,c,attack,in_movement,data_type,check_homing,phase)) return false;
    /* Original #9748 tail is reached even for null attack after base no-op. */
    MarvelOriginalCharacterStartRef system=0,extra=0;
    return CALL(o,message_system,c,&system) && system &&
        CALL(o,new_player_start_attack_message,c,attack,&extra) && extra &&
        CALL(o,send_message,c,system,c->actor,38,extra,false,false);
}
#undef CALL
#undef CALL0
