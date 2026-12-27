#ifndef MARVEL_ORIGINAL_MANIFEST_FILES_H
#define MARVEL_ORIGINAL_MANIFEST_FILES_H
#include "cooked_scene_read.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Exact original #9795 release manifest static source, not a native disc
 * inventory or generic JSON parser. Scope actual original named file only. */
enum {MARVEL_ORIGINAL_MANIFEST_COUNT=2979};
typedef struct MarvelOriginalManifestFiles MarvelOriginalManifestFiles;
typedef struct MarvelOriginalManifestIndex {
 char *text;
 uint32_t *offsets,*slots;
 size_t count,used,capacity;
 unsigned rooted_count;
} MarvelOriginalManifestIndex;
typedef struct MarvelOriginalManifestFilesOps {
 void *ctx;
 /* Exact #9795 FileExists occurrence under actual shared process Monitor.
  * Current source qualified GetFilePath result, case-sensitive source spelling;
  * source currentDirectory is logical original path, not physical disc alias. */
 bool (*owns_visit)(void*,const MarvelOriginalManifestFiles*,uint64_t process,uint64_t manager,uint64_t generation,const char*current_directory,const char*combined_path,bool first);
 /* Actual #9795 first OpenStream("manifest.json") under current source
  * manager. Root retains real open stream and complete raw buffer through
  * deserialize; close only via close_manifest_read after successful/failed
  * parse. No guessed EOF, generated manifest or staged subset. */
 bool (*read_manifest)(void*,MarvelOriginalManifestFiles*,uint64_t manager,const char*source_key,MarvelCookedBytes*,uint64_t*);
 bool (*owns_manifest_read)(void*,const MarvelOriginalManifestFiles*,uint64_t manager,const char*source_key,MarvelCookedBytes,uint64_t);
 bool (*close_manifest_read)(void*,MarvelOriginalManifestFiles*,uint64_t manager,MarvelCookedBytes,uint64_t);
 /* Original static HashSet creation/store, AFTER source stream Dispose;
  * source process allocates actual distinct identity for this object. */
 bool (*register_static)(void*,MarvelOriginalManifestFiles*,uint64_t process,uint64_t generation,uint64_t*);
 bool (*owns_static)(void*,const MarvelOriginalManifestFiles*,uint64_t process,uint64_t generation,uint64_t identity);
} MarvelOriginalManifestFilesOps;
struct MarvelOriginalManifestFiles {
 const MarvelOriginalManifestFilesOps *ops;
 MarvelOriginalManifestIndex index;
 uint64_t process,generation,identity;
 char source_directory[256];
 bool initialized,failed;
};
/* Pure host source verification helper. Builds exact original normalized
 * case-sensitive source combined keys, no live source/static owner. */
bool marvel_original_manifest_index(MarvelCookedBytes,const char *current_directory,MarvelOriginalManifestIndex*);
bool marvel_original_manifest_contains(const MarvelOriginalManifestIndex*,const char *combined_path,bool*);
void marvel_original_manifest_index_release(MarvelOriginalManifestIndex*);
/* Actual first lazy source occurrence: read/deserialize/close then create
 * original static HashSet and source Add visits, then Contains. Subsequent
 * source managers share same process-owned static; no local cache reset. */
bool marvel_original_manifest_file_exists(MarvelOriginalManifestFiles*,const MarvelOriginalManifestFilesOps*,uint64_t process,uint64_t manager,uint64_t generation,const char*current_directory,const char*combined_path,bool*);
#endif
#endif
