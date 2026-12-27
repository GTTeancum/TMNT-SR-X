#include "marvel_source_graphics_resources.h"
#include <SDL.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
/* Isolated host source owner fixture with real SDL mutex, not actual game
   textures, native device or original source execution. */
int main(void){
 assert(SDL_Init(0)==0);MarvelSourceGraphicsResources g={0};
 uint64_t serial=1;int device,objects[262];
 MarvelSourceGraphicsResourceLink links[262]={0};
 assert(marvel_source_graphics_resources_ctor(&g,&device,serial,7,&serial));
 size_t count=99;assert(marvel_source_graphics_resources_count(&g,&count)&&count==0);
 for(size_t i=0;i<262;i++){
  uint64_t id=++serial;objects[i]=(int)i;
  assert(marvel_source_graphics_resources_add(&g,objects+i,id,links+i));
  assert(marvel_source_graphics_resources_owns(&g,objects+i,id,links+i));
  assert(!marvel_source_graphics_resources_owns(&g,objects+(i+1)%262,id,links+i));
  assert(!marvel_source_graphics_resources_owns(&g,objects+i,id+1,links+i));
  assert(marvel_source_graphics_resources_count(&g,&count)&&count==i+1);
 }
 for(size_t i=0;i<262;i++){
  assert(links[i].graphics_device==&device&&links[i].device_identity==g.device_identity&&g.rows[i]==links[i].self_reference&&g.rows[i]->target==objects+i&&
   marvel_source_graphics_resources_owns(&g,objects+i,g.rows[i]->source_identity,links+i));
 }
 assert(!marvel_source_graphics_resources_add(&g,objects,links[0].self_reference->source_identity,links));
 for(size_t i=0;i<g.count;i++)free(g.rows[i]);
 free(g.rows);SDL_DestroyMutex(g.lock);SDL_Quit();
 puts("real SDL mutex, actual source WeakReference list 262 ordered distinct +525 negative fixture checks PASS; no guest");
}
