#ifndef MARVEL_PRODUCT_PROLOGUE_ROSTER_H
#define MARVEL_PRODUCT_PROLOGUE_ROSTER_H
#include "marvel_product_prologue_stage_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelProductPrologueRoster MarvelProductPrologueRoster;
typedef enum MarvelPrologueRosterPhase {
 MARVEL_PROLOGUE_ROSTER_CURRENT_TEST=1,MARVEL_PROLOGUE_ROSTER_CURRENT_READ,
 MARVEL_PROLOGUE_ROSTER_LOCAL_HOST,MARVEL_PROLOGUE_ROSTER_LOOKUP,
 MARVEL_PROLOGUE_ROSTER_CHARACTER_INFO_TEST,MARVEL_PROLOGUE_ROSTER_CHARACTER_INFO_READ,
 MARVEL_PROLOGUE_ROSTER_PALETTE,MARVEL_PROLOGUE_ROSTER_DISABLE_SECOND,
 MARVEL_PROLOGUE_ROSTER_HERO_START_GAME,MARVEL_PROLOGUE_ROSTER_BASE_TIME,
 MARVEL_PROLOGUE_ROSTER_BASE_PLAYERS,MARVEL_PROLOGUE_ROSTER_BASE_START_LEVEL,
 MARVEL_PROLOGUE_ROSTER_COUNTERS,MARVEL_PROLOGUE_ROSTER_RESET_CHALLENGES,
 MARVEL_PROLOGUE_ROSTER_CHALLENGE_HOST
} MarvelPrologueRosterPhase;
typedef struct MarvelProductPrologueRosterOps {
 void*ctx;
 /* Independently actual #10671 virtual OnBeforeResetStage occurrence,
    AFTER actual Base.Reset. Current actual source worker/Stage/Save.
    No source user consent/selection is supplied by this adapter. */
 bool(*owns_actual_before_reset)(void*,const MarvelProductPrologueRoster*);
 /* Read-only actual accepted/persisted Save and same real source player,
    rank/StartLevel capability, before first mutable original source call. */
 bool(*preflight)(void*,const MarvelProductPrologueRoster*,const MarvelSourcePlayer*,const MarvelSourceSaveGame*);
 /* Actual reached PlayerInfo.Save getter, same source accepted Save
    (read-only under actual SaveSystem lock). No Save writes. */
 bool(*read_actual_player_save)(void*,const MarvelProductPrologueRoster*,const MarvelSourcePlayer*,const MarvelSourceSaveGame**);
 /* Direct original HeroInfo.StartGame #123 and actual base virtual
    PlayerInfo.StartLevel #616/#124, not generic PlayerInfo.StartGame.
    Caller owns actual source player mutex. Never set Player.started. */
 bool(*hero_start_game)(void*,const MarvelProductPrologueRoster*,MarvelSourcePlayer*,unsigned,const MarvelSourceSaveGame*);
 bool(*player_start_level)(void*,const MarvelProductPrologueRoster*,MarvelSourcePlayer*);
} MarvelProductPrologueRosterOps;
struct MarvelProductPrologueRoster {
 const MarvelProductPrologueRosterOps*ops;
 const MarvelProductPrologueStageSource*stage;
 MarvelProductSourceSingletons*singletons;
 MarvelSourcePlayerManager*players;
 MarvelSourcePlayer*player;
 const MarvelSourceSaveGame*save;
 MarvelPrologueRosterPhase phase;
 unsigned slot,gameinfo_getters,player_getters,character_getters,starts,start_levels,challenge_resets;
 bool prepared,failed,complete,getter_live,lock_held;
};
bool marvel_product_prologue_roster_prepare(MarvelProductPrologueRoster*,const MarvelProductPrologueStageSource*,MarvelProductSourceSingletons*,const MarvelProductPrologueRosterOps*);
bool marvel_product_prologue_roster_visit(void*,const MarvelStageDataObject*);
bool marvel_product_prologue_roster_owns_phase(const MarvelProductPrologueRoster*,MarvelPrologueRosterPhase,unsigned);
/* High R67 owns direct HeroInfo and virtual PlayerInfo.StartLevel
 * source loop; per-slot StartLevel leaf runs under the same one base
 * StartLevel occurrence. Root delegates exact source visit here. */
bool marvel_product_prologue_roster_owns_start_visit(const MarvelProductPrologueRoster*,const MarvelSourcePlayer*,unsigned,bool);
bool marvel_product_prologue_roster_owns_gameinfo_getter(const MarvelProductPrologueRoster*);
bool marvel_product_prologue_roster_owns_player_getter(const MarvelProductPrologueRoster*);
bool marvel_product_prologue_roster_owns_character_getter(const MarvelProductPrologueRoster*);
#endif
#endif
