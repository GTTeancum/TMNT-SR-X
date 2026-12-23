#ifndef MARVEL_STAGE01_NATIVE_VO_H
#define MARVEL_STAGE01_NATIVE_VO_H
#include "cooked_cutscene_actions_live.h"
/* Original CharacterVORandomizer #2802/#2805 uses CharacterInfo object
 * identity, not string equality against the first configured hero.
 * Provider walks either actual active Scene.Players values (body rows,
 * needs_alive) or actual PlayerManager.Players and the reached source
 * CharacterManager.GetCharacterInfo(PlayerID) (selection rows). */
typedef struct MarvelStage01VOCharacter {
    MarvelStage01Id character_info;
    bool active,ko;
} MarvelStage01VOCharacter;
typedef struct MarvelStage01VOOps {
    void *ctx;
    /* Exact original owner walk, including absent rows. No fixed roster. */
    bool (*read_character_rows)(void *,bool needs_alive,MarvelStage01VOCharacter *,size_t,size_t *);
    bool (*character_id_resolve)(void *,MarvelCookedBytes,MarvelStage01Id *);
    /* Actual SoundID.GetIndex; negative is genuine invalid ID, not a substitute. */
    bool (*sound_id_index)(void *,MarvelCookedBytes,int32_t *);
    bool (*random_inclusive)(void *,int32_t min,int32_t max,int32_t *);
} MarvelStage01VOOps;
/* Original scratch lists are caller-retained, no heap and no dummy random.
 * Duplicates/ordered eligible source entries are intentionally preserved. */
bool marvel_stage01_vo_choose(const MarvelStage01VOOps *,const MarvelCookedVoice *,size_t,bool,
    MarvelStage01VOCharacter *,size_t character_capacity,int32_t *,size_t sound_capacity,int32_t *);
#endif
