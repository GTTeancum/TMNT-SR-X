#include "marvel_product_attack_allocation_flags.h"
static bool live(const MarvelProductAttackAllocationFlags*p){
 return p&&p->prepared&&!p->failed&&p->source&&p->global&&p->global->prepared&&p->global->source_product_mode&&
   p->ordinary&&p->global->ordinary==p->ordinary&&p->ordinary->source_generation==p->generation&&
   p->collision&&p->collision->pools==p->global&&p->collision->generation==p->generation&&p->context&&
   p->context->generation==p->generation;
}
static bool begin(void*u,MarvelCookedBytes key,int32_t n,bool global,uint64_t*out){
 MarvelProductAttackAllocationFlags*p=u;bool old_invalid=false;MarvelProductContextSnapshot s={0};
 if(!live(p)||!out||*out||!key.data||!key.size||n<=0||!global||p->depth>=sizeof p->stack/sizeof p->stack[0]||
   p->next_receipt==UINT64_MAX||!marvel_product_collision_flags_owns_pool_scope(p->collision)||
   marvel_original_global_pool_find(&p->global->dictionary,key)||
   !p->source->owns_reached_attack_pool_alloc(p->source->ctx,p->ordinary,key,n,global)||
   !marvel_product_collision_flags_read(p->collision,&old_invalid)||
   !marvel_product_collision_flags_set(p->collision,true))return false;
 /* Original AddPoolInternal saves/stores collision first, then saves
  * and sets source ContextManager.UseGlobalContentManager (actual shared
  * process static and actual instance respectively). No shadow flags. */
 if(!marvel_product_context_state_read(p->context,&s)){
  (void)marvel_product_collision_flags_set(p->collision,old_invalid);p->failed=true;return false;
 }
 bool old_global=s.use_global_content;
 if(!marvel_product_context_state_use_global(p->context,global)){
  (void)marvel_product_context_state_use_global(p->context,old_global);
  (void)marvel_product_collision_flags_set(p->collision,old_invalid);p->failed=true;return false;
 }
 MarvelProductAttackAllocationFrame*f=p->stack+p->depth++;
 *f=(MarvelProductAttackAllocationFrame){.receipt=++p->next_receipt,.old_invalid=old_invalid,.old_global=old_global,.requested_global=global};
 *out=f->receipt;return true;
}
static MarvelProductAttackAllocationFrame*current(MarvelProductAttackAllocationFlags*p,uint64_t id){
 if(!p||!p->prepared||!p->depth||!id||!marvel_product_collision_flags_owns_pool_scope(p->collision))return NULL;
 MarvelProductAttackAllocationFrame*f=p->stack+p->depth-1;return f->receipt==id?f:NULL;
}
static bool restore_global(void*u,uint64_t id){
 MarvelProductAttackAllocationFlags*p=u;MarvelProductAttackAllocationFrame*f=current(p,id);MarvelProductContextSnapshot s={0};
 if(!f||f->restored_global)return false;
 bool ok=marvel_product_context_state_read(p->context,&s)&&s.use_global_content==f->requested_global;
 /* Restore even on native failure, so actual process source flags are
  * not accidentally leaked into subsequent source scopes. */
 bool restored=marvel_product_context_state_use_global(p->context,f->old_global);
 if(restored)restored=marvel_product_context_state_read(p->context,&s)&&s.use_global_content==f->old_global;
 f->restored_global=restored;
 if(!ok||!restored){p->failed=true;return false;}return true;
}
static bool end(void*u,uint64_t id,bool succeeded){
 MarvelProductAttackAllocationFlags*p=u;MarvelProductAttackAllocationFrame*f=current(p,id);
 if(!f)return false;
 bool ok=f->restored_global,invalid=false;
 if(!f->restored_global)(void)restore_global(p,id);
 /* Original _poolMaxes update is between Global restore and this store.
  * Source allocation caller performs actual registration before end. */
 bool prior=marvel_product_collision_flags_read(p->collision,&invalid)&&invalid;
 bool done=marvel_product_collision_flags_set(p->collision,f->old_invalid);
 if(done)done=marvel_product_collision_flags_read(p->collision,&invalid)&&invalid==f->old_invalid;
 *f=(MarvelProductAttackAllocationFrame){0};p->depth--;
 if(!ok||!prior||!done){p->failed=true;return false;}
 (void)succeeded;return true;
}
bool marvel_product_attack_allocation_flags_prepare(MarvelProductAttackAllocationFlags*p,
 const MarvelProductAttackAllocationOps*s,MarvelOriginalGlobalPoolRuntime*g,MarvelAttackFXRuntime*r,
 MarvelProductCollisionFlagOwner*f,MarvelProductContextState*c){
 if(!p||p->prepared||!s||!s->owns_reached_attack_pool_alloc||!g||!g->prepared||!g->source_product_mode||
    !r||!r->prepared||g->ordinary!=r||!r->global_pools||r->global_pools->ctx!=g||!f||!f->prepared||f->pools!=g||
    !c||!c->ready||f->generation!=g->dictionary.source_generation||c->generation!=f->generation||r->source_generation!=f->generation)return false;
 *p=(MarvelProductAttackAllocationFlags){.source=s,.global=g,.ordinary=r,.collision=f,.context=c,.generation=f->generation,.prepared=true};
 p->runtime_ops=(MarvelAttackFXRuntimeAllocationOps){p,begin,restore_global,end};
 return marvel_attack_fx_runtime_bind_source_allocation(r,&p->runtime_ops);
}
