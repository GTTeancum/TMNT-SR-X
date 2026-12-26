#ifndef MARVEL_POSTBOOT_MENU_CACHE_IDENTITY_H
#define MARVEL_POSTBOOT_MENU_CACHE_IDENTITY_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
/* Original ParisContentManager.ForceReload #9776 removes dictionary row
 * only. Retained GameMenu source object identities remain independently
 * owned by their SubMenuControls. This index models only logical lookup,
 * not resource existence or a source constructor receipt. */
#define MARVEL_POSTBOOT_MENU_OBJECTS 5
typedef struct MarvelPostbootMenuCacheIdentity {
 uint64_t manager,object,source_setter;
 char key[192];
 bool current;
} MarvelPostbootMenuCacheIdentity;
typedef struct MarvelPostbootMenuCacheIndex {
 MarvelPostbootMenuCacheIdentity rows[MARVEL_POSTBOOT_MENU_OBJECTS];
 size_t count;
} MarvelPostbootMenuCacheIndex;
static inline bool marvel_postboot_menu_index_find(const MarvelPostbootMenuCacheIndex*i,uint64_t manager,const char*key,size_t*out){
 if(!i||!manager||!key||!*key||strlen(key)>=192||!out||i->count>MARVEL_POSTBOOT_MENU_OBJECTS)return false;
 *out=SIZE_MAX;
 for(size_t j=0;j<i->count;j++){
  const MarvelPostbootMenuCacheIdentity*r=i->rows+j;
  if(!r->manager||!r->object||!r->key[0]||!memchr(r->key,0,sizeof r->key))return false;
  for(size_t q=0;q<j;q++)if(r->object==i->rows[q].object||(r->source_setter&&r->source_setter==i->rows[q].source_setter)||
     (r->current&&i->rows[q].current&&r->manager==i->rows[q].manager&&!strcmp(r->key,i->rows[q].key)))return false;
  if(r->current&&r->manager==manager&&!strcmp(r->key,key)){if(*out!=SIZE_MAX)return false;*out=j;}
 }
 return true;
}
static inline bool marvel_postboot_menu_index_force_remove(MarvelPostbootMenuCacheIndex*i,uint64_t manager,const char*key,uint64_t setter){
 size_t found;
 if(!setter||!marvel_postboot_menu_index_find(i,manager,key,&found)||i->count>=MARVEL_POSTBOOT_MENU_OBJECTS)return false;
 for(size_t j=0;j<i->count;j++)if(i->rows[j].source_setter==setter)return false;
 if(found!=SIZE_MAX)i->rows[found].current=false;
 return true;
}
static inline bool marvel_postboot_menu_index_publish(MarvelPostbootMenuCacheIndex*i,uint64_t manager,const char*key,uint64_t object,uint64_t setter){
 size_t found;
 if(!object||!marvel_postboot_menu_index_find(i,manager,key,&found)||found!=SIZE_MAX||i->count>=MARVEL_POSTBOOT_MENU_OBJECTS)return false;
 for(size_t j=0;j<i->count;j++)if(i->rows[j].object==object||(setter&&i->rows[j].source_setter==setter))return false;
 MarvelPostbootMenuCacheIdentity*r=i->rows+i->count++;*r=(MarvelPostbootMenuCacheIdentity){.manager=manager,.object=object,.source_setter=setter,.current=true};
 memcpy(r->key,key,strlen(key)+1);return true;
}
#endif
