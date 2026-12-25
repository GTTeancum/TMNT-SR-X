#ifndef MARVEL_NOVA_DIAGNOSTIC_ROSTER_H
#define MARVEL_NOVA_DIAGNOSTIC_ROSTER_H
#include "marvel_stage01_source_save_owner.h"
#include "marvel_stage01_source_input_registry.h"
/* Explicit independently authorized diagnostic, not an admitted Story,
 * not a promoted class-empty manager and never a persistent-save writer. */
struct MarvelNovaDiagnosticRoster;
typedef struct MarvelNovaDiagnosticOps {
 void *ctx;
 bool (*owns_test_scope)(void*,uint64_t,const struct MarvelNovaDiagnosticRoster*);
 bool (*owns_source_catalog)(void*,const MarvelSourceCharacterCatalog*);
 bool (*owns_source_settings)(void*,uint64_t,MarvelCookedBytes,MarvelCookedBytes,const MarvelStageDataCatalogOwner*);
 bool (*owns_actual_controller)(void*,const MarvelSourceInputRegistry*,const MarvelSourceControllerOwner*,const MarvelSourceGameplayController*);
 bool (*owns_actual_join)(void*,uint64_t,const struct MarvelNovaDiagnosticRoster*);
 bool (*read_actual_ready_context)(void*,uint64_t,MarvelCookedBytes*);
 bool (*send_actual_player_added3)(void*,const MarvelSourcePlayer*);
 /* Explicit test command selects Nova and the separate required
  * Spider-Man diagnostic partner; not a title
  * key receipt or Story selection. A later real controller sample owns
  * each actual native gameplay action independently. */
 bool (*owns_authorized_test_choice)(void*,uint64_t,unsigned,const MarvelStage01CharacterInfo*);
 bool (*owns_actual_start_game)(void*,uint64_t,const MarvelSourcePlayer*);
 bool (*read_actual_game_mode)(void*,unsigned*);
 bool (*send_actual_energy_bar_filled)(void*,const MarvelSourcePlayer*);
 bool (*write_actual_packet10)(void*,const MarvelSourcePlayer*);
 bool (*read_actual_earlier_spawn)(void*,uint64_t,uint64_t,MarvelStage01EarlierSpawnView*);
 bool (*resolve_actual_template)(void*,uint64_t,MarvelCookedBytes,bool,uint64_t*);
} MarvelNovaDiagnosticOps;
typedef struct MarvelNovaDiagnosticRoster {
 const MarvelNovaDiagnosticOps *ops;
 uint64_t scope,generation,*serial,storage,join_visit,choice_visit,partner_choice_visit,start_visit;
 const MarvelSourceCharacterCatalog *catalog;
 const MarvelStageDataCatalogOwner *stages;
 MarvelCookedBytes engine_source,game_source;
 MarvelCookedBootEngineSettings engine;
 MarvelCookedStage01Globals game;
 MarvelSourceSaveSettings save_settings;
 int32_t energy_per_bar,nova_index,partner_index;
 const MarvelStage01CharacterInfo *nova,*partner;
 MarvelSourceInputRegistry *input;
 MarvelSourceControllerOwner *controller;
 MarvelSourceGameplayController *gameplay;
 MarvelSourcePlayerManager players;
 MarvelSourcePlayerOps player_ops;
 MarvelSourceSaveOwner save;
 const MarvelSourceSaveOps *save_ops;
 MarvelSourcePlayer *player,*constructing;
 bool prepared,joining,selected,started,failed;
} MarvelNovaDiagnosticRoster;
bool marvel_nova_diagnostic_prepare(MarvelNovaDiagnosticRoster*,const MarvelNovaDiagnosticOps*,uint64_t scope,uint64_t generation,uint64_t storage,uint64_t*serial,
 const MarvelSourceCharacterCatalog*,const MarvelStageDataCatalogOwner*,MarvelCookedBytes engine,MarvelCookedBytes game,
 MarvelSourceInputRegistry*,const MarvelSourceSaveOps*);
bool marvel_nova_diagnostic_join(MarvelNovaDiagnosticRoster*,uint64_t);
bool marvel_nova_diagnostic_select(MarvelNovaDiagnosticRoster*,uint64_t nova_visit,uint64_t partner_visit);
bool marvel_nova_diagnostic_start_game(MarvelNovaDiagnosticRoster*,uint64_t);
bool marvel_nova_diagnostic_owns(const MarvelNovaDiagnosticRoster*);
#endif
