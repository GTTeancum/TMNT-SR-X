#include "marvel_original_attack_animation_info.h"
#define CALL(o,n,c,...) ((o)->n && (o)->n((o)->ctx,(c),__VA_ARGS__))
static bool qualified(const MarvelOriginalAttackAnimationInfoOps *o,const MarvelOriginalCharacterStartCall *c)
{return o && c && c->actor && c->source_visit;}
static bool id(const MarvelOriginalAttackAnimationInfoOps *o,const MarvelOriginalCharacterStartCall *c,
    MarvelOriginalCharacterStartRef group,MarvelOriginalAttackAnimationIDProperty p,MarvelOriginalCharacterStartRef *r)
{
    *r=0;
    return CALL(o,animation_id,c,group,p,r) && *r;
}
bool marvel_original_attack_animation_group_get_loop_duration(const MarvelOriginalAttackAnimationInfoOps *o,
    const MarvelOriginalCharacterStartCall *c,MarvelOriginalCharacterStartRef group,MarvelOriginalCharacterStartRef animator,
    MarvelOriginalAttackNullableFloat *out)
{
    if (!out) return false;
    *out=(MarvelOriginalAttackNullableFloat){0};
    if (!qualified(o,c) || !group || !CALL(o,owns_loop_duration_body,c,group,animator)) return false;
    int32_t setting,n,repeat;
    if (!CALL(o,loop_setting,c,group,&setting)) return false;
    if (setting!=1 && setting!=2) return true;
    float duration;
    if (setting==2) {
        if (!CALL(o,loop_duration,c,group,&duration)) return false;
        *out=(MarvelOriginalAttackNullableFloat){true,duration};
        return true;
    }
    MarvelOriginalCharacterStartRef a,source=0,data=0;
    /* #861 actual five separate AnimLoop getter occurrences as reached.
     * Save both original source refs, temporarily set actual Animator
     * (even null), resolve source integer ID, restore Source if nonnull
     * else SourceData if nonnull, then evaluate duration. */
    if (!id(o,c,group,MARVEL_ANIM_LOOP,&a) || !CALL(o,id_source,c,a,&source) ||
        !id(o,c,group,MARVEL_ANIM_LOOP,&a) || !CALL(o,id_source_data,c,a,&data) ||
        !id(o,c,group,MARVEL_ANIM_LOOP,&a) || !CALL(o,set_id_source,c,a,animator) ||
        !id(o,c,group,MARVEL_ANIM_LOOP,&a) || !CALL(o,get_anim_id,c,a,&n)) return false;
    if (source) {
        if (!id(o,c,group,MARVEL_ANIM_LOOP,&a) || !CALL(o,set_id_source,c,a,source)) return false;
    } else if (data) {
        if (!id(o,c,group,MARVEL_ANIM_LOOP,&a) || !CALL(o,set_id_source_data,c,a,data)) return false;
    }
    if (!animator || n<0) return true;
    if (!CALL(o,animation_duration,c,animator,n,&duration) || !CALL(o,loop_repeat_count,c,group,&repeat)) return false;
    *out=(MarvelOriginalAttackNullableFloat){true,duration*(float)repeat};
    return true;
}
static bool group(const MarvelOriginalAttackAnimationInfoOps *o,const MarvelOriginalCharacterStartCall *c,
    MarvelOriginalCharacterStartRef row,MarvelOriginalAttackAnimationGroupProperty p,MarvelOriginalCharacterStartRef *r)
{
    *r=0;
    return CALL(o,group,c,row,p,r) && *r;
}
static bool str(const MarvelOriginalAttackAnimationInfoOps *o,const MarvelOriginalCharacterStartCall *c,
    MarvelOriginalCharacterStartRef row,MarvelOriginalAttackAnimationGroupProperty g,MarvelOriginalAttackAnimationIDProperty p,MarvelOriginalCharacterStartRef *r)
{
    MarvelOriginalCharacterStartRef a,b;
    return group(o,c,row,g,&a) && id(o,c,a,p,&b) && CALL(o,id_string,c,b,r);
}
static bool empty(const MarvelOriginalAttackAnimationInfoOps *o,const MarvelOriginalCharacterStartCall *c,
    MarvelOriginalCharacterStartRef row,MarvelOriginalAttackAnimationGroupProperty g,MarvelOriginalAttackAnimationIDProperty p,bool *yes)
{
    MarvelOriginalCharacterStartRef name=0;
    return str(o,c,row,g,p,&name) && CALL(o->shared,string_is_null_or_empty,c,name,yes);
}
/* Each field independently runs the original Aerial/Alternate checks.
 * Moving bit is literally flags & 0 in source; that branch cannot run.
 * Alternate condition checks nonempty then fresh group/ID read. */
static bool choose(const MarvelOriginalAttackAnimationInfoOps *o,const MarvelOriginalCharacterStartCall *c,
    MarvelOriginalCharacterStartRef row,int32_t flags,MarvelOriginalAttackAnimationIDProperty p,MarvelOriginalAttackAnimationGroupProperty *out)
{
    MarvelOriginalAttackAnimationGroupProperty normal=MARVEL_ANIM_NORMAL,alt=MARVEL_ANIM_NORMAL2;
    bool yes;
    if (flags&1) {
        if (!empty(o,c,row,MARVEL_ANIM_AERIAL,p,&yes)) return false;
        if (!yes) {normal=MARVEL_ANIM_AERIAL;alt=MARVEL_ANIM_AERIAL2;}
    }
    *out=normal;
    if (flags&2) {
        if (!empty(o,c,row,alt,p,&yes)) return false;
        if (!yes) *out=alt;
    }
    return true;
}
static bool select_string(const MarvelOriginalAttackAnimationInfoOps *o,const MarvelOriginalCharacterStartCall *c,
    MarvelOriginalCharacterStartRef row,int32_t flags,MarvelOriginalAttackAnimationIDProperty p,MarvelOriginalCharacterStartRef *r)
{
    MarvelOriginalAttackAnimationGroupProperty g;
    return choose(o,c,row,flags,p,&g) && str(o,c,row,g,p,r);
}
bool marvel_original_character_get_attack_animation_info(const MarvelOriginalAttackAnimationInfoOps *o,
    const MarvelOriginalCharacterStartCall *c,MarvelOriginalCharacterStartRef animator,MarvelOriginalCharacterStartRef row,int32_t flags,
    MarvelOriginalAttackAnimationInfo *out)
{
    if (!out) return false;
    *out=(MarvelOriginalAttackAnimationInfo){0};
    if (!qualified(o,c) || !o->shared || !row || !CALL(o,owns_animation_info_body,c,animator,row,flags) ||
        !CALL(o->shared,owns_typed_melee_attack,c,row)) return false;
    MarvelOriginalAttackAnimationInfo info={0};
    MarvelOriginalAttackAnimationGroupProperty g;
    MarvelOriginalCharacterStartRef a;
    /* #5458: start, loop string, independently selected loop duration,
     * recovery. Never reuse a prior chosen group or probed ID string. */
    if (!select_string(o,c,row,flags,MARVEL_ANIM_START,&info.attack_anim) ||
        !select_string(o,c,row,flags,MARVEL_ANIM_LOOP,&info.attack_anim_loop) ||
        !choose(o,c,row,flags,MARVEL_ANIM_LOOP,&g) || !group(o,c,row,g,&a) ||
        !marvel_original_attack_animation_group_get_loop_duration(o,c,a,animator,&info.loop_duration) ||
        !select_string(o,c,row,flags,MARVEL_ANIM_RECOVERY,&info.attack_anim_recovery)) return false;
    *out=info;
    return true;
}
#undef CALL
