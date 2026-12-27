#ifndef MARVEL_PRODUCT_PROLOGUE_PLAYER_START_H
#define MARVEL_PRODUCT_PROLOGUE_PLAYER_START_H
#include "marvel_product_player_save_registry.h"
/* Only original #184 after a real accepted Prologue Stage.Reset occurrence.
 * Caller holds the actual source PlayerManager mutex; direct source
 * callbacks authenticate the precise current occurrence and actual roots.
 * No source StartedGame mutation, selection, consent or disk write. */
typedef struct MarvelProductProloguePlayerStart {
 MarvelProductGlobalServices *globals;
 MarvelProductPlayerSaveRegistry *saves;
 SDL_mutex *save_lock;
 void *ctx;
 bool (*owns_visit)(void*,const MarvelSourcePlayer*,unsigned slot,bool start_level);
 bool (*read_actual_game_settings)(void*,const MarvelStage01ProductGlobalData**);
 bool (*read_actual_game_mode)(void*,unsigned*);
 bool (*send_actual_energy_bar39)(void*,const MarvelSourcePlayer*);
 bool (*write_actual_player_packet10)(void*,const MarvelSourcePlayer*);
 const MarvelSourcePlayer *energy39_player,*packet10_player;
 unsigned energy39_slot;
 int32_t energy39_before,energy39_after,energy39_per_bar;
} MarvelProductProloguePlayerStart;
bool marvel_product_prologue_hero_start_game(const MarvelProductProloguePlayerStart*,MarvelSourcePlayer*,unsigned);
bool marvel_product_prologue_player_start_level(MarvelProductProloguePlayerStart*,MarvelSourcePlayer*);
bool marvel_product_prologue_player_owns_energy39(const MarvelProductProloguePlayerStart*,const MarvelSourcePlayer*);
bool marvel_product_prologue_player_owns_packet10(const MarvelProductProloguePlayerStart*,const MarvelSourcePlayer*);
#endif
