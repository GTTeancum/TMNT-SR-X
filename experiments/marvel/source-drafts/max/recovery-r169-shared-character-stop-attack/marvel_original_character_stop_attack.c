#include "marvel_original_character_stop_attack.h"

#define CALL(o,name,c,...) ((o)->name && (o)->name((o)->ctx,(c),__VA_ARGS__))
#define CALL0(o,name,c) ((o)->name && (o)->name((o)->ctx,(c)))

static bool qualified(const MarvelOriginalCharacterStopAttackOps *o,const MarvelOriginalCharacterStartCall *c)
{return o && c && c->actor && c->source_visit;}
/* Original #5465 clears two source homing channels in order, re-reading
 * actual replication getter each time; no packet or new movement. */
bool marvel_original_character_clear_attack_homing(const MarvelOriginalCharacterStopAttackOps *o,
    const MarvelOriginalCharacterStartCall *c)
{
    if (!qualified(o,c) || !o->shared || !CALL0(o,owns_clear_homing_body,c)) return false;
    for (int32_t i=0;i<2;i++) {
        MarvelOriginalCharacterStartRef replication=0;
        if (!CALL(o,set_homing_timer,c,i,((MarvelOriginalAttackNullableFloat){false,0.f})) ||
            !CALL(o,set_homing_target,c,i,0) || !CALL(o,set_homing_speed_y,c,i,0.f) ||
            !CALL(o->shared,replication,c,&replication) || !replication ||
            !CALL(o->shared,set_replicate_homing_data,c,replication,i,false)) return false;
    }
    return true;
}
bool marvel_original_character_on_attack_recovery_start(const MarvelOriginalCharacterStopAttackOps *o,
    const MarvelOriginalCharacterStartCall *c)
{
    return qualified(o,c) && o->shared && CALL0(o,owns_recovery_start_body,c) &&
        CALL(o->shared,set_current_attack_phase,c,3);
}
bool marvel_original_character_stop_attack(const MarvelOriginalCharacterStopAttackOps *o,
    const MarvelOriginalCharacterStartCall *c,bool continuing)
{
    if (!qualified(o,c) || !CALL0(o,owns_character_stop_body,c)) return false;
    bool keep;
    if (!CALL(o,keep_attack_data_on_packet_read,c,&keep)) return false;
    if (keep) return true; /* original immediate source no-op */
    if (!o->shared) return false;
    if (!continuing && !CALL(o->shared,set_current_attack,c,0)) return false;
    MarvelOriginalCharacterStartRef damage=0;
    if (!CALL(o,current_attack_damage_info,c,&damage) ||
        (damage && !CALL(o,reset_damage_info,c,damage))) return false;
    return CALL(o->shared,set_current_attack_damage_info,c,0) &&
        CALL(o->shared,set_current_attack_phase,c,0) &&
        CALL(o->shared,set_attack_loop_timer,c,((MarvelOriginalAttackNullableFloat){false,0.f})) &&
        marvel_original_character_clear_attack_homing(o,c) &&
        CALL(o->shared,set_shot_index,c,0) &&
        CALL(o->shared,set_attack_armor_active,c,true);
}
bool marvel_original_player_stop_attack(const MarvelOriginalCharacterStopAttackOps *o,
    const MarvelOriginalCharacterStartCall *c,bool continuing)
{
    if (!qualified(o,c) || !CALL0(o,owns_player_stop_body,c) ||
        !CALL(o,set_current_team_swap_settings,c,0)) return false;
    bool use,ready,unlocked,special;
    if (!CALL(o,use_passive_on_first_melee_attack,c,&use)) return false;
    if (use) {
        if (!CALL(o,is_passive_ability_ready,c,&ready)) return false;
        if (ready) {
            if (!CALL(o,is_passive_unlocked,c,&unlocked)) return false;
            if (unlocked) {
                if (!CALL(o,is_in_special_attack,c,&special)) return false;
                if (!special) {
                    MarvelOriginalCharacterStartRef attack=0,steps=0;
                    int32_t count;
                    if (!CALL(o,current_attack,c,&attack)) return false;
                    /* Source null attack false; actual no projectile steps
                     * qualifies the original virtual ConsumePassiveAbility(false). */
                    if (attack) {
                        if (!CALL(o,projectile_attack_steps,c,attack,&steps) || !steps ||
                            !CALL(o,projectile_attack_step_count,c,steps,&count) || count<0) return false;
                        if (!count && !CALL(o,consume_passive_ability,c,false)) return false;
                    }
                }
            }
        }
    }
    return marvel_original_character_stop_attack(o,c,continuing);
}

#undef CALL
#undef CALL0
