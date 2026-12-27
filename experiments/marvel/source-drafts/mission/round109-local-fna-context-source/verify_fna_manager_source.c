/* Host isolated source model only. Actual SDL mutexes, real separate
   dictionary/list allocations and source constructor identity order.
   The fixture process and ContextInfo are NOT NativeApp authority. */
#include "marvel_source_fna_managers.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool id(void*u,uint64_t*out){uint64_t*v=u;if(!out||*out||*v==UINT64_MAX)return false;*out=++*v;return true;}
int main(void){
 uint64_t serial=100;int process=0;MarvelSourceGameServices svc={0};
 MarvelSourceFnaManagerRegistry registry={0};MarvelSourceFnaManager game={0},global={0},logo={0},video={0},main={0};
 MarvelSourceFnaCache gc={0},pc={0},lc={0},vc={0},mc={0};MarvelSourceObjectCache pt={0},lt={0},vt={0},mt={0};
 assert(marvel_source_game_services_ctor(&svc,&process,99,&serial,id));
 assert(svc.identity==101&&svc.dictionary_identity==102);
 assert(marvel_source_fna_managers_cctor(&registry,&process,77,&serial,id));
 assert(registry.lock_identity==103&&registry.list_identity==104&&registry.header_identity==105&&registry.platform_identity==106);
 uint64_t i=0;assert(id(&serial,&i)&&i==107);
 assert(marvel_source_fna_manager_ctor(&game,&registry,&gc,NULL,&svc,i,""));
 assert(game.identity==107&&gc.dictionary_identity==108&&gc.disposable_identity==109&&game.weak->identity==110&&!game.typed);
 i=0;assert(id(&serial,&i)&&i==111);
 assert(marvel_source_fna_manager_ctor(&global,&registry,&pc,&pt,&svc,i,"Content"));
 assert(global.extensions_identity==112&&global.typed_dictionary_identity==113&&global.loading_stack_identity==114&&pc.dictionary_identity==115&&pc.disposable_identity==116&&global.weak->identity==117);
 size_t count=0;assert(marvel_source_fna_manager_count(&registry,&count)&&count==2&&registry.rows[0]->target==&game&&registry.rows[1]->target==&global);
 /* Source local manager distinct from both earlier ContentManager roots. */
 i=0;assert(id(&serial,&i)&&marvel_source_fna_manager_ctor(&logo,&registry,&lc,&lt,&svc,i,"Content"));
 assert(logo.services==game.services&&logo.services==global.services&&logo.typed==&lt&&logo.cache==&lc&&logo.identity!=global.identity&&lc.dictionary_identity!=pc.dictionary_identity&&lc.disposable_identity!=pc.disposable_identity);
 assert(marvel_source_fna_manager_count(&registry,&count)&&count==3&&marvel_source_fna_manager_owns(&registry,&logo,logo.identity));
 assert(!marvel_source_fna_manager_owns(&registry,&logo,global.identity)&&!marvel_source_fna_manager_retire_empty(&registry,&game));
 assert(marvel_source_fna_manager_retire_empty(&registry,&logo)&&logo.unload_visits==2&&logo.dispose_visits==1&&logo.disposed&&lc.disposed&&!logo.weak);
 const MarvelFnaObjectEntry*missing=NULL;assert(!marvel_source_fna_lookup(&lc,"x",&missing)&&!marvel_source_fna_manager_retire_empty(&registry,&logo));
 assert(marvel_source_fna_manager_count(&registry,&count)&&count==2);
 i=0;assert(id(&serial,&i)&&marvel_source_fna_manager_ctor(&video,&registry,&vc,&vt,&svc,i,"Content")&&marvel_source_fna_manager_retire_empty(&registry,&video));
 i=0;assert(id(&serial,&i)&&marvel_source_fna_manager_ctor(&main,&registry,&mc,&mt,&svc,i,"Content")&&marvel_source_fna_manager_count(&registry,&count)&&count==3);
 int global_tex=1,local_tex=2;assert(marvel_source_fna_publish(&pc,"Animations\\Enemies\\SwarmerBiter\\SwarmerBiterTexture",&global_tex,200,MFNA_TEXTURE2D));
 assert(marvel_source_fna_lookup(&mc,"Animations/Enemies/SwarmerBiter/SwarmerBiterTexture",&missing)&&!missing);
 assert(marvel_source_fna_publish(&mc,"Animations\\Enemies\\SwarmerBiter\\SwarmerBiterTexture",&local_tex,201,MFNA_TEXTURE2D));
 assert(marvel_source_fna_owns(&mc,"animations/enemies/swarmerbiter/swarmerbitertexture",&local_tex,201,MFNA_TEXTURE2D)&&
 !marvel_source_fna_owns(&mc,"animations/enemies/swarmerbiter/swarmerbitertexture",&global_tex,200,MFNA_TEXTURE2D)&&
 !marvel_source_fna_publish(&mc,"animations/enemies/swarmerbiter/swarmerbitertexture",&global_tex,200,MFNA_TEXTURE2D));
 /* Actual nonempty resource lists must not be cleared by empty retire. */
 assert(!marvel_source_fna_manager_retire_empty(&registry,&main)&&!main.disposed&&!mc.disposed&&mc.loaded_count==1&&mc.disposable_count==1);
 assert(!marvel_source_fna_manager_ctor(&main,&registry,&mc,&mt,&svc,999,"Content")&&!marvel_source_fna_managers_cctor(&registry,&process,77,&serial,id));
 for(size_t n=0;n<registry.count;++n)free(registry.rows[n]);free(registry.rows);
 free(pc.loaded[0].key);free(pc.loaded);free(pc.disposable);free(mc.loaded[0].key);free(mc.loaded);free(mc.disposable);SDL_DestroyMutex(registry.mutex);
 puts("Host FNA source constructor order, distinct ordinary/global/local dictionaries, real SDL static registry, exact empty retirement, nonempty and wrong owner refusals PASS (fixture only)");
}
