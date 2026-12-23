#ifndef MARVEL_STAGE01_HERO_ROSTER_BRIDGE_H
#define MARVEL_STAGE01_HERO_ROSTER_BRIDGE_H
#include "marvel_stage01_source_players.h"
#include "marvel_stage01_native_body_materializer.h"
/* Concrete exact source roster/CharacterInfo and fixed HeroInfo bindings.
 * Reused by true body materializer/health/attack service. No default
 * CharacterInfo, source recommendation, or invented current Hero. */
typedef struct MarvelHeroRosterBridge {
    MarvelSourcePlayerManager *players;
} MarvelHeroRosterBridge;
MarvelSourceHero *marvel_hero_roster_find(MarvelHeroRosterBridge *,uint64_t hero,MarvelSourcePlayer **,unsigned*);
bool marvel_hero_roster_fixed(void *,uint64_t participant,unsigned fixed,uint64_t *hero);
bool marvel_hero_roster_character(void *,uint64_t participant,uint64_t hero,MarvelStage01BodySelectedRequest *);
bool marvel_hero_roster_body_character(void *,MarvelStage01DetachedBody *,const MarvelStage01CharacterInfo **);
bool marvel_hero_roster_palette(void *,uint64_t hero,int32_t *);
bool marvel_hero_roster_limit(void *,uint64_t participant,unsigned *);
bool marvel_hero_roster_player_id(void *,uint64_t participant,int32_t *);
bool marvel_hero_roster_current_index(void *,MarvelStage01DetachedBody *,unsigned *);
bool marvel_hero_roster_read_hp(void *,uint64_t hero,int32_t *);
bool marvel_hero_roster_read_max_hp(void *,uint64_t hero,int32_t *);
bool marvel_hero_roster_write_hp(void *,uint64_t hero,int32_t);
bool marvel_hero_roster_write_max_hp(void *,uint64_t hero,int32_t);
#endif
