#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
struct MarvelRecursiveMenuReader;
struct MarvelRecursiveMenuRow;
struct MarvelOriginalBinaryReaders;
typedef struct MarvelSourceSavingCache {
 const struct MarvelRecursiveMenuReader*recursive;
 const struct MarvelRecursiveMenuRow*row;
 const struct MarvelOriginalBinaryReaders*binary;
 const struct MarvelOriginalBinaryReader*anim_reader;
 MarvelCookedBytes key,anim_source,texture_raw,texture_decoded;
 const void*animation,*texture;
 MarvelSourceObjectCacheItem *anim_item,*texture_item;
 uint64_t anim_content,texture_content,anim_identity,texture_identity;
 MarvelSourceGraphicsResourceLink texture_link;
 unsigned phase;
 bool nested_locked,failed;
} MarvelSourceSavingCache;
#endif
