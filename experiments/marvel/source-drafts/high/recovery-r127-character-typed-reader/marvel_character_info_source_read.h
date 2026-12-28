#ifndef MARVEL_CHARACTER_INFO_SOURCE_READ_H
#define MARVEL_CHARACTER_INFO_SOURCE_READ_H
#include "marvel_original_binary_readers.h"
#include "marvel_stage01_character_info.h"
#ifdef TMNX_MARVEL_CHARACTERINFO_SOURCE_READ
enum {MARVEL_CHARACTER_SOURCE_FIELDS=512,MARVEL_CHARACTER_SOURCE_OBJECTS=256,
      MARVEL_CHARACTER_SOURCE_CTOR_CAP=128,MARVEL_CHARACTER_SOURCE_LISTS=5,MARVEL_CHARACTER_SOURCE_LIST_CAP=16};
typedef struct MarvelCharacterInfoSourceRead MarvelCharacterInfoSourceRead;
typedef struct MarvelCharacterInfoSourceOps {
 void*ctx;
 /* Exact independently authenticated current original #1106/#10502
    PhylaVell cache item and same process Monitor, Scope2. */
 bool (*owns_scope)(void*,const MarvelCharacterInfoSourceRead*);
 bool (*read_actual_attack_list)(void*,const MarvelCharacterInfoSourceRead*,unsigned field,uint64_t*);
 bool (*read_actual_editor)(void*,const MarvelCharacterInfoSourceRead*,bool*);
} MarvelCharacterInfoSourceOps;
typedef struct MarvelCharacterSourceObject {
 const MarvelOriginalBinaryReader*reader;
 MarvelCookedBytes tag;
 const char *owner,*field;
 size_t ordinal,parent,first,last;
 uint64_t identity,ctor_children[3];
 size_t ctor_count;
 bool complete;
 uint32_t speed_bits[3];
} MarvelCharacterSourceObject;
typedef struct MarvelCharacterSourceList {
 uint64_t identity;
 size_t declared,count;
 bool read;
 uint64_t member[MARVEL_CHARACTER_SOURCE_LIST_CAP];
} MarvelCharacterSourceList;
struct MarvelCharacterInfoSourceRead {
 const MarvelCharacterInfoSourceOps*ops;
 MarvelOriginalBinaryReaders*binary;
 MarvelProductProcessCtor*process;
 const MarvelSourceObjectCacheItem*item;
 MarvelCookedBytes source;
 uint64_t content,generation;
 MarvelStage01CharacterInfo*out;
 MarvelCookedRoleField**storage;
 MarvelCookedRoleField*rows;
 MarvelCharacterSourceList lists[5];
 MarvelCharacterSourceObject objects[MARVEL_CHARACTER_SOURCE_OBJECTS];
 uint64_t ctor_ids[MARVEL_CHARACTER_SOURCE_CTOR_CAP],loc_ids[16];
 size_t count,object_count,current,ctor_count,loc_count,attack_reads,speed_reads;
 unsigned ctor_field;
 bool editor_visit,editor_read,prepared,reading,complete,failed;
};
bool marvel_character_info_source_read_prepare(MarvelCharacterInfoSourceRead*,const MarvelCharacterInfoSourceOps*,
 MarvelOriginalBinaryReaders*,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t,
 MarvelStage01CharacterInfo*,MarvelCookedRoleField**);
bool marvel_character_info_source_read(MarvelCharacterInfoSourceRead*);
bool marvel_character_info_source_owns(const MarvelCharacterInfoSourceRead*,const MarvelStage01CharacterInfo*);
#endif
#endif
