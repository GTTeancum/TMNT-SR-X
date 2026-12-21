#ifndef MARVEL_NATIVE_HERO_HEALTH_FIELDS_H
#define MARVEL_NATIVE_HERO_HEALTH_FIELDS_H

#include "marvel_fixed_hero_slot.h"

/* Cells of one actual retained GamePlayerHeroInfo record. These are the
   participant-owned fields, never a copied snapshot or Character fields.
   The provider keeps the distinct field cells live and nonaliasing for
   the synchronous property operation. No allocation or selected slot here. */
typedef struct {
    int32_t *hp;
    int32_t *maximum;
    int32_t *recover;
} MarvelNativeHeroHealthFields;

typedef struct {
    void *ctx;
    bool (*lookup_fields)(void *, MarvelHeroIdentity record, MarvelNativeHeroHealthFields *);
} MarvelNativeHeroHealthFieldProvider;

/* Each read leaves output unchanged on refusal. These void* adapters match
   the native health and recovery callback shapes when given this provider. */
bool marvel_native_hero_health_read_hp(void *, MarvelHeroIdentity record, int32_t *);
bool marvel_native_hero_health_write_hp(void *, MarvelHeroIdentity record, int32_t);
bool marvel_native_hero_health_read_maximum(void *, MarvelHeroIdentity record, int32_t *);
bool marvel_native_hero_health_write_maximum(void *, MarvelHeroIdentity record, int32_t);
bool marvel_native_hero_health_read_recover_raw(void *, MarvelHeroIdentity record, int32_t *);
bool marvel_native_hero_health_read_recover(void *, MarvelHeroIdentity record, int32_t *);
bool marvel_native_hero_health_write_recover(void *, MarvelHeroIdentity record, int32_t);

#endif
