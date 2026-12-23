#ifndef MARVEL_ORIGINAL_LOCALIZATION_H
#define MARVEL_ORIGINAL_LOCALIZATION_H
#include "cooked_scene_read.h"
enum { MARVEL_ORIGINAL_LANGUAGE_COUNT=13 };
typedef struct MarvelOriginalLocRow {MarvelCookedBytes id,value;} MarvelOriginalLocRow;
typedef struct MarvelOriginalLocLanguage {
  MarvelCookedBytes source;
  MarvelOriginalLocRow *rows;
  size_t count;
  uint64_t source_generation;
} MarvelOriginalLocLanguage;
typedef struct MarvelOriginalLocOwner {
 MarvelOriginalLocLanguage languages[MARVEL_ORIGINAL_LANGUAGE_COUNT];
 uint64_t generation;
 size_t loaded;
 int selected;
 bool initialized;
} MarvelOriginalLocOwner;
typedef struct MarvelOriginalLocLanguageInfo {const char *id,*name,*locale,*source_key;} MarvelOriginalLocLanguageInfo;
extern const MarvelOriginalLocLanguageInfo marvel_original_loc_languages[MARVEL_ORIGINAL_LANGUAGE_COUNT];
/* Strict complete actual ContentManager decode of original list-list-string
 * serializer; source language ordinal and common global LocID order are
 * preserved. Original extracted content remains borrowed from live owner. */
bool marvel_original_loc_load(MarvelOriginalLocOwner*,size_t ordinal,MarvelCookedBytes decoded,uint64_t source_generation);
bool marvel_original_loc_source_closure(const MarvelOriginalLocOwner*);
int marvel_original_loc_os_index(MarvelCookedBytes actual_os_locale);
int marvel_original_loc_named_index(MarvelCookedBytes actual_saved_language);
typedef struct MarvelOriginalLocRuntimeOps {
 void *ctx;
 bool (*owns_source)(void*,const char*exact_key,MarvelCookedBytes,uint64_t);
 bool (*set_japanese)(void*,bool);
 bool (*send_language_changed)(void*);
} MarvelOriginalLocRuntimeOps;
/* Actual selected settings or OS prefix index; no default selected by test
 * receipt alone. Original source noneditor updates actual InputManager
 * Japanese mode and emits MessageSystem language-change. */
bool marvel_original_loc_select(MarvelOriginalLocOwner*,int actual_index,const MarvelOriginalLocRuntimeOps*);
bool marvel_original_loc_live(const MarvelOriginalLocOwner*,const MarvelOriginalLocRuntimeOps*);
int marvel_original_loc_index(const MarvelOriginalLocOwner*,MarvelCookedBytes id);
bool marvel_original_loc_read(const MarvelOriginalLocOwner*,const MarvelOriginalLocRuntimeOps*,MarvelCookedBytes id,
 char *missing_storage,size_t missing_capacity,MarvelCookedBytes*out);
void marvel_original_loc_release(MarvelOriginalLocOwner*);
#endif
