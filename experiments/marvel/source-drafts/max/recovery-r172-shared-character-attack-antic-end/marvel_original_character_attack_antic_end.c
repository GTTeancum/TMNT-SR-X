#include "marvel_original_character_attack_antic_end.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))

bool marvel_original_impulse_is_empty(MarvelOriginalAttackImpulse v)
{
    return v.speed==0.f && v.deceleration==0.f;
}
static bool fresh_row(const MarvelOriginalCharacterUpdateAttackOps *u,
    const MarvelOriginalCharacterStartCall *c,MarvelOriginalCharacterStartRef *row)
{
    const MarvelOriginalCharacterStartAttackOps *s=u->shared;
    return CALL(u,current_attack,c,row) && *row && CALL(s,owns_typed_melee_attack,c,*row);
}
bool marvel_original_character_attack_antic_end(const MarvelOriginalAttackAnticEndOps *o,
    const MarvelOriginalCharacterStartCall *c)
{
    if (!o || !c || !c->actor || !c->source_visit || !o->update || !o->update->shared ||
        !o->owns_antic_end_body || !o->owns_antic_end_body(o->ctx,c)) return false;
    const MarvelOriginalCharacterUpdateAttackOps *u=o->update;
    const MarvelOriginalCharacterStartAttackOps *s=u->shared;
    MarvelOriginalCharacterStartRef row=0;
    if (!CALL(s,set_current_attack_phase,c,2) || !CALL(u,current_attack,c,&row)) return false;
    if (!row) return true;
    bool allowed;
    if (!CALL(o,is_on_ground,c,&allowed)) return false;
    if (!allowed && (!fresh_row(u,c,&row) || !CALL(o,bypass_ground_check,c,row,&allowed))) return false;
    if (allowed) {
        MarvelOriginalAttackImpulse impulse;
        if (!fresh_row(u,c,&row) || !CALL(o,horizontal_displacement,c,row,&impulse)) return false;
        if (!marvel_original_impulse_is_empty(impulse)) {
            bool stationary;
            if (!CALL(o,is_stationary,c,&stationary)) return false;
            allowed=true;
            if (stationary && (!fresh_row(u,c,&row) || !CALL(o,displacement_when_stationary,c,row,&allowed))) return false;
            if (allowed) {
                bool flipped;
                if (!fresh_row(u,c,&row) || !CALL(o,horizontal_displacement,c,row,&impulse) ||
                    !CALL(o,horizontal_flipped,c,&flipped)) return false;
                /* Actual #9437 returns -1/1, source UnitX * Single. */
                float h=flipped?-1.f:1.f;
                MarvelOriginalCharacterStartVec3 direction={1.f*h,0.f*h,0.f*h};
                if (!CALL(o,initialize_pushback,c,impulse,direction) || !CALL(o,apply_pushback,c,0)) return false;
            }
        }
    }
    return fresh_row(u,c,&row) && CALL(o,vertical_movement_delivery,c,row,&allowed) &&
        (!allowed || (s->apply_attack_vertical_movement && s->apply_attack_vertical_movement(s->ctx,c)));
}
#undef CALL
