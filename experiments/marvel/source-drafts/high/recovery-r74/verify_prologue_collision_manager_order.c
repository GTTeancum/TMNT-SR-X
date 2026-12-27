/* Host synthetic callback fixture, never a physical Marvel Scene/map. */
#include "marvel_prologue_collision_manager.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Fixture{Scene scene;SceneObject object;int token[5];MarvelSourceCollisionCache cache;MarvelPrologueCollisionManager manager;MarvelProloguePlayfieldRuntime playfield;SDL_mutex*lock;MarvelSourceCollisionBodyRef ref;uint16_t keys[13];unsigned key_count,logical_clear,body_commits,disp_commits,owner_commits;Vec3 last;bool disabled;}Fixture;
static bool ownbody(void*u,const MarvelPrologueCollisionManager*r,const MarvelSourceCollisionBodyRef*b){Fixture*f=u;return r==&f->manager&&b->actual_body==f->ref.actual_body&&b->object==f->ref.object&&b->allocation==f->ref.allocation;}
static bool read(void*u,const MarvelSourceCollisionBodyRef*b,MarvelSourceCollisionBodyState*out){Fixture*f=u;assert(ownbody(f,&f->manager,b));*out=(MarvelSourceCollisionBodyState){&f->scene,1,2,true,true};return true;}
static bool cleanup(void*u,const MarvelSourceCollisionBodyRef*b){(void)u;(void)b;assert(0);return false;}
static bool visit(void*u,const MarvelPrologueCollisionManager*r,MarvelPrologueCollisionVisit v,unsigned round){Fixture*f=u;(void)v;(void)round;return r==&f->manager;}
static bool owns_cache(void*u,const MarvelPrologueCollisionManager*r,const MarvelSourceCollisionCache*c,SDL_mutex*l){Fixture*f=u;return r==&f->manager&&c==&f->cache&&l==f->lock;}
static bool disabled(void*u,bool*out){*out=((Fixture*)u)->disabled;return true;}
static bool clear(void*u,const MarvelPrologueCollisionManager*r){Fixture*f=u;assert(r==&f->manager&&!f->key_count);return true;}
static bool add(void*u,const MarvelPrologueCollisionManager*r,uint16_t k,MarvelSourceCollisionList*l){Fixture*f=u;assert(r==&f->manager&&f->key_count<13&&!l->count);f->keys[f->key_count++]=k;return true;}
static bool owns_dict(void*u,const MarvelPrologueCollisionManager*r,const uint16_t*k,MarvelSourceCollisionList*const*l,size_t n){Fixture*f=u;return r==&f->manager&&n==13&&f->key_count==13&&l[0]==&r->none&&l[12]==&r->all&&!memcmp(k,f->keys,sizeof f->keys);}
static bool damage(void*u,const MarvelPrologueCollisionManager*r,unsigned n){(void)u;(void)r;(void)n;assert(0);return false;}
static bool pending(void*u,const MarvelPrologueCollisionManager*r,size_t*out){(void)u;(void)r;*out=0;return true;}
static bool logical(void*u,const MarvelPrologueCollisionManager*r,MarvelPrologueLogicalList l){Fixture*f=u;(void)r;(void)l;++f->logical_clear;return true;}
static bool editor(void*u,bool*out){(void)u;*out=false;return true;}
static bool pose(void*u,const MarvelSourceCollisionBodyRef*b,MarvelSourceBodyCollisionPose*out){(void)u;(void)b;*out=(MarvelSourceBodyCollisionPose){{0,0,16,16},{10,20,1},{1,2,0},0,0};return true;}
static bool disp(void*u,const MarvelSourceCollisionBodyRef*b,Vec3*out){(void)u;(void)b;*out=(Vec3){30,40,3};return true;}
static bool commit(void*u,const MarvelSourceCollisionBodyRef*b,Vec3 p){Fixture*f=u;(void)b;f->last=p;++f->body_commits;return true;}
static bool commitdisp(void*u,const MarvelSourceCollisionBodyRef*b,Vec3 p){Fixture*f=u;(void)b;(void)p;++f->disp_commits;return true;}
static bool sameowner(void*u,const MarvelSourceCollisionBodyRef*b,bool*out){(void)u;(void)b;*out=true;return true;}
static bool commitowner(void*u,const MarvelSourceCollisionBodyRef*b,Vec3 p){Fixture*f=u;(void)b;(void)p;++f->owner_commits;return true;}
static bool hit(void*u,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b,bool*out){(void)u;(void)a;(void)b;(void)out;assert(0);return false;}
static bool solve(void*u,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b,Vec3*p,Vec3 d,bool y,bool*s,Vec3*c,uint32_t*n){(void)u;(void)a;(void)b;(void)p;(void)d;(void)y;(void)s;(void)c;(void)n;assert(0);return false;}
int main(void){
 Fixture*f=calloc(1,sizeof *f);assert(f);f->ref=(MarvelSourceCollisionBodyRef){f->token,&f->object,1};f->lock=SDL_CreateMutex();assert(f->lock);
 MarvelSourceCollisionCacheOps cop={f,read,cleanup};assert(marvel_source_collision_cache_prepare(&f->cache,&f->scene,4,&cop,4));
 MarvelPrologueCollisionManagerOps o={f,visit,owns_cache,ownbody,disabled,clear,add,owns_dict,damage,pending,logical,logical,editor,pose,disp,commit,commitdisp,sameowner,commitowner,hit,solve};
 assert(marvel_prologue_collision_manager_prepare(&f->manager,&o,f->token+1,f->token+2,f->token+3,&f->scene,1,2,3,4,f->lock,&f->cache));
 assert(marvel_prologue_collision_manager_init(&f->manager)&&f->keys[0]==0&&f->keys[12]==65535);
 for(unsigned i=0;i<11;i++)assert(f->keys[i+1]==(1u<<i));
 f->disabled=true;assert(marvel_prologue_collision_manager_invalidate(&f->manager,f->ref)&&!f->cache.invalidated.count);
 f->disabled=false;assert(marvel_prologue_collision_manager_invalidate(&f->manager,f->ref)&&marvel_prologue_collision_manager_invalidate(&f->manager,f->ref)&&f->cache.invalidated.count==1);
 /* Isolated pure original source body kernel fixture, not actual manager Reset. */
 assert(!SDL_LockMutex(f->lock)&&marvel_source_collision_cache_update(&f->cache,&f->scene,4)&&!SDL_UnlockMutex(f->lock));
 MarvelSourceBodyCollisionOps body={.ctx=f,.read_pose=pose,.commit_position=commit,.on_collision=hit,.solve=solve};
 MarvelSourceBodyCollisionStats stats;
 assert(marvel_source_body_collisions(&f->cache,&body,&stats)&&f->last.x==10&&f->last.y==20&&f->last.z==1);
 body.read_original_displacement_position=disp;
 assert(marvel_source_body_collisions(&f->cache,&body,&stats)&&f->last.x==30&&f->last.y==40&&f->last.z==3&&!stats.tests&&!stats.contacts);
 /* Absent actual physical map and root: no source Reset claim or callback. */
 f->playfield=(MarvelProloguePlayfieldRuntime){.prepared=true,.stage_owner=f->token+1,.actual_registry=f->token+2,.scene=&f->scene,.context=1,.ticket=2,.scene_id=3};
 assert(marvel_prologue_collision_manager_bind_playfield(&f->manager,&f->playfield));
 MarvelPrologueCollisionResetReceipt receipt={0};
 assert(!marvel_prologue_collision_manager_reset(&f->manager,1,&receipt)&&f->manager.failed&&!receipt.complete&&!f->logical_clear&&!f->cache.reset_visits);
 assert(f->cache.active.count==1&&f->cache.need_test.count==1);
 marvel_source_collision_cache_release(&f->cache);SDL_DestroyMutex(f->lock);free(f);
 puts("original source enum13/lock/invalidation and distinct displacement getter host fixture PASS; absent actual native map refuses CollisionManager.Reset");
}
