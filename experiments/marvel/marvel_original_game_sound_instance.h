#ifndef MARVEL_ORIGINAL_GAME_SOUND_INSTANCE_H
#define MARVEL_ORIGINAL_GAME_SOUND_INSTANCE_H
#include "marvel_original_audio_init_owner.h"
/* Genuine original derived GameSoundEventInstance.ParseInfo. Typed source
 * character/LocManager lookup owners retain actual source borrowed strings. */
typedef struct {
    void *ctx;
    bool (*owns_actual_source_class)(void*,const MarvelOriginalAudioInitOwner*,const MarvelOriginalAudioSourceInstance*);
    /* Exact actual CharacterManager singleton/current source roster lookup.
     * Original FindPlayerCharacter lowercases ordinal source ASCII names;
     * actual missing source character gives empty name, not default hero. */
    bool (*find_actual_player_character)(void*,MarvelCookedBytes lower_name,MarvelCookedBytes*);
    /* Actual LocManager.GetStringIndex and source LocID valid resolution;
     * found=false is genuine complete source absence, not missing owner. */
    bool (*find_actual_loc)(void*,MarvelCookedBytes candidate,MarvelCookedBytes*actual_id,bool*found);
} MarvelOriginalGameSoundInstanceOps;
bool marvel_original_game_sound_instance_init(const MarvelOriginalGameSoundInstanceOps*,const MarvelOriginalAudioInitOwner*,MarvelOriginalAudioSourceInstance*);
#endif
