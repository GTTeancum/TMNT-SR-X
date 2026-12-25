#ifndef MARVEL_PRODUCT_CHARACTER_ATTACH_PLAYERS_H
#define MARVEL_PRODUCT_CHARACTER_ATTACH_PLAYERS_H
#include "marvel_product_character_preload_runtime.h"
/* Actual later reference binding to the SAME early original Popup
 * PlayerManager singleton and four SaveGame registrations. No new
 * constructor, user/selection mutation or source worker visit. Called by
 * actual original main source readiness path before any AddPlayer. */
bool marvel_product_character_attach_early_players(MarvelProductCharacterPreloadRuntime*);
bool marvel_product_character_attach_initial_players(MarvelProductCharacterPreloadRuntime*,void*,bool(*)(void*,const MarvelSourcePlayerManager*,const MarvelSourcePlayer*));
#endif
