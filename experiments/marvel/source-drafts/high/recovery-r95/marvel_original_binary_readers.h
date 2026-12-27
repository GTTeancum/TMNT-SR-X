#ifndef MARVEL_ORIGINAL_BINARY_READERS_H
#define MARVEL_ORIGINAL_BINARY_READERS_H
#include "marvel_prologue_scene_content_load.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Original reader reflection-equivalent: actual source assembly and
 * metadata identities, no managed execution or invented class behavior. */
enum {MARVEL_BINARY_READER_COUNT=399,MARVEL_BINARY_ASSEMBLY_SIZE=519680};
typedef struct MarvelOriginalBinaryReaderSpec {
 unsigned type_def,ctor_method,linked_method;
 uint32_t base_ctor_token,linked_ref_token;
 unsigned linked_assembly,linked_type_def;
 const char *name;
} MarvelOriginalBinaryReaderSpec;
/* CLR Type identity is the exact source assembly and TypeDef token,
   distinct from the allocated BinaryReadWriter instance. */
typedef struct MarvelOriginalBinaryType {
 unsigned assembly,type_def;
} MarvelOriginalBinaryType;
typedef struct MarvelOriginalBinaryReader {
 const MarvelOriginalBinaryReaderSpec *source;
 uint64_t identity;
 unsigned linked_assembly,linked_type_def;
 MarvelOriginalBinaryType reader_type,linked_type;
 bool constructed,linked_type_cached;
} MarvelOriginalBinaryReader;
typedef struct MarvelOriginalBinaryReaders {
 MarvelProductProcessCtor *process;
 SDL_mutex *monitor;
 uint64_t generation,manager_identity,readwriters_identity,linked_types_identity,assembly_identity;
 MarvelOriginalBinaryReader **readwriters,**linked_types;
 size_t count,linked_count;
 uint8_t assembly_sha[32];
 const MarvelOriginalBinaryReader *engine_reader,*scene_reader;
 const MarvelPrologueSceneContentLoad *scene_load;
 uint64_t scene_visit;
 bool prepared,constructed,editor_getter_live,editor_getter_complete,assembly_loaded,registered,engine_read,failed;
} MarvelOriginalBinaryReaders;
const MarvelOriginalBinaryReaderSpec *marvel_original_binary_reader_specs(size_t*);
bool marvel_original_binary_reader_assembly_verify(MarvelCookedBytes,uint8_t[32]);
/* Storage registration before original process constructor; no source
   singleton constructed until actual #9792 before #10502 first Load. */
bool marvel_original_binary_readers_prepare(MarvelOriginalBinaryReaders*,MarvelProductProcessCtor*);
bool marvel_original_binary_readers_owns_editor_getter(const MarvelOriginalBinaryReaders*,const MarvelProductProcessCtor*);
bool marvel_original_binary_readers_engine_ctor(MarvelOriginalBinaryReaders*,MarvelCookedBytes);
bool marvel_original_binary_readers_priority_lookup(MarvelOriginalBinaryReaders*,MarvelCookedBytes,bool,const MarvelOriginalBinaryReader**);
bool marvel_original_binary_readers_priority_owns(const MarvelOriginalBinaryReaders*,const MarvelOriginalBinaryReader*,bool);
bool marvel_original_binary_readers_engine_lookup(MarvelOriginalBinaryReaders*,MarvelCookedBytes);
bool marvel_original_binary_readers_owns_engine(const MarvelOriginalBinaryReaders*);
bool marvel_original_binary_readers_owns_registered(const MarvelOriginalBinaryReaders*,const MarvelOriginalBinaryReader*);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
/* Immutable existing reader reference lookup only. Not authority to
   execute #10505; original actual worker/source owner qualifies it. */
const MarvelOriginalBinaryReader *marvel_original_binary_readers_retained(const MarvelOriginalBinaryReaders*,MarvelCookedBytes);
#endif
const MarvelOriginalBinaryType *marvel_original_binary_readers_linked_type(const MarvelOriginalBinaryReaders*,unsigned,unsigned);
/* Exact independent R57 #10505/10508 callback. Caller routes its stable
   root context to this same process owner; tag alone is never sufficient. */
bool marvel_original_binary_readers_scene_lookup(MarvelOriginalBinaryReaders*,MarvelPrologueSceneContentLoad*,MarvelCookedBytes,const void**);
bool marvel_original_binary_readers_owns_scene(const MarvelOriginalBinaryReaders*,const MarvelPrologueSceneContentLoad*,const void*);
#endif
#endif
