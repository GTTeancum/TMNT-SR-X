#include "marvel_original_character_grab_predicates.h"
#define U MARVEL_GRAB_UNAVAILABLE
#define F MARVEL_GRAB_FALSE
#define T MARVEL_GRAB_TRUE
#define READ(field,...) do { if (!o->field || !o->field(c,__VA_ARGS__)) return U; } while(0)
static MarvelGrabResult active_grabbable(const MarvelGrabOps *o,void *c,MarvelArmorCharacter *a) {
    bool v;
    READ(virtual_active,a,&v); if (!v) return F;
    READ(can_be_grabbed,a,&v); return v?T:F;
}
static MarvelGrabResult not_ko_invulnerable(const MarvelGrabOps *o,void *c,MarvelArmorCharacter *a) {
    bool v;
    READ(virtual_in_ko,a,&v); if (v) return F;
    READ(is_invulnerable,a,&v); return v?F:T;
}
static MarvelGrabResult attack_guard(const MarvelGrabOps *o,const MarvelArmorOps *common,void *c,MarvelArmorCharacter *a,bool no_grab) {
    const MarvelArmorAttackStats *attack; bool v;
    if (!common || !common->current_attack || !common->current_attack(c,a,&attack)) return U;
    if (!attack) return T;
    if (!common->current_attack(c,a,&attack) || !attack) return U;
    READ(virtual_attack_invincible,attack,&v); if (v) return F;
    if (no_grab) {
        if (!common->current_attack(c,a,&attack) || !attack) return U;
        READ(virtual_attack_no_grab,attack,&v); if (v) return F;
    }
    return T;
}
static MarvelGrabResult character(const MarvelGrabOps *o,const MarvelArmorOps *common,void *c,MarvelArmorCharacter *a) {
    bool v; const MarvelGrabReference *instigator; MarvelGrabResult r;
    r=active_grabbable(o,c,a); if (r!=T) return r;
    READ(virtual_on_ground,a,&v);
    if (!v) READ(virtual_jumping,a,&v);
    if (!v) READ(virtual_in_hurt,a,&v);
    if (!v) READ(virtual_in_knockdown,a,&v);
    if (!v) READ(virtual_in_thrown,a,&v);
    if (!v) return F;
    r=not_ko_invulnerable(o,c,a); if (r!=T) return r;
    r=attack_guard(o,common,c,a,true); if (r!=T) return r;
    READ(grab_instigator,a,&instigator); return instigator?F:T;
}
static MarvelGrabResult hela(const MarvelGrabOps *o,const MarvelArmorOps *common,void *c,MarvelArmorCharacter *a) {
    bool v; MarvelGrabResult r=character(o,common,c,a);
    if (r!=T) return r;
    if (!common || !common->fsm_is_in_state || !common->fsm_is_in_state(c,a,35,&v)) return U;
    if (!v) return T;
    READ(hela_is_spinning,a,&v); return v?T:F;
}
static MarvelGrabResult klaw(const MarvelGrabOps *o,const MarvelArmorOps *common,void *c,MarvelArmorCharacter *a) {
    bool v; MarvelGrabResult r=character(o,common,c,a);
    if (r!=T) return r;
    READ(klaw_is_vulnerable,a,&v); return v?T:F;
}
static MarvelGrabResult taskmaster(const MarvelGrabOps *o,const MarvelArmorOps *common,void *c,MarvelArmorCharacter *a) {
    bool v; float timer;
    if (!common || !common->taskmaster_has_dropped_shield || !common->taskmaster_has_dropped_shield(c,a,&v)) return U;
    if (v) {
        if (!common->taskmaster_recover_shield_armor_timer || !common->taskmaster_recover_shield_armor_timer(c,a,&timer)) return U;
        if (timer<=0.0f) return F;
    }
    READ(taskmaster_is_shield_protected,a,&v);
    return v?character(o,common,c,a):T;
}
static MarvelGrabResult worm(const MarvelGrabOps *o,const MarvelArmorOps *common,void *c,MarvelArmorCharacter *a) {
    bool v; MarvelGrabResult r=active_grabbable(o,c,a);
    if (r!=T) return r;
    READ(worm_is_out_of_ground,a,&v); if (!v) return F;
    r=not_ko_invulnerable(o,c,a); if (r!=T) return r;
    return attack_guard(o,common,c,a,false);
}
static MarvelGrabResult player(const MarvelGrabOps *o,const MarvelArmorOps *common,void *c,MarvelArmorCharacter *a) {
    bool v; int32_t state; MarvelGrabFSM *fsm; MarvelGrabResult r=character(o,common,c,a);
    if (r!=T) return r;
    if (!common || !common->virtual_is_active_player || !common->virtual_is_active_player(c,a,&v)) return U;
    if (!v) return F;
    READ(player_fsm_field,a,&fsm);
    READ(virtual_special_attack_state,a,&state);
    if (!fsm) return U;
    READ(fsm_is_in_state,fsm,state,&v); if (v) return F;
    READ(grab_recovery,a,&v); if (v) return F;
    READ(is_dead,a,&v); return v?F:T;
}
MarvelGrabResult marvel_original_character_grab_predicate(const MarvelGrabOps *o,const MarvelArmorOps *common,void *c,MarvelArmorCharacter *a,MarvelGrabMethod m) {
    bool v;
    if (!o || !a || !o->qualify || !o->qualify(c,a,m)) return U;
    switch(m) {
    case MARVEL_GRAB_CHARACTER_BE_GRABBED:return character(o,common,c,a);
    case MARVEL_GRAB_CHARACTER_CAN_GRAB:READ(can_grab,a,&v);return v?T:F;
    case MARVEL_GRAB_HELA_BE_GRABBED:return hela(o,common,c,a);
    case MARVEL_GRAB_KLAW_BE_GRABBED:return klaw(o,common,c,a);
    case MARVEL_GRAB_TASKMASTER_BE_GRABBED:return taskmaster(o,common,c,a);
    case MARVEL_GRAB_WORM_BE_GRABBED:return worm(o,common,c,a);
    case MARVEL_GRAB_PLAYER_BE_GRABBED:return player(o,common,c,a);
    default:return U;
    }
}
