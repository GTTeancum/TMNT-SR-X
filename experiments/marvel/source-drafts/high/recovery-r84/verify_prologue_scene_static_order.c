/* Explicit host source-hook fixture. Genuine concrete static root,
 * original type registry, identity mutex and source open-list C owner.
 * Source application/global constructor authority is test-only; no
 * actual Paris startup, ContentManager, Scene ctor or guest. */
#include "marvel_prologue_process_scene_root.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static bool epoch(void*u,uint64_t g){return u&&g==1;}
static bool application(void*u,uint64_t g,const MarvelStage01NativeBootRuntime*b){return u&&g==1&&b;}
/* These later actual source methods are unreachable in this fixture;
 * fail/assert if ever invoked. Native units use actual definitions. */
bool marvel_prologue_scene_store_constructor_active(MarvelPrologueSceneOwner*s,MarvelProductSceneOpenOwner*o,const MarvelProductSceneOpenRef*r){
 (void)s;(void)o;(void)r;assert(!"fixture must not enter Scene ctor");return false;
}
bool marvel_product_context_state_read(const MarvelProductContextState*s,MarvelProductContextSnapshot*out){
 (void)s;(void)out;assert(!"fixture must not enter scene serializing getter");return false;
}
int main(void){
 uint64_t serial=10,players=0,types=0;int fixture=1;
 MarvelProductGlobalServicesOps global_ops={.ctx=&fixture,.owns_epoch=epoch};
 MarvelProductGlobalServices g={.ops=&global_ops,.generation=1,.serial=&serial,.prepared=true};
 g.character_lock=SDL_CreateMutex();assert(g.character_lock);
 MarvelProductProcessCtorOps process_ops={.ctx=&fixture,.owns_application=application};
 MarvelStage01NativeBootRuntime*b=calloc(1,sizeof *b);assert(b);
 MarvelProductProcessCtor p={.source=&process_ops,.globals=&g,.boot=b,.generation=1,.serial=&serial,.paris=1,.context=2,.thread=SDL_ThreadID(),.prepared=true};
 MarvelProductOriginalTypeRegistry t={0};MarvelStage01ProductCommonOwner c={0};
 MarvelPrologueProcessSceneRoot*r=calloc(1,sizeof *r);assert(r);
 assert(marvel_product_original_types_prepare(&t,&g,1,&serial)&&marvel_prologue_process_scene_root_prepare(r,&p,&t,&c));
 assert(!r->open.list_ready&&!r->open.forced_ready&&!r->static_complete&&!r->logger.identity&&!t.slots[MARVEL_TYPE_SCENE_INFO]);
 assert(!marvel_product_original_types_scene_default(&t)&&!marvel_prologue_process_scene_static_owns(r));
 g.constructor_live=true;g.ctor_current=MARVEL_CTOR_PLAYER_TYPES;
 assert(marvel_product_original_types_ctor(&t,g.ctor_current,(MarvelCookedBytes){0},&players)&&t.stores==4&&!r->static_complete&&serial==11);
 g.ctor_current=MARVEL_CTOR_SCENE_TYPES;
 assert(marvel_product_original_types_ctor(&t,g.ctor_current,(MarvelCookedBytes){0},&types)&&t.stores==7&&r->static_complete&&!r->static_running&&r->static_steps==9);
 assert(t.scene_static_complete&&!t.scene_static_inflight&&r->logger.identity==12&&r->open.list_identity==13&&r->minimap.identity==14&&types==15&&serial==15);
 assert(r->open.monitor&&r->open.list_ready&&r->open.forced_ready&&!r->open.count&&!r->open.ctor_visits&&!c.active&&!r->scene.prepared&&!r->content);
 const MarvelProductOriginalType*type=NULL;
 assert(marvel_product_original_types_lookup(&t,MARVEL_TYPE_SCENE_INFO,&type)&&type->game_typedef==0x02000014&&!strcmp(type->qualified_name,"Paris.Game.GameSceneInfo"));
 assert(marvel_prologue_process_scene_static_owns(r)&&!marvel_product_original_types_scene_default(&t));
 assert(!marvel_product_scene_open_cctor_list(&r->open)&&!marvel_product_scene_open_cctor_forced(&r->open));
 assert(!marvel_prologue_process_scene_root_prepare(r,&p,&t,&c)&&!marvel_prologue_process_scene_bind_content(r,NULL));
 SDL_DestroyMutex(r->open.monitor);SDL_DestroyMutex(g.character_lock);free(r);free(b);
 printf("Host actual source type-registry hook: 4 source player slots before .cctor, exact 9 static steps + 3 distinct durable identity allocations, same SceneInfo slot replaced by GameSceneInfo, remaining 2 type setters, duplicate and premature default refused. No Scene or diagnostic root admission.\n");
 return 0;
}
