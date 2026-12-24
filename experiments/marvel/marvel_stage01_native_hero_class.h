#ifndef MARVEL_STAGE01_NATIVE_HERO_CLASS_H
#define MARVEL_STAGE01_NATIVE_HERO_CLASS_H
#include "marvel_stage01_body_template_input.h"
#include "player.h"
enum { MARVEL_NATIVE_HERO_CLASS_COUNT=15, MARVEL_NATIVE_HERO_MAX_STATES=46 };
typedef enum MarvelNativeHeroClass {
 MARVEL_NATIVE_HERO_NOVA,MARVEL_NATIVE_HERO_SPIDERMAN,MARVEL_NATIVE_HERO_BETARAYBILL,MARVEL_NATIVE_HERO_BLACKPANTHER,
 MARVEL_NATIVE_HERO_CAPTAINAMERICA,MARVEL_NATIVE_HERO_COSMICGHOSTRIDER,MARVEL_NATIVE_HERO_IRONMAN,MARVEL_NATIVE_HERO_PHOENIX,
 MARVEL_NATIVE_HERO_PHYLAVELL,MARVEL_NATIVE_HERO_ROCKET,MARVEL_NATIVE_HERO_SHEHULK,MARVEL_NATIVE_HERO_SILVERSURFER,
 MARVEL_NATIVE_HERO_STORM,MARVEL_NATIVE_HERO_VENOM,MARVEL_NATIVE_HERO_WOLVERINE
} MarvelNativeHeroClass;
typedef enum MarvelNativeHeroInitKind {MARVEL_NATIVE_HERO_INIT_BASE,MARVEL_NATIVE_HERO_INIT_WEB,MARVEL_NATIVE_HERO_INIT_HAMMER,MARVEL_NATIVE_HERO_INIT_CHAIN,MARVEL_NATIVE_HERO_INIT_ROCKET,MARVEL_NATIVE_HERO_INIT_SURF} MarvelNativeHeroInitKind;
typedef struct MarvelNativeHeroStateSpec {const char*declared,*resolved;bool virtual_delegate;} MarvelNativeHeroStateSpec;
typedef struct MarvelNativeHeroClassSpec {
 MarvelNativeHeroClass kind;const char*actual_type,*actor_template;const MarvelNativeHeroStateSpec*states;
 unsigned state_count,action_buffers;MarvelNativeHeroInitKind init_kind;
} MarvelNativeHeroClassSpec;
/* Each original FSM.State delegate owns this particular actual native Player.
 * Ordered original state metadata does not claim later combat methods are implemented. */
typedef struct MarvelNativeHeroStateBinding {const MarvelNativeHeroStateSpec*source;const Player*actual_owner;unsigned ordinal;} MarvelNativeHeroStateBinding;
const MarvelNativeHeroClassSpec *marvel_native_hero_class_spec(const MarvelStage01BodyInput*);
const MarvelNativeHeroClassSpec *marvel_native_hero_class_at(size_t);
bool marvel_native_hero_bind_states(const MarvelNativeHeroClassSpec*,const Player*,MarvelNativeHeroStateBinding*,size_t);
bool marvel_native_hero_owns_states(const MarvelNativeHeroClassSpec*,const Player*,const MarvelNativeHeroStateBinding*,size_t);
#endif
