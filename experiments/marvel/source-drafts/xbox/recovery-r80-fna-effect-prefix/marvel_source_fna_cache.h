#ifndef MARVEL_SOURCE_FNA_CACHE_H
#define MARVEL_SOURCE_FNA_CACHE_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
/* Actual FNA ContentManager base #4250/4251 distinct dictionary and
   IDisposable list, before original Paris cache returns underlying
   Texture2D/Effect. Only reached source IDisposable classes here. */
typedef enum {MFNA_TEXTURE2D=1,MFNA_EFFECT=2} MarvelFnaObjectKind;
typedef struct {char*key;const void*object;uint64_t identity;MarvelFnaObjectKind kind;} MarvelFnaObjectEntry;
typedef struct {const void*object;uint64_t identity;} MarvelFnaDisposable;
typedef struct MarvelSourceFnaCache {
 MarvelFnaObjectEntry*loaded;MarvelFnaDisposable*disposable;
 size_t loaded_count,loaded_capacity,disposable_count,disposable_capacity;
 uint64_t manager,generation,dictionary_identity,disposable_identity;
 bool initialized,failed;
} MarvelSourceFnaCache;
bool marvel_source_fna_construct(MarvelSourceFnaCache*,uint64_t,uint64_t,uint64_t*);
bool marvel_source_fna_lookup(const MarvelSourceFnaCache*,const char*,const MarvelFnaObjectEntry**);
bool marvel_source_fna_publish(MarvelSourceFnaCache*,const char*,const void*,uint64_t,MarvelFnaObjectKind);
bool marvel_source_fna_owns(const MarvelSourceFnaCache*,const char*,const void*,uint64_t,MarvelFnaObjectKind);
#endif
