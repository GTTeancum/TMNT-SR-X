#include "marvel_original_standard_attack.h"

#define CALL(o,name,c,...) ((o)->name && (o)->name((o)->ctx,(c),__VA_ARGS__))

static bool qualified(const MarvelOriginalStandardAttackOps *o,const MarvelOriginalStandardAttackCall *c)
{
    return o && c && c->actor && c->fixed_hero && c->character_info && c->source_visit &&
        o->owns_call && o->owns_call(o->ctx,c);
}
static bool list(const MarvelOriginalStandardAttackOps *o,const MarvelOriginalStandardAttackCall *c,
    MarvelOriginalStandardAttackList kind,MarvelOriginalStandardAttackRef *out)
{
    *out=0;
    return CALL(o,read_list,c,kind,out);
}
static bool same_list(const MarvelOriginalStandardAttackOps *o,const MarvelOriginalStandardAttackCall *c,
    MarvelOriginalStandardAttackList kind,MarvelOriginalStandardAttackRef expected)
{
    MarvelOriginalStandardAttackRef actual;
    return expected && list(o,c,kind,&actual) && actual==expected;
}
static bool count(const MarvelOriginalStandardAttackOps *o,const MarvelOriginalStandardAttackCall *c,
    MarvelOriginalStandardAttackRef ref,int32_t *out)
{
    return ref && CALL(o,list_count,c,ref,out) && *out>=0;
}
/* #9088 actual derived HasHammer: hammer reference nonnull immediately
 * returns false; only null reaches retained special reference nullness. */
static bool has_hammer(const MarvelOriginalStandardAttackOps *o,const MarvelOriginalStandardAttackCall *c,bool *out)
{
    MarvelOriginalStandardAttackRef ref=0;
    if (!CALL(o,hammer_projectile,c,&ref)) return false;
    if (ref) {
        *out=false;
        return true;
    }
    if (!CALL(o,special_projectile,c,&ref)) return false;
    *out=!ref;
    return true;
}
/* #9660 base implementation. Source first tests nullable list, then
 * separate count; only positive count reaches a second count read and
 * signed clamped step; negative step returns actual null, not row0. */
static bool base_attack(const MarvelOriginalStandardAttackOps *o,const MarvelOriginalStandardAttackCall *c,
    int32_t step,MarvelOriginalStandardAttackRef *out)
{
    MarvelOriginalStandardAttackRef ref;
    int32_t n;
    if (!list(o,c,MARVEL_ORIGINAL_STANDARD_COMBO,&ref)) return false;
    if (!ref) return true;
    if (!same_list(o,c,MARVEL_ORIGINAL_STANDARD_COMBO,ref) || !count(o,c,ref,&n)) return false;
    if (!n) return true;
    if (!same_list(o,c,MARVEL_ORIGINAL_STANDARD_COMBO,ref) || !count(o,c,ref,&n)) return false;
    int32_t i=step<n-1?step:n-1;
    if (i<0) return true;
    return same_list(o,c,MARVEL_ORIGINAL_STANDARD_COMBO,ref) && CALL(o,player_attack_item,c,ref,i,out);
}
/* #9097 resolved derived method. The HasHammer false branch calls the
 * base implementation, not a new virtual resolution. True branch has
 * no base null/empty/negative guard: the source loads actual receiver,
 * re-reads same hammer list for Count, then invokes its indexed getter.
 * Invalid derived index/null list would fault in original List getter;
 * fail closed rather than reinterpret it as a genuine null/base combo. */
static bool hammer_attack(const MarvelOriginalStandardAttackOps *o,const MarvelOriginalStandardAttackCall *c,
    int32_t step,MarvelOriginalStandardAttackRef *out)
{
    bool available;
    MarvelOriginalStandardAttackRef ref;
    int32_t n;
    if (!has_hammer(o,c,&available)) return false;
    if (!available) return base_attack(o,c,step,out);
    if (!list(o,c,MARVEL_ORIGINAL_HAMMER_COMBO,&ref) ||
        !same_list(o,c,MARVEL_ORIGINAL_HAMMER_COMBO,ref) || !count(o,c,ref,&n)) return false;
    int32_t i=step<n-1?step:n-1;
    if (i<0) return false;
    return CALL(o,player_attack_item,c,ref,i,out);
}
bool marvel_original_player_get_standard_attack(const MarvelOriginalStandardAttackOps *o,
    const MarvelOriginalStandardAttackCall *c,int32_t step,MarvelOriginalStandardAttackRef *attack)
{
    if (!attack) return false;
    *attack=0;
    unsigned method=0;
    MarvelOriginalStandardAttackRef actual=0;
    if (!qualified(o,c) || !CALL(o,resolve_method,c,MARVEL_SOURCE_METHOD_STANDARD_ATTACK_BASE,&method)) return false;
    bool ok;
    switch (method) {
    case MARVEL_SOURCE_METHOD_STANDARD_ATTACK_BASE:ok=base_attack(o,c,step,&actual);break;
    case MARVEL_SOURCE_METHOD_STANDARD_ATTACK_HAMMER:ok=hammer_attack(o,c,step,&actual);break;
    default:return false;
    }
    if (!ok) return false;
    *attack=actual;
    return true;
}
/* #9662 separately visits nullable backing field and Count. */
static bool base_count(const MarvelOriginalStandardAttackOps *o,const MarvelOriginalStandardAttackCall *c,int32_t *out)
{
    MarvelOriginalStandardAttackRef ref;
    if (!list(o,c,MARVEL_ORIGINAL_STANDARD_COMBO,&ref)) return false;
    if (!ref) return true;
    return same_list(o,c,MARVEL_ORIGINAL_STANDARD_COMBO,ref) && count(o,c,ref,out);
}
/* #9098 derived Count has its own independent HasHammer read. */
static bool hammer_count(const MarvelOriginalStandardAttackOps *o,const MarvelOriginalStandardAttackCall *c,int32_t *out)
{
    bool available;
    MarvelOriginalStandardAttackRef ref;
    if (!has_hammer(o,c,&available)) return false;
    if (!available) return base_count(o,c,out);
    return list(o,c,MARVEL_ORIGINAL_HAMMER_COMBO,&ref) && count(o,c,ref,out);
}
bool marvel_original_player_get_standard_attack_count(const MarvelOriginalStandardAttackOps *o,
    const MarvelOriginalStandardAttackCall *c,int32_t *out)
{
    if (!out) return false;
    *out=0;
    unsigned method=0;
    int32_t actual=0;
    if (!qualified(o,c) || !CALL(o,resolve_method,c,MARVEL_SOURCE_METHOD_STANDARD_COUNT_BASE,&method)) return false;
    bool ok;
    switch (method) {
    case MARVEL_SOURCE_METHOD_STANDARD_COUNT_BASE:ok=base_count(o,c,&actual);break;
    case MARVEL_SOURCE_METHOD_STANDARD_COUNT_HAMMER:ok=hammer_count(o,c,&actual);break;
    default:return false;
    }
    if (!ok) return false;
    *out=actual;
    return true;
}

#undef CALL
