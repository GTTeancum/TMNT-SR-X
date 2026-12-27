/* Host-only actual source raw texture verification + separate real SDL
   worker source graphics-list fixture, no native backing/Texture2D ctor. */
#include "marvel_tribute_plain_texture_source.h"
#include "marvel_source_graphics_resources.h"
#include "marvel_original_manifest_files.h"
#include <SDL.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct Worker {
 MarvelSourceGraphicsResources*g;MarvelSourceGraphicsResourceLink link;
 const void*object;uint64_t id,weak;SDL_threadID actual;
 bool auth,constructed,removed;
} Worker;
static bool scope(void*u,const MarvelSourceGraphicsResources*g,const void*obj,uint64_t id,const MarvelSourceGraphicsResourceLink*l){
 Worker*w=u;return w->auth&&w->actual==SDL_ThreadID()&&g==w->g&&obj==w->object&&id==w->id&&l==&w->link;
}
static int worker(void*u){
 Worker*w=u;w->actual=SDL_ThreadID();
 assert(w->actual!=w->g->owner_thread);
 assert(!marvel_source_graphics_resources_add(w->g,w->object,w->id,&w->link));
 assert(!marvel_source_graphics_resources_add_scoped(w->g,w->object,w->id,w->weak,&w->link,w,scope));
 w->auth=true;
 assert(marvel_source_graphics_resources_add_scoped(w->g,w->object,w->id,w->weak,&w->link,w,scope));
 assert(w->link.self_reference&&w->link.self_reference->identity==w->weak);
 assert(!marvel_source_graphics_resources_owns(w->g,w->object,w->id,&w->link));
 assert(marvel_source_graphics_resources_owns_scoped(w->g,w->object,w->id,&w->link,w,scope));
 assert(!marvel_source_graphics_resources_owns_scoped(w->g,w->object,w->id+1,&w->link,w,scope));
 w->constructed=true;
 assert(marvel_source_graphics_resources_remove_dispose(w->g,w->object,w->id,&w->link,w,scope));
 assert(!w->link.self_reference&&w->link.graphics_device==w->g->actual_device);w->removed=true;return 0;
}
int main(int argc,char**argv){
 assert(argc==3);FILE*f=fopen(argv[1],"rb");assert(f);
 uint8_t*b=malloc(5266),*d=malloc(524858);assert(b&&d&&fread(b,1,5266,f)==5266&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));
 MarvelCookedBytes out={0};assert(marvel_tribute_plain_texture_decode((MarvelCookedBytes){b,5266},d,524858,&out)&&out.size==524857&&out.data==d);
 for(unsigned n=0;n<5266;n++){MarvelCookedBytes bad={0};assert(!marvel_tribute_plain_texture_decode((MarvelCookedBytes){b,n},d,524858,&bad)&&!bad.data);}
 b[100]^=1;MarvelCookedBytes bad={0};assert(!marvel_tribute_plain_texture_decode((MarvelCookedBytes){b,5266},d,524858,&bad)&&!bad.data);b[100]^=1;
 assert(!marvel_tribute_plain_texture_decode((MarvelCookedBytes){b,5266},d,524857,&bad));
 free(b);free(d);
 /* Same actual original global manifest, independent source physical
    OpenStream existence of .zxnb is not a manifest lookup. */
 f=fopen(argv[2],"rb");assert(f);uint8_t*m=malloc(164660);assert(m&&fread(m,1,164660,f)==164660&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));
 MarvelOriginalManifestIndex idx={0};assert(marvel_original_manifest_index((MarvelCookedBytes){m,164660},"D:/",&idx)&&idx.count==2979&&idx.rooted_count==48);
 const char*paths[]={"D:/Content/Animations/Global/Tribute/Tribute.zpbn","D:/Content/Animations/Global/Tribute/TributeTexture.zpbn","D:/Content/Animations/Global/Tribute/TributeTexture.zjson","D:/Content/Animations/Global/Tribute/TributeTexture.zxnb"};
 bool want[]={true,false,false,true};
 for(unsigned i=0;i<4;i++){bool hit=!want[i];assert(marvel_original_manifest_contains(&idx,paths[i],&hit)&&hit==want[i]);}
 marvel_original_manifest_index_release(&idx);free(m);
 /* Test-only FNA logical graphics-resource identities. Actual SDL worker
    synchronization, not a native Texture2D/renderer backing. */
 assert(!SDL_Init(0));MarvelSourceGraphicsResources g={0};int device=0,logical=0;uint64_t serial=100;
 assert(marvel_source_graphics_resources_ctor(&g,&device,99,9,&serial));
 Worker w={.g=&g,.object=&logical,.id=++serial,.weak=++serial};SDL_Thread*t=SDL_CreateThread(worker,"Source fixture",&w);assert(t);int status=-1;SDL_WaitThread(t,&status);assert(!status&&w.constructed&&w.removed);
 size_t count=1;assert(marvel_source_graphics_resources_count(&g,&count)&&!count);
 assert(!marvel_source_graphics_resources_owns_scoped(&g,&logical,w.id,&w.link,&w,scope));
 SDL_DestroyMutex(g.lock);free(g.rows);SDL_Quit();
 puts("PASS actual Tribute plain RGBA8 source 387x339, 1 mip/524772 px bytes, 5266 truncations+mutations refused; four actual named manifest probes, separate real SDL worker source weak add/remove fixture");
}
