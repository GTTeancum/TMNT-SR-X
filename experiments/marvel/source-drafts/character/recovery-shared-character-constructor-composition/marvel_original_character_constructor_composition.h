#ifndef MARVEL_ORIGINAL_CHARACTER_CONSTRUCTOR_COMPOSITION_H
#define MARVEL_ORIGINAL_CHARACTER_CONSTRUCTOR_COMPOSITION_H
#include "marvel_original_character_init_receipts.h"
#include "marvel_original_character_constructor_prefix.h"
#include "marvel_original_character_constructor_defaults.h"
#include "marvel_original_character_constructor_tail.h"
#include "marvel_original_character_constructor_final.h"
typedef struct MarvelCharacterConstructorCompositionOps {
 const MarvelCharacterConstructorPrefixOps *prefix;
 const MarvelCharacterConstructorDefaultsOps *defaults;
 const MarvelCharacterConstructorTailOps *tail;
 const MarvelCharacterConstructorFinalOps *final;
 bool (*owns_root_4989)(void *,const MarvelOriginalAnimatedObjectCall *);
 bool (*admit_phase)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterCtorPhase,unsigned,unsigned,uint64_t,MarvelCharacterSourceAdmission *);
 bool (*seal_completed_phase)(void *,const MarvelCharacterSourceAdmission *,MarvelCharacterSourceCompletion *);
} MarvelCharacterConstructorCompositionOps;
bool marvel_original_character_constructor_providers_ready(const MarvelCharacterConstructorCompositionOps *);
MarvelCharacterConstructorFinalResult marvel_original_character_constructor_composition(const MarvelCharacterConstructorCompositionOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
