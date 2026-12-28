#include "marvel_original_character_reset_null_grab.h"
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool target(const MarvelOriginalCharacterNullGrabOps *o,const MarvelOriginalAnimatedObjectCall *a,MarvelOriginalAnimatorRef expected)
{
    MarvelOriginalAnimatorRef r=0;
    return CALL(o,grab_target,a,&r) && r==expected;
}
bool marvel_original_character_set_grab_target_null(const MarvelOriginalCharacterNullGrabOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    MarvelOriginalAnimatorRef old=0,instigator=0,again=0,player=0,info=0;
    bool local;
    if (!o || !a || !a->object || !a->source_visit || !CALL(o,owns_null_set_grab_target,a) ||
        !CALL(o,grab_target,a,&old)) return false;
    /* Original first if target nonnull, reads it again before comparing
     * null input. Result is true for null, but the getter is not skipped. */
    if (old && !target(o,a,old)) return false;
    if (!CALL(o,assert_existing_target,a,true) || !target(o,a,old)) return false;
    /* Supplied null skips second target-instigator assertion. Existing
     * target and its existing instigator only, no new target selected. */
    if (old) {
        if (!target(o,a,old) || !CALL(o,grab_instigator,a,old,&instigator)) return false;
        if (instigator) {
            if (!target(o,a,old) || !CALL(o,grab_instigator,a,old,&again) || again!=instigator ||
                !CALL(o,isinst_player,a,again,&player) || (player && player!=again)) return false;
            if (player) {
                if (!CALL(o,player_info,a,player,&info)) return false;
                if (info) {
                    if (!CALL(o,player_info,a,player,&again) || again!=info ||
                        !CALL(o,is_local_player,a,again,&local)) return false;
                    if (local && !CALL(o,set_force_network_sync,a,true)) return false;
                }
            }
            if (!target(o,a,old) || !CALL(o,set_grab_instigator,a,old,0)) return false;
        }
    }
    /* Original final getter and compare incoming null. Only nonnull
     * existing target reaches own backing-field clear. No nonnull branch. */
    return target(o,a,old) && (!old || CALL(o,set_grab_target_field,a,0));
}
bool marvel_original_character_reset_null_grab(const MarvelOriginalCharacterResetNullGrabOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    return o && a && a->object && a->source_visit && CALL(o,owns_method,a,5379) &&
        CALL(o,completed_reaction_reset,a) &&
        CALL(o,clear_nullable_thrown_impulse,a,MARVEL_RESET_THROWN_HORIZONTAL_IMPULSE) &&
        CALL(o,clear_nullable_thrown_impulse,a,MARVEL_RESET_THROWN_VERTICAL_IMPULSE) &&
        CALL(o,clear_nullable_thrown_impulse,a,MARVEL_RESET_THROWN_DEPTH_IMPULSE) &&
        CALL(o,clear_nullable_bounce_factor,a) &&
        CALL(o,store_ref,a,MARVEL_RESET_GRAB_INSTIGATOR,0) &&
        CALL(o,store_ref,a,MARVEL_RESET_LAST_GRAB_INSTIGATOR,0) &&
        CALL(o,store_ref,a,MARVEL_RESET_STAGGER_INSTIGATOR,0) &&
        marvel_original_character_set_grab_target_null(o->grab,a) &&
        CALL(o,store_ref,a,MARVEL_RESET_SYNCED_THROWN_REACTION_INSTIGATOR,0) &&
        CALL(o,store_ref,a,MARVEL_RESET_SYNCED_REACTION_TARGET,0) &&
        CALL(o,store_bool,a,MARVEL_RESET_IS_THROWN_BY_OPPONENT,false) &&
        CALL(o,store_bool,a,MARVEL_RESET_CAN_FRIENDLY_FIRE,false) &&
        CALL(o,store_ref,a,MARVEL_RESET_REACTION_DAMAGE,0) &&
        CALL(o,store_bool,a,MARVEL_RESET_CAN_BE_MOVED_BY_CLIENT_ATTACK,true) &&
        CALL(o,store_bool,a,MARVEL_RESET_WAS_STATE_INTERRUPTED,false) &&
        CALL(o,store_ref,a,MARVEL_RESET_SLOWED_FX,0) &&
        CALL(o,store_ref,a,MARVEL_RESET_COSMIC_HOLD_FX,0) &&
        CALL(o,store_ref,a,MARVEL_RESET_BURNING_FX,0);
}
#undef CALL
