#include "marvel_source_fna_managers.h"
#include <stdlib.h>
#include <string.h>
static bool next(void*u,bool(*f)(void*,uint64_t*),uint64_t*out){return f&&out&&!*out&&f(u,out)&&*out;}
bool marvel_source_game_services_ctor(MarvelSourceGameServices*s,const void*game,uint64_t id,void*u,bool(*f)(void*,uint64_t*)){
 if(!s||s->constructed||s->game||!game||!id||!next(u,f,&s->identity)||!next(u,f,&s->dictionary_identity)||
    s->identity==id||s->dictionary_identity==s->identity||s->dictionary_identity==id)return false;
 s->game=game;s->game_identity=id;s->constructed=true;return true;
}
static bool live(const MarvelSourceFnaManagerRegistry*r){
 static const uint8_t platforms[]={'w','x','m','i','a','d','X','W','n','u','p','M','r','P','g','l'};
 return r&&r->initialized&&!r->failed&&r->process&&r->generation&&r->mutex&&r->lock_identity&&r->list_identity&&r->header_identity&&r->platform_identity&&
    r->next_identity&&r->count<=r->capacity&&r->capacity<=1024&&(!r->count||r->rows)&&!memcmp(r->platforms,platforms,sizeof platforms);
}
bool marvel_source_fna_managers_cctor(MarvelSourceFnaManagerRegistry*r,const void*p,uint64_t gen,void*u,bool(*f)(void*,uint64_t*)){
 static const uint8_t platforms[]={'w','x','m','i','a','d','X','W','n','u','p','M','r','P','g','l'};
 if(!r||r->initialized||r->process||r->mutex||!p||!gen||!f)return false;
 /* #4264 lock then WeakReference List then header byte[4] then
    supported platform List, exact original insertion order. */
 r->process=p;r->generation=gen;r->ctx=u;r->next_identity=f;
 r->mutex=SDL_CreateMutex();if(!r->mutex||!next(u,f,&r->lock_identity)||!next(u,f,&r->list_identity)||
    !next(u,f,&r->header_identity)||!next(u,f,&r->platform_identity)){r->failed=true;return false;}
 memcpy(r->platforms,platforms,sizeof platforms);r->initialized=true;return true;
}
static bool linked(const MarvelSourceFnaManagerRegistry*r,const MarvelSourceFnaManager*m){
 return m&&m->constructed&&!m->disposed&&!m->failed&&m->root_directory&&m->registry==r&&m->process==r->process&&m->generation==r->generation&&m->identity&&
 m->services&&m->services->constructed&&m->services->game==r->process&&m->services->identity&&m->services->dictionary_identity&&
 m->cache&&m->cache->initialized&&!m->cache->failed&&!m->cache->disposed&&m->cache->manager==m->identity&&m->cache->generation==m->generation&&
 m->cache->dictionary_identity&&m->cache->disposable_identity&&m->cache->dictionary_identity!=m->cache->disposable_identity&&
 m->cache->loaded_count==m->cache->disposable_count&&(!m->cache->loaded_count||(m->cache->loaded&&m->cache->disposable))&&
 m->weak&&m->weak->target==m&&m->weak->target_identity==m->identity&&m->weak->identity&&m->constructor_visits==(m->paris?2u:1u)&&
 ((!m->paris&&!m->typed&&!m->extensions_identity&&!m->typed_dictionary_identity&&!m->loading_stack_identity&&!strcmp(m->root_directory,""))||
  (m->paris&&m->typed&&m->typed->initialized&&!m->typed->failed&&m->typed->manager==m->identity&&m->typed->generation==m->generation&&
   m->extensions_identity&&m->typed_dictionary_identity&&m->loading_stack_identity&&!strcmp(m->root_directory,"Content")&&
   !strcmp(m->extensions[0],".zxnb")&&!strcmp(m->extensions[1],".zpbn")&&!strcmp(m->extensions[2],".zjson")));
}
static bool contains(const MarvelSourceFnaManagerRegistry*r,const MarvelSourceFnaManager*m){
 unsigned n=0;for(size_t i=0;i<r->count;++i){const MarvelSourceFnaWeakRef*w=r->rows[i];if(!w||!w->identity||!w->target||w->target->weak!=w||!linked(r,w->target))return false;if(w->target==m)++n;}
 return n==1;
}
bool marvel_source_fna_manager_owns(MarvelSourceFnaManagerRegistry*r,const MarvelSourceFnaManager*m,uint64_t id){
 if(!live(r)||!m||id!=m->identity||SDL_LockMutex(r->mutex))return false;
 bool ok=linked(r,m)&&contains(r,m);return SDL_UnlockMutex(r->mutex)==0&&ok;
}
bool marvel_source_fna_manager_count(MarvelSourceFnaManagerRegistry*r,size_t*out){
 if(!live(r)||!out||SDL_LockMutex(r->mutex))return false;
 bool ok=true;for(size_t i=0;i<r->count&&ok;++i)ok=r->rows[i]&&linked(r,r->rows[i]->target);
 if(ok)*out=r->count;
 return SDL_UnlockMutex(r->mutex)==0&&ok;
}
static bool id(MarvelSourceFnaManagerRegistry*r,uint64_t*out){return next(r->ctx,r->next_identity,out);}
bool marvel_source_fna_manager_ctor(MarvelSourceFnaManager*m,MarvelSourceFnaManagerRegistry*r,MarvelSourceFnaCache*c,MarvelSourceObjectCache*t,const MarvelSourceGameServices*s,uint64_t identity,const char*root){
 if(!m||m->constructed||m->registry||!live(r)||!c||c->initialized||!s||!s->constructed||s->game!=r->process||!identity||!root||
    (t?strcmp(root,"Content"):strcmp(root,"")))return false;
 m->process=r->process;m->generation=r->generation;m->identity=identity;m->registry=r;m->cache=c;m->paris=t!=NULL;
 if(t){
  /* Actual derived field initializers BEFORE FNA base #4251. */
  if(!id(r,&m->extensions_identity)||!id(r,&m->typed_dictionary_identity)||!id(r,&m->loading_stack_identity)||
    !marvel_source_object_cache_construct(t,identity,r->generation))goto failure;
  m->extensions[0]=".zxnb";m->extensions[1]=".zpbn";m->extensions[2]=".zjson";m->typed=t;++m->constructor_visits;
 }
 /* FNA #4250/#4251 dictionary and IDisposable list before base object,
    ServiceProvider and RootDirectory setters. No GraphicsDevice read in ctor. */
 uint64_t dict=0,disposables=0;
 if(!id(r,&dict)||!id(r,&disposables)||!marvel_source_fna_construct_ids(c,identity,r->generation,dict,disposables))goto failure;
 m->services=s;m->root_directory=root;++m->constructor_visits;
 /* #4262 actual static AddContentManager Monitor, exact backward weak
    list scan. All supported prior source owners remain physically
    retained; no invented collected/dead weak references. */
 uint64_t weak_id=0;if(!id(r,&weak_id)||SDL_LockMutex(r->mutex))goto failure;
 bool ok=true;
 for(size_t i=r->count;i>0;--i){
  MarvelSourceFnaWeakRef*w=r->rows[i-1];if(!w||!w->target||!linked(r,w->target)||w->target==m||w->target_identity==identity){ok=false;break;}
 }
 if(ok&&r->count==r->capacity){size_t n=r->capacity?2*r->capacity:8;void*q=n<=1024?realloc(r->rows,n*sizeof*r->rows):NULL;if(!q)ok=false;else{r->rows=q;r->capacity=n;}}
 if(ok){MarvelSourceFnaWeakRef*w=calloc(1,sizeof*w);if(!w){ok=false;}else{
   w->identity=weak_id;w->target=m;w->target_identity=identity;m->weak=w;r->rows[r->count++]=w;m->constructed=true;
 }}
 if(SDL_UnlockMutex(r->mutex))ok=false;
 if(!ok)goto failure;
 return marvel_source_fna_manager_owns(r,m,identity);
failure:m->failed=true;return false;
}
bool marvel_source_fna_manager_retire_empty(MarvelSourceFnaManagerRegistry*r,MarvelSourceFnaManager*m){
 if(!live(r)||!m||!m->paris||!linked(r,m)||m->unload_visits||m->dispose_visits||
    m->cache->loaded_count||m->cache->disposable_count||m->typed->loaded.count||m->typed->stack.count||
    SDL_LockMutex(r->mutex))return false;
 bool ok=contains(r,m);
 if(ok){
  /* #9786 first actual source Unload: empty typed stack/dictionary and
     actual FNA #4256 empty Disposable and loaded collections. #4253
     Dispose(true) calls same virtual Unload a second time, sets
     disposed, suppress finalizer then #4263 RemoveContentManager. */
  m->unload_visits=2;m->dispose_visits=1;m->cache->disposed=true;m->disposed=true;
  for(size_t i=r->count;i>0;--i)if(r->rows[i-1]->target==m){
    MarvelSourceFnaWeakRef*w=r->rows[i-1];
    memmove(r->rows+i-1,r->rows+i,(r->count-i)*sizeof*r->rows);--r->count;r->rows[r->count]=NULL;
    m->weak=NULL;free(w);
  }
 }
 return SDL_UnlockMutex(r->mutex)==0&&ok;
}
