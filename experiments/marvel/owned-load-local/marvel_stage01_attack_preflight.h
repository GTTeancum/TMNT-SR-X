#ifndef MARVEL_STAGE01_ATTACK_PREFLIGHT_H
#define MARVEL_STAGE01_ATTACK_PREFLIGHT_H
#include "marvel_native_attack_owner.h"
#include "marvel_stage01_source_admission.h"

typedef struct {
    MarvelNativeAttackOwner original;
    size_t compressed_bytes,decoded_bytes,exact_lineage_rows;
    uint32_t classes[5];
    size_t blank_names;
    bool mounted,source_init_live;
} MarvelStage01AttackPreflight;

/* Actual source mount only. Preserve same accepted GameSettings bytes;
 * read original exact AttackList source directly from disc. Retain all
 * accepted original bytes while the native owner remains live. No original
 * global pool Init or native combat usage. */
bool marvel_stage01_attack_preflight(MarvelStage01AttackPreflight *,
    const MarvelStage01SourceAdmission *,uint8_t *attack_storage,size_t capacity,
    uint8_t *stream_window,size_t window,char *path,size_t path_capacity);
#endif
