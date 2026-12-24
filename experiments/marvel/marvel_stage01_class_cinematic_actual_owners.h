#ifndef MARVEL_STAGE01_CLASS_CINEMATIC_ACTUAL_OWNERS_H
#define MARVEL_STAGE01_CLASS_CINEMATIC_ACTUAL_OWNERS_H
#include "marvel_stage01_class_cinematic_runtime.h"
#include "marvel_stage01_eager_session.h"
#include "marvel_stage01_body_owner.h"
/* Actual class-only original empty PlayerManager source ctor, independent
 * from Story or player selection. Use the same manager for later detached
 * class Hero resource ownership; cannot AddPlayer. */
typedef struct MarvelStage01ClassEmptyPlayers {
    MarvelStage01ClassLocalScope *scope;
    const MarvelSourceCharacterCatalog *catalog;
    const MarvelSourcePlayerOps *source_ops;
    MarvelSourcePlayerManager manager;
    bool prepared;
} MarvelStage01ClassEmptyPlayers;
bool marvel_stage01_class_empty_players_prepare(MarvelStage01ClassEmptyPlayers *,
    MarvelStage01ClassLocalScope *,const MarvelSourceCharacterCatalog *,const MarvelSourcePlayerOps *,uint64_t *serial);
typedef struct MarvelStage01ClassCinematicActualOwners {
    MarvelStage01ClassLocalScope *scope;
    MarvelStage01EagerSession *eager;
    MarvelStage01ClassEmptyPlayers *empty;
    MarvelStage01BodyOwner *body_assets; /* alternatively already-owned same actual empty source manager */
    MarvelSourcePlayerManager *players;
    MarvelStage01ClassCinematicRuntimeHooks hooks;
    bool prepared;
} MarvelStage01ClassCinematicActualOwners;
/* Actual true Beetle source class owner from native Eager factory (ordinal28)
 * and actual empty PlayerManager (either class constructor above or same
 * independently owned BodyOwner manager). No fake character body. */
bool marvel_stage01_class_cinematic_actual_owners_prepare(MarvelStage01ClassCinematicActualOwners *,
    MarvelStage01ClassLocalScope *,MarvelStage01EagerSession *,MarvelStage01ClassEmptyPlayers *,MarvelStage01BodyOwner *);
#endif
