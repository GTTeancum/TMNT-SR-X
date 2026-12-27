#include "marvel_source_object_cache.h"
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
/* Test-only actual source key/cache contract fixture; none of these
   objects is a product/native Scene or Texture2D lease. */
static void clear(MarvelSourceObjectCache*c){
 for(size_t n=0;n<c->stack.count;n++){free(c->stack.rows[n]->children.rows);free(c->stack.rows[n]);}
 free(c->stack.rows);free(c->loaded.rows);
}
int main(void){
 MarvelSourceObjectCache global={0},local={0};
 MarvelSourceObjectCacheItem *gp=NULL,*lp=NULL,*scene=NULL,*w[2]={0},*t[2]={0};
 const MarvelSourceObjectCacheItem *found=NULL;
 int identity[6]={0};
 const char*plain[2]={"bg/prologue/main01","bg/prologue/main00"},*name[2]={"Main01","Main00"};
 char wrapper[2][192];
 assert(marvel_source_object_cache_construct(&global,10,1)&&marvel_source_object_cache_construct(&local,20,1));
 assert(marvel_source_object_cache_begin(&global,"global/enginesettings","EngineSettings",1,&gp));
 assert(marvel_source_object_cache_publish(&global,gp,&identity[0],100,2));
 assert(marvel_source_object_cache_begin(&local,"menu/mainmenu","MainMenu",1,&lp));
 assert(marvel_source_object_cache_publish(&local,lp,&identity[1],200,2));
 assert(marvel_source_object_cache_begin(&local,"level/scene2d/levelprologue/levelprologue","LevelPrologue",3,&scene));
 assert(scene->parent==lp&&local.stack.count==2&&local.loaded.count==1);
 for(unsigned i=0;i<2;i++){
  assert(marvel_source_object_cache_reloadable_key(plain[i],wrapper[i]));
  char exact[192];snprintf(exact,sizeof exact,"%sReloadable",plain[i]);assert(!strcmp(wrapper[i],exact));
  found=NULL;assert(marvel_source_object_cache_lookup(&global,plain[i],&found)&&!found);
  assert(marvel_source_object_cache_begin(&local,wrapper[i],name[i],4+i*10,&w[i]));
  assert(w[i]->parent==(i?t[i-1]:scene)); /* original retained LastOrDefault, no pop */
  assert(marvel_source_object_cache_begin(&local,plain[i],name[i],5+i*10,&t[i]));
  assert(t[i]->parent==w[i]&&w[i]->children.count==1&&w[i]->children.rows[0]==t[i]);
  assert(!marvel_source_object_cache_publish(&global,t[i],&identity[2+i],300+i,6+i*10));
  assert(marvel_source_object_cache_publish(&local,t[i],&identity[2+i],300+i,6+i*10));
  assert(marvel_source_object_cache_publish(&local,w[i],&identity[4+i],400+i,7+i*10));
  found=NULL;assert(marvel_source_object_cache_lookup(&local,plain[i],&found)&&found==t[i]);
  found=NULL;assert(marvel_source_object_cache_lookup(&local,wrapper[i],&found)&&found==w[i]);
  assert(w[i]->object!=t[i]->object&&w[i]->object_identity!=t[i]->object_identity&&marvel_source_object_cache_owns_item(&local,w[i])&&!marvel_source_object_cache_owns_item(&global,w[i]));
 }
 assert(local.loaded.count==5&&local.stack.count==6&&local.stack.rows[5]==t[1]&&local.loaded.rows[4]==w[1]&&!scene->object);
 found=NULL;assert(marvel_source_object_cache_lookup(&local,"bg/prologue/main00reloadable",&found)&&!found);
 assert(!marvel_source_object_cache_lookup(&local,"bg/prologue/main00RELOADABLE",&found));
 assert(!marvel_source_object_cache_reloadable_key("BG/prologue/main00",wrapper[0]));
 assert(!marvel_source_object_cache_reloadable_key("bg/prologue/main00Reloadable",wrapper[0]));
 clear(&local);clear(&global);
 puts("PASS exact named wrapper/plain key distinction, actual retained parent/child stack and independent manager/type/identity negative fixture");
}
