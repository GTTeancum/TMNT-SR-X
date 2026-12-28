#ifndef MARVEL_ORIGINAL_PLAYER_CONSTRUCTOR_POSTBASE_H
#define MARVEL_ORIGINAL_PLAYER_CONSTRUCTOR_POSTBASE_H
#include "marvel_original_animator_play_request.h"
#include "marvel_original_damage_state.h"

/* Reuse existing genuine Character DamageTaker/HealthStat retained
 * provider; no health effect or live actor in host fixtures. */
typedef struct MarvelOriginalCharacterCtorSetterOps {
    void *ctx;
    const MarvelDamageStateOps *damage_state;
    bool (*owns_actor_method)(void *,MarvelDamageStateActor *,unsigned);
    bool (*owns_taker_method)(void *,MarvelDamageStateTaker *,unsigned);
    bool (*owns_health_method)(void *,const MarvelDamageStateHealthStat *,unsigned);
    /* Actual resolved IHealthStat virtual set_MaxHP. Engine #20170
     * or original .PlayerHealthStat #11228, never guess class. */
    bool (*resolve_health_max_hp_method)(void *,const MarvelDamageStateHealthStat *,unsigned *);
    bool (*store_max_hp)(void *,const MarvelDamageStateHealthStat *,int32_t);
    bool (*health_hp_field)(void *,const MarvelDamageStateHealthStat *,int32_t *);
    bool (*health_min_hp_field)(void *,const MarvelDamageStateHealthStat *,int32_t *);
    bool (*health_max_hp_field)(void *,const MarvelDamageStateHealthStat *,int32_t *);
    bool (*store_hp)(void *,const MarvelDamageStateHealthStat *,int32_t);
    /* Actual derived #11228 owner external; its HeroInfo/HP logic is
     * not equivalent to base HealthStat field clamp. */
    bool (*player_health_stat_set_max_hp)(void *,const MarvelDamageStateHealthStat *,int32_t);
    bool (*store_shake_on_hurt)(void *,MarvelDamageStateActor *,bool);
    bool (*store_can_grab)(void *,MarvelDamageStateActor *,bool);
} MarvelOriginalCharacterCtorSetterOps;
bool marvel_original_health_stat_set_max_hp(const MarvelOriginalCharacterCtorSetterOps *,const MarvelDamageStateHealthStat *,int32_t);
bool marvel_original_damage_taker_set_max_hp(const MarvelOriginalCharacterCtorSetterOps *,MarvelDamageStateTaker *,int32_t);
bool marvel_original_character_set_max_hp(const MarvelOriginalCharacterCtorSetterOps *,MarvelDamageStateActor *,int32_t);
bool marvel_original_character_set_shake_on_hurt(const MarvelOriginalCharacterCtorSetterOps *,MarvelDamageStateActor *,bool);
bool marvel_original_character_set_can_grab(const MarvelOriginalCharacterCtorSetterOps *,MarvelDamageStateActor *,bool);

typedef struct MarvelOriginalPlayerCtorPostbaseOps {
    void *ctx;
    const MarvelOriginalCharacterCtorSetterOps *setters;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    /* Actual complete original Character::.ctor #4989 on this exact
     * same Player/source occurrence, including prior R204/R205 fields.
     * Not currently supplied by incomplete Character source drafts. */
    bool (*completed_character_base)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*same_character_actor)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelDamageStateActor **);
    bool (*game_settings)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*starting_max_hp)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,int32_t *);
} MarvelOriginalPlayerCtorPostbaseOps;
bool marvel_original_player_constructor_postbase(const MarvelOriginalPlayerCtorPostbaseOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
