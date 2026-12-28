#include "marvel_original_character_attack_vertical_movement.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
static bool read_displacement(const MarvelOriginalCharacterStartAttackOps *s,
    const MarvelOriginalCharacterStartCall *c,MarvelOriginalCharacterStartRef *out)
{
    MarvelOriginalCharacterStartRef body=0;
    *out=0;
    return CALL(s,body_component,c,&body) && body && CALL(s,displacement,c,body,out) && *out;
}
static bool read_pair(const MarvelOriginalCharacterStartAttackOps *s,
    const MarvelOriginalCharacterStartCall *c,MarvelOriginalCharacterStartRef *target,MarvelOriginalCharacterStartRef *source)
{
    /* Original first reads setter receiver, then independently gets same
     * active displacement for source value; no cached prior property. */
    return read_displacement(s,c,target) && read_displacement(s,c,source) && *source==*target;
}
bool marvel_original_character_apply_attack_vertical_movement(const MarvelOriginalAttackVerticalMovementOps *o,
    const MarvelOriginalCharacterStartCall *c)
{
    if (!o || !c || !c->actor || !c->source_visit || !o->update || !o->update->shared ||
        !o->owns_vertical_movement_body || !o->owns_vertical_movement_body(o->ctx,c)) return false;
    const MarvelOriginalCharacterUpdateAttackOps *u=o->update;
    const MarvelOriginalCharacterStartAttackOps *s=u->shared;
    MarvelOriginalCharacterStartRef row=0,target,source,settings=0;
    MarvelOriginalCharacterStartVec3 v;
    float gravity,factor,z;
    if (!CALL(u,current_attack,c,&row)) return false;
    if (!row) return true;
    if (!CALL(s,owns_typed_melee_attack,c,row) || !read_pair(s,c,&target,&source) ||
        !CALL(s,speed,c,source,&v) || !CALL(o,vertical_speed_z,c,row,&z)) return false;
    /* Original ParisMath.WithZ(Vector3,Single) #12438 preserves X,Y. */
    v.z=z;
    if (!CALL(s,set_speed,c,target,v) || !read_pair(s,c,&target,&source) ||
        !CALL(o,acceleration,c,source,&v) || !CALL(o,game_settings,c,&settings) || !settings ||
        !CALL(o,gravity_acceleration,c,settings,&gravity) || !CALL(o,vertical_gravity_factor,c,row,&factor)) return false;
    v.z=gravity*factor;
    if (!CALL(o,set_acceleration,c,target,v) || !read_pair(s,c,&target,&source) ||
        !CALL(s,max_speed,c,source,&v) || !CALL(o,game_settings,c,&settings) || !settings ||
        !CALL(o,gravity_max_speed,c,settings,&gravity) || !CALL(o,vertical_gravity_factor,c,row,&factor)) return false;
    v.z=gravity*factor;
    return CALL(s,set_max_speed,c,target,v);
}
#undef CALL
