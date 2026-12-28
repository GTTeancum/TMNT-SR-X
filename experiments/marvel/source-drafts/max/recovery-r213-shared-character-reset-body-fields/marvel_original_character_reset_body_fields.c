#include "marvel_original_character_reset_body_fields.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool displacement(const MarvelOriginalCharacterStartAttackOps *s,const MarvelOriginalCharacterStartCall *q,MarvelOriginalCharacterStartRef body,MarvelOriginalCharacterStartRef *retained)
{
    MarvelOriginalCharacterStartRef b=0,d=0;
    if (!CALL(s,body_component,q,&b) || b!=body || !CALL(s,displacement,q,b,&d) || !d || (*retained&&*retained!=d)) return false;
    *retained=d;return true;
}
bool marvel_original_character_reset_body_fields(const MarvelOriginalCharacterResetBodyOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    if (!o || !a || !a->object || !a->source_visit || !CALL(o,owns_method,a,5379) ||
        !CALL(o,completed_null_grab_reset,a) || !o->vertical || !o->vertical->update || !o->vertical->update->shared) return false;
    MarvelOriginalCharacterStartCall q={0};
    const MarvelOriginalCharacterStartAttackOps *s=o->vertical->update->shared;
    MarvelOriginalCharacterStartRef b=0,d=0;
    MarvelOriginalCharacterStartVec3 v;float gravity;
    if (!CALL(o,character_call,a,&q) || q.actor!=a->object || q.source_visit!=a->source_visit ||
        !CALL(s,body_component,&q,&b)) return false;
    /* Genuine null original BodyComponent branches straight to 0319.
     * Otherwise three separate body/displacement getter pairs. */
    if (!b) return true;
    return displacement(s,&q,b,&d) && CALL(o,vector3_zero,&q,&v) &&
        CALL(s,set_speed,&q,d,v) &&
        displacement(s,&q,b,&d) && CALL(o,gravity_acceleration_virtual,&q,&gravity) &&
        CALL(o,vector3_ctor,&q,0.f,0.f,gravity,&v) &&
        /* Actual set_Acceleration #17537 source callback includes its
         * mandatory original assertion diagnostic before field write. */
        CALL(o->vertical,set_acceleration,&q,d,v) &&
        displacement(s,&q,b,&d) && CALL(o,gravity_max_speed_virtual,&q,&gravity) &&
        CALL(o,vector3_ctor,&q,0.f,0.f,gravity,&v) && CALL(s,set_max_speed,&q,d,v);
}
#undef CALL
