#include "marvel_source_fna_retirement.h"
#ifdef TMNX_MARVEL_FNA_RETIRE_SOURCE
#include <stdlib.h>
#include <string.h>
static bool phase(MarvelSourceFnaRetirement*s,MarvelSourceFnaRetirePhase p,size_t i){
 if(!s||!s->prepared||s->failed||s->complete||!s->thread||s->thread!=SDL_ThreadID())return false;
 s->phase=p;s->index=i;
 return s->ops->owns_phase(s->ops->ctx,s,p,s->round,i);
}
static bool owner(MarvelSourceFnaRetirement*s){
 return s&&s->prepared&&!s->failed&&!s->complete&&s->ops&&s->registry&&s->manager&&s->monitor&&s->context&&s->ticket&&s->worker&&s->frame&&
 s->actual_old_context&&s->thread==SDL_ThreadID()&&marvel_source_fna_manager_owns(s->registry,s->manager,s->manager->identity);
}
bool marvel_source_fna_retirement_prepare(MarvelSourceFnaRetirement*s,MarvelSourceFnaManagerRegistry*r,MarvelSourceFnaManager*m,SDL_mutex*monitor,const MarvelSourceFnaRetireOps*o,const void*old,uint64_t context,uint64_t ticket,uint64_t worker,uint64_t frame){
 if(!s||s->prepared||s->entered||s->failed||!r||!m||!m->paris||!monitor||!o||!old||!context||!ticket||!worker||!frame||
    !o->owns_phase||!o->owns_complete_history||!o->read_actual_value||!o->read_actual_paris_class||!o->read_actual_initialized||
    !o->actual_uninit||!o->owns_actual_uninit||!o->owns_stack_item||!o->dispose_actual_fna||!o->owns_actual_fna_disposed||
    !o->owns_detached_item_release||m->unload_visits||m->dispose_visits||!marvel_source_fna_manager_owns(r,m,m->identity))return false;
 *s=(MarvelSourceFnaRetirement){.registry=r,.manager=m,.monitor=monitor,.ops=o,.actual_old_context=old,.context=context,.ticket=ticket,
 .worker=worker,.frame=frame,.thread=SDL_ThreadID(),.prepared=true};
 if(!owner(s)||!phase(s,MSFR_PREFLIGHT,0)||!o->owns_complete_history(o->ctx,s)){s->failed=true;return false;}
 return true;
}
static bool graph(MarvelSourceFnaRetirement*s){
 MarvelSourceObjectCache*c=s->manager->typed;
 if(!c||!c->initialized||c->failed||c->loaded.count>c->stack.count||c->stack.count>4096||
    c->loaded.count>c->loaded.capacity||c->stack.count>c->stack.capacity||
    (c->loaded.count&&!c->loaded.rows)||(c->stack.count&&!c->stack.rows))return false;
 for(size_t i=0;i<c->stack.count;i++){
  const MarvelSourceObjectCacheItem*x=c->stack.rows[i];
  if(!x||!marvel_source_object_cache_owns_item(c,x)||!s->ops->owns_stack_item(s->ops->ctx,s,x))return false;
  if((x->parent&&(!marvel_source_object_cache_owns_item(c,x->parent)))||x->children.count>x->children.capacity||
     (x->children.count&&!x->children.rows))return false;
  unsigned parent_refs=0,published=0;
  if(x->parent){
   if(x->parent->children.count>x->parent->children.capacity||
      (x->parent->children.count&&!x->parent->children.rows))return false;
   for(size_t j=0;j<x->parent->children.count;j++)parent_refs+=x->parent->children.rows[j]==x;
   if(parent_refs!=1)return false;
  }
  for(size_t j=0;j<x->children.count;j++)if(!marvel_source_object_cache_owns_item(c,x->children.rows[j])||
      x->children.rows[j]->parent!=x)return false;
  for(size_t j=0;j<c->loaded.count;j++)published+=c->loaded.rows[j]==x;
  if(published>1||((x->object&&x->object_identity)!= (published==1))||
     (!!x->object!=!!x->object_identity))return false;
 }
 for(size_t i=0;i<c->loaded.count;i++)if(!marvel_source_object_cache_owns_item(c,c->loaded.rows[i]))return false;
 return marvel_source_fna_cache_owns_collections(s->manager->cache);
}
static bool unload(MarvelSourceFnaRetirement*s,unsigned round){
 if(!owner(s)||s->locked||s->round+1!=round||s->manager->unload_visits!=round-1)return false;
 s->round=round;
 if(!phase(s,MSFR_ENTER,0)||SDL_LockMutex(s->monitor))return false;
 s->locked=true;
 MarvelSourceObjectCache*c=s->manager->typed;MarvelSourceFnaCache*f=s->manager->cache;
 const size_t stack=c->stack.count,loaded=c->loaded.count,disposables=f->disposable_count,fna=f->loaded_count;
 bool ok=false;uint8_t seen[4096]={0};
 if(!graph(s)||(round==2&&(stack||loaded||disposables||fna)))goto done;
 if(round==1&&stack){
  s->detached_items=calloc(stack,sizeof*s->detached_items);if(!s->detached_items)goto done;
  memcpy(s->detached_items,c->stack.rows,stack*sizeof*s->detached_items);
  s->detached_count=stack;
 }
 /* #9786 actual ConcurrentDictionary.Values traversal. Its original
    order is not the native List insertion order. Root supplies exact
    current source enumeration, we independently require unique items. */
 for(size_t i=0;i<loaded;i++){
  const MarvelSourceObjectCacheItem*x=NULL;bool paris=false,initialized=false;
  if(!phase(s,MSFR_VALUE,i)||!s->ops->read_actual_value(s->ops->ctx,s,i,&x)||!x)goto done;
  size_t ix=0;while(ix<loaded&&c->loaded.rows[ix]!=x)ix++;
  if(ix==loaded||seen[ix]||!x->object||!x->object_identity)goto done;
  seen[ix]=1;s->current_value=x;
  if(!s->ops->read_actual_paris_class(s->ops->ctx,s,x,&paris))goto done;
  if(paris){
   if(!s->ops->read_actual_initialized(s->ops->ctx,s,x,&initialized))goto done;
   if(initialized){
    if(!phase(s,MSFR_UNINIT,i)||!s->ops->actual_uninit(s->ops->ctx,s,x)||!s->ops->owns_actual_uninit(s->ops->ctx,s,x))goto done;
    ++s->uninit_count;
   }
  }
  if(c->stack.count!=stack||c->loaded.count!=loaded||f->loaded_count!=fna||f->disposable_count!=disposables)goto done;
  s->current_value=NULL;
 }
 if(!phase(s,MSFR_STACK_CLEAR,0))goto done;
 if(stack)memset(c->stack.rows,0,stack*sizeof*c->stack.rows);
 c->stack.count=0;
 if(!phase(s,MSFR_TYPED_CLEAR,0))goto done;
 if(loaded)memset(c->loaded.rows,0,loaded*sizeof*c->loaded.rows);
 c->loaded.count=0;
 /* #4256 actual forward IDisposable List, not dictionary traversal.
    Non-disposable FNA Video has dictionary row only. */
 for(size_t i=0;i<disposables;i++){
  const MarvelFnaDisposable*d=f->disposable+i;const MarvelFnaObjectEntry*e=NULL;
  for(size_t j=0;j<fna;j++)if(f->loaded[j].object==d->object&&f->loaded[j].identity==d->identity){
   if(e)goto done;e=f->loaded+j;
  }
  if(!e||(e->kind!=MFNA_TEXTURE2D&&e->kind!=MFNA_EFFECT))goto done;
  s->current_disposable=e;
  if(!phase(s,MSFR_DISPOSE_OBJECT,i)||!s->ops->dispose_actual_fna(s->ops->ctx,s,e)||!s->ops->owns_actual_fna_disposed(s->ops->ctx,s,e))goto done;
  if(f->disposable_count!=disposables||f->loaded_count!=fna||c->stack.count||c->loaded.count)goto done;
  ++s->dispose_count;s->current_disposable=NULL;
 }
 if(!phase(s,MSFR_DISPOSABLE_CLEAR,0))goto done;
 if(disposables)memset(f->disposable,0,disposables*sizeof*f->disposable);
 f->disposable_count=0;
 if(!phase(s,MSFR_FNA_CLEAR,0))goto done;
 for(size_t i=0;i<fna;i++)free(f->loaded[i].key);
 if(fna)memset(f->loaded,0,fna*sizeof*f->loaded);
 f->loaded_count=0;
 if(!phase(s,MSFR_LEAVE,0)||!marvel_source_fna_cache_owns_collections(f))goto done;
 ++s->manager->unload_visits;ok=true;
done:
 if(SDL_UnlockMutex(s->monitor))ok=false;s->locked=false;
 return ok;
}
bool marvel_source_fna_retirement_run(MarvelSourceFnaRetirement*s){
 if(!owner(s)||s->entered||s->phase!=MSFR_PREFLIGHT||s->round||
    !s->ops->owns_complete_history(s->ops->ctx,s))return false;
 s->entered=true;
 if(!unload(s,1)||!phase(s,MSFR_MANAGER_DISPOSE,0)||!unload(s,2)||
    !marvel_source_fna_manager_finish_dispose(s->registry,s->manager)||
    !phase(s,MSFR_DONE,0)){
  s->failed=true;s->manager->failed=true;return false;
 }
 s->complete=true;return true;
}
bool marvel_source_fna_retirement_release_detached(MarvelSourceFnaRetirement*s){
 if(!s||!s->complete||s->failed||s->backing_released||s->locked||s->thread!=SDL_ThreadID()||
    !s->manager||!s->manager->disposed||s->manager->unload_visits!=2||s->manager->dispose_visits!=1)return false;
 for(size_t i=0;i<s->detached_count;i++)if(!s->detached_items[i]||
  !s->ops->owns_detached_item_release(s->ops->ctx,s,s->detached_items[i]))return false;
 for(size_t i=0;i<s->detached_count;i++){
  MarvelSourceObjectCacheItem*x=s->detached_items[i];free(x->children.rows);free(x);
 }
 free(s->detached_items);s->detached_items=NULL;s->detached_count=0;s->backing_released=true;return true;
}
#endif
