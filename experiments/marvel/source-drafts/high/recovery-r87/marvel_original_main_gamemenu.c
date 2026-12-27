#include "marvel_original_main_gamemenu.h"
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
#include "marvel_product_source_singletons.h"
#include "marvel_source_sha256.h"
#include <SDL_timer.h>
#include <stdlib.h>
#include <string.h>
static const char key[]="menu/project/mainmenu";
static const char source_key[]="Menu\\Project\\MainMenu";
static bool tag_span(const MarvelFrontendMenu*m,MarvelCookedBytes b){
 uintptr_t p=(uintptr_t)m->source.data,q=(uintptr_t)b.data;
 return b.data&&b.size&&q>=p&&q-p<=m->source.size&&b.size<=m->source.size-(q-p);
}
static bool emit(MarvelMainMenuReadPlan*p,MarvelMainMenuReadKind k,size_t n,size_t f,size_t parent,unsigned sub,MarvelCookedBytes tag,size_t*index){
 if(p->count>=MARVEL_MAIN_GAMEMENU_EVENT_CAP||((k==MMRC_CHILD_ADD||k==MMRC_ROOT_ADD)?(tag.data||tag.size):!tag_span(p->typed,tag)))return false;
 size_t i=p->count++;p->events[i]=(MarvelMainMenuReadEvent){k,n,f,parent,sub,tag,SIZE_MAX};
 if(index)*index=i;return true;
}
static bool pair_end(MarvelMainMenuReadPlan*p,size_t start,MarvelMainMenuReadKind end){
 MarvelMainMenuReadEvent e=p->events[start];size_t i;
 if(!emit(p,end,e.node,e.field,e.parent,e.nested,e.tag,&i))return false;
 p->events[i].mate=start;p->events[start].mate=i;return true;
}
static bool value_events(MarvelMainMenuReadPlan*p,size_t n,size_t f,MarvelCookedBytes a,MarvelCookedBytes b){
 size_t i,j;
 if(!a.size)return !a.data&&!b.size&&!b.data;
 if(!emit(p,MMRC_VALUE_BEGIN,n,f,p->typed->nodes[n].parent,0,a,&i))return false;
 if(b.size){
  if(!marvel_cooked_string_equals(a,"ParisSerializer.OptionalColorIDReadWriter")||!marvel_cooked_string_equals(b,"ParisSerializer.ColorIDReadWriter")||
     !emit(p,MMRC_VALUE_BEGIN,n,f,p->typed->nodes[n].parent,1,b,&j)||!pair_end(p,j,MMRC_VALUE_END))return false;
 }else if(b.data)return false;
 return pair_end(p,i,MMRC_VALUE_END);
}
static bool node_events(MarvelMainMenuReadPlan*p,size_t n,size_t*next){
 const MarvelFrontendMenu*m=p->typed;
 if(n>=m->count||n!=*next)return false;const MarvelFrontendNode*x=m->nodes+n;
 size_t open;if(!emit(p,MMRC_CONTROL_BEGIN,n,SIZE_MAX,x->parent,0,x->base.reader_name,&open))return false; ++*next;
 /* Original #1961 child Read/EndRead+Add occurs before parent ID,
    Name, Position, RenderPriority and derived fields. */
 for(size_t j=0;j<x->child_count;j++){
  size_t c=*next;if(c>=m->count||m->nodes[c].parent!=n||m->nodes[c].depth!=x->depth+1||
     !node_events(p,c,next)||!emit(p,MMRC_CHILD_ADD,c,SIZE_MAX,n,0,(MarvelCookedBytes){0},NULL))return false;
 }
 if(!marvel_cooked_string_equals(x->priority_reader,"ParisSerializer.RenderPriorityIDReadWriter")||
    !value_events(p,n,SIZE_MAX,x->priority_reader,(MarvelCookedBytes){0})||
    x->first_field>m->field_count||x->field_count>m->field_count-x->first_field)return false;
 for(size_t j=0;j<x->field_count;j++){
  const MarvelFrontendField*f=m->fields+x->first_field+j;
  const bool nested=f->kind==MARVEL_FRONTEND_OPTIONAL_COLOR||f->kind==MARVEL_FRONTEND_FONT||f->kind==MARVEL_FRONTEND_SOUND||
      f->kind==MARVEL_FRONTEND_ANIMATION||f->kind==MARVEL_FRONTEND_ANIMATION_TEXTURE;
  if(nested!=!!f->source_reader[0].size||((f->kind==MARVEL_FRONTEND_OPTIONAL_COLOR)!=!!f->source_reader[1].size)||
     !value_events(p,n,x->first_field+j,f->source_reader[0],f->source_reader[1]))return false;
 }
 return pair_end(p,open,MMRC_CONTROL_END);
}
bool marvel_main_gamemenu_build_read_plan(MarvelMainMenuReadPlan*p,const MarvelFrontendMenu*m){
 if(!p||p->count||p->typed||!m||!m->source.data||!m->nodes||!m->fields||m->count!=38||m->field_count!=479||
    !marvel_cooked_string_equals(m->key,source_key)||!m->roots||m->roots>m->count)return false;
 p->typed=m;p->roots=m->roots;size_t next=0;
 for(size_t i=0;i<m->roots;i++){
  size_t n=next;if(n>=m->count||m->nodes[n].parent!=SIZE_MAX||m->nodes[n].depth||
     !node_events(p,n,&next)||!emit(p,MMRC_ROOT_ADD,n,SIZE_MAX,SIZE_MAX,0,(MarvelCookedBytes){0},NULL))return false;
 }
 return next==m->count;
}
static bool same(MarvelProductContentContext a,MarvelProductContentContext b){return a.manager==b.manager&&a.context==b.context&&a.global==b.global;}
static bool owner(const MarvelOriginalMainGameMenu*r){
 const MarvelProductFrontendDiscProvider*d=r?r->disc:NULL;const MarvelProductProcessCtor*p=d?d->process:NULL;
 return r&&r->prepared&&!r->failed&&r->ops&&d&&d->prepared&&!d->failed&&d->global_active&&p&&p->prepared&&!p->failed&&
   p->globals==d->globals&&p->generation==d->generation&&p->generation==r->generation&&p->boot==d->boot&&
   r->binary&&r->binary->process==p&&r->binary->generation==r->generation&&p->source->owns_application(p->source->ctx,p->generation,p->boot);
}
static bool loader_scope(const MarvelOriginalMainGameMenu*r,uint64_t id,uint64_t ticket,MarvelProductContextSnapshot*out,MarvelProductContentContext*c){
 if(!owner(r)||!id||!ticket||!out||!c)return false;
 MarvelProductFrontendDiscProvider*d=r->disc;MarvelStage01NativeBootRuntime*b=d->boot;MarvelStage01NativeBootLoadWorker*w=&b->worker;
 if(!marvel_stage01_native_boot_load_on_worker(w,w->worker,&w->request)||w->request.ticket!=ticket||
    w->actual_context||d->process->thread==SDL_ThreadID()||d->source->owns_current_global_worker(d->source->ctx,r->generation)||
    !marvel_product_context_state_read(&d->process->source_context_state,out)||out->context!=id||out->ticket!=ticket||
    out->worker!=w->worker||!out->worker_alive||out->kind!=MARVEL_BOOT_MAIN||out->generation!=r->generation||out->serializing||out->editor||
    !out->actual_source_object||!marvel_product_frontend_disc_read_context(d,c)||c->global||c->context!=id||!c->manager)return false;
 const MarvelStage01NativeBootContextInfo*z=b->registry.current;const MarvelProductMainBootOwner*m=out->actual_source_object;
 return z&&z->registered&&!z->retired&&!z->loaded&&z->actual_source_object==m&&z->ticket==ticket&&z->id==id&&z->worker==w->worker&&
   m==r->main&&m->source_gamemenu==r&&d->source_gamemenu==r&&m->source_menu_load_live&&!m->source_menu_load_returned&&
   m->allocated&&!m->entered&&!m->failed&&m->registry==&b->registry&&m->context==id&&m->ticket==ticket&&m->globals==d->globals;
}
static bool current(const MarvelOriginalMainGameMenu*r){
 MarvelProductContextSnapshot s={0};MarvelProductContentContext c={0};SDL_mutex*m=NULL;
 return r&&r->entered&&r->locked&&r->thread==SDL_ThreadID()&&loader_scope(r,r->current.context,r->current.ticket,&s,&c)&&
   s.actual_source_object==r->main&&s.manager==r->current.manager&&s.worker==r->current.worker&&same(c,r->consumer)&&
   s.use_global_content==r->current.use_global_content&&marvel_product_process_content_monitor_read(r->disc->process,&m)&&m==r->monitor;
}
static bool identity(MarvelOriginalMainGameMenu*r,uint64_t*out){
 if(!current(r)||!out||*out||!marvel_product_global_services_identity_begin(r->disc->globals))return false;
 bool ok=*r->disc->globals->serial<UINT64_MAX;if(ok)*out=++*r->disc->globals->serial;
 return marvel_product_global_services_identity_end(r->disc->globals)&&ok;
}
bool marvel_original_main_gamemenu_prepare(MarvelOriginalMainGameMenu*r,MarvelProductFrontendDiscProvider*d,MarvelOriginalBinaryReaders*b,const MarvelOriginalMainGameMenuOps*o){
 if(!r||r->prepared||!d||!d->prepared||d->failed||!b||!b->prepared||b->process!=d->process||d->main_menu.identity||
    !o||!o->owns_cache_history||!o->owns_no_replacement||!o->notice||!o->dlc_miss||!o->binary_exists||!o->owns_reached_event||!o->owns_completed_menu||!o->read_ordered_physical)return false;
 *r=(MarvelOriginalMainGameMenu){.ops=o,.disc=d,.binary=b,.generation=d->generation,.prepared=true};return true;
}
bool marvel_original_main_gamemenu_bind(MarvelOriginalMainGameMenu*r,MarvelProductMainBootOwner*m){
 if(!r||!r->prepared||r->main||r->entered||r->failed||!r->disc||r->disc->source_gamemenu||
    !m||!m->prepared||m->allocated||m->entered||m->source_gamemenu||m->globals!=r->disc->globals)return false;
 r->main=m;m->source_gamemenu=r;r->disc->source_gamemenu=r;return true;
}
static bool cache(const MarvelOriginalMainGameMenu*r,MarvelProductContentContext c,MarvelSourceObjectCache**out){
 return marvel_product_frontend_disc_typed_cache(r->disc,c,out)&&r->ops->owns_cache_history(r->ops->ctx,r,c,*out);
}
bool marvel_original_main_gamemenu_abort(MarvelOriginalMainGameMenu*r){
 if(!r||r->phase==MMG_RETURN)return false;
 /* #9777 finally Monitor.Exit. True partial stack/object/scope retained;
    failed source must not resume normal Main or fake cache retirement. */
 bool unlocked=true;if(r->locked){if(r->thread!=SDL_ThreadID())return false;unlocked=SDL_UnlockMutex(r->monitor)==0;r->locked=false;}
 r->phase=MMG_FAILED;r->failed=true;return unlocked;
}
bool marvel_original_main_gamemenu_owns_unpublished(const MarvelOriginalMainGameMenu*r){
 if(!r||!r->cache||!r->item||!marvel_source_object_cache_owns_item(r->cache,r->item)||strcmp(r->item->key,key)||strcmp(r->item->name,"MainMenu")||
   r->item->object||r->item->object_identity||r->item->elapsed_ms||r->item->parent!=r->prior_parent||
   r->cache->stack.count<=r->prior_stack||r->cache->stack.rows[r->prior_stack]!=r->item)return false;
 if(r->prior_parent){
  if(r->prior_stack==0||r->cache->stack.rows[r->prior_stack-1]!=r->prior_parent)return false;
  unsigned refs=0;for(size_t j=0;j<r->prior_parent->children.count;j++)refs+=r->prior_parent->children.rows[j]==r->item;
  if(refs!=1)return false;
 }else if(r->prior_stack)return false;
 const MarvelSourceObjectCacheItem*x=NULL;
 return marvel_source_object_cache_lookup(r->cache,key,&x)&&!x;
}
static bool raw_first_read(const MarvelOriginalMainGameMenu*r){
 /* Current native raw-byte owner may retain documents independently
    of original typed cache. First-source route cannot turn an already
    retained byte document into a new actual source physical read. */
 MarvelStage01ProductGlobalContent*g=r->disc->process->content;
 if(!g||!g->lock||SDL_LockMutex(g->lock))return false;
 bool absent=true;for(size_t i=0;i<g->count;i++)if(!strcmp(g->files[i].key,"Menu/Project/MainMenu"))absent=false;
 if(SDL_UnlockMutex(g->lock)||!absent||!marvel_product_frontend_disc_lock(r->disc))return false;
 unsigned actual=0;
 for(size_t i=0;i<r->disc->contexts_used;i++){
  const MarvelProductFrontendDiscContext*c=r->disc->contexts+i;
  if(!c->allocated||!c->attached||c->retired||!same(c->source,r->consumer)||c->ticket!=r->current.ticket)continue;
  ++actual;for(size_t j=0;j<c->count;j++)if(!strcmp(c->files[j].key,"Menu/Project/MainMenu"))absent=false;
 }
 return marvel_product_frontend_disc_unlock(r->disc)&&actual==1&&absent;
}
bool marvel_original_main_gamemenu_begin(MarvelOriginalMainGameMenu*r,uint64_t id,uint64_t ticket){
 if(!owner(r)||r->entered||r->locked||r->phase!=MMG_IDLE||!loader_scope(r,id,ticket,&r->current,&r->consumer)||
    r->disc->main_menu.identity||r->disc->main_menu.consumer.context||!r->binary->registered||!r->binary->engine_read||
    !marvel_product_process_content_monitor_read(r->disc->process,&r->monitor)||r->monitor!=r->binary->monitor)return false;
 if(r->main!=r->current.actual_source_object)return false;r->thread=SDL_ThreadID();r->entered=true;r->phase=MMG_ROUTE;
 /* #20055 actual preloaded names and global IsAssetLoaded lookup first.
    Original GameMenu is not in the loaded dictionary, but real prior
    history must independently prove this; don't infer from byte cache. */
 MarvelProductContentContext g={.manager=r->disc->global_manager,.global=true};MarvelSourceObjectCache*global=NULL;const MarvelSourceObjectCacheItem*existing=NULL;
 if(!marvel_product_source_preloaded_names_owns(r->disc->globals->source_singletons,&r->names)||!r->names||
    !cache(r,g,&global)||!marvel_source_object_cache_lookup(global,key,&existing)||existing)goto fail;
 r->manager=r->current.use_global_content?g:r->consumer;
 if(!cache(r,r->manager,&r->cache))goto fail;
 /* #9775 original non-main loader Monitor.Enter, not main TryEnter with
    source Threading.Run. Held across source read and nested loads. */
 if(SDL_LockMutex(r->monitor))goto fail;
 r->locked=true;
 if(!current(r)||r->disc->process->paris_object_scope!=3||!raw_first_read(r)||!r->ops->owns_no_replacement(r->ops->ctx,r))goto fail;
 uint32_t started=SDL_GetTicks();
 if(!r->ops->notice(r->ops->ctx,r,false))goto fail;
 r->phase=MMG_CACHE_CTOR;r->prior_stack=r->cache->stack.count;r->prior_loaded=r->cache->loaded.count;
 r->prior_parent=r->prior_stack?r->cache->stack.rows[r->prior_stack-1]:NULL;
 if(!marvel_source_object_cache_begin(r->cache,key,"MainMenu",started,&r->item)||!marvel_original_main_gamemenu_owns_unpublished(r))goto fail;
 r->phase=MMG_DLC;if(!r->ops->dlc_miss(r->ops->ctx,r))goto fail;
 r->phase=MMG_FILE;if(!r->ops->binary_exists(r->ops->ctx,r))goto fail;
 return true;
fail:marvel_original_main_gamemenu_abort(r);return false;
}
static bool exact_decoded(MarvelCookedBytes b){
 static const uint8_t expected[32]={0x7d,0xf5,0xde,0xca,0xaa,0x09,0x36,0x5b,0xb8,0xdf,0xc6,0xc1,0x7b,0xaf,0x4c,0x2b,0x45,0x90,0xf8,0xf4,0x20,0x72,0x41,0xc5,0x4b,0x27,0x91,0x4b,0xcf,0x44,0x01,0xcd};
 uint8_t h[32];if(!b.data||b.size!=19220)return false;marvel_source_sha256(b.data,b.size,h);return !memcmp(h,expected,32);
}
bool marvel_original_main_gamemenu_accept_binary(MarvelOriginalMainGameMenu*r,MarvelCookedBytes b){
 if(!current(r)||r->phase!=MMG_FILE||r->source.data||r->constructed||!exact_decoded(b)||!marvel_original_main_gamemenu_owns_unpublished(r))return false;
 /* Same actual existing registered source file owner, not another read. */
 MarvelProductRegisteredMainMenu*m=&r->disc->main_menu;
 if(!m->identity||m->source.data!=b.data||m->source.size!=b.size||m->ticket!=r->current.ticket||!same(m->consumer,r->consumer)||!same(m->owner,r->manager))return false;
 /* Independently check that the same source bytes belong to the
    actual selected raw ContentManager, not merely a copied span. */
 if(r->manager.global){
  static const uint8_t canonical[]="Menu/Project/MainMenu";
  if(!marvel_stage01_product_global_content_owns(r->disc->process->content,(MarvelCookedBytes){canonical,sizeof canonical-1},b,r->generation))return false;
 }else{
  if(!marvel_product_frontend_disc_lock(r->disc))return false;
  unsigned found=0;
  for(size_t j=0;j<r->disc->contexts_used;j++){
   const MarvelProductFrontendDiscContext*c=r->disc->contexts+j;
   if(!c->allocated||!c->attached||c->retired||!same(c->source,r->manager)||c->ticket!=r->current.ticket)continue;
   for(size_t k=0;k<c->count;k++)if(!strcmp(c->files[k].key,"Menu/Project/MainMenu")&&c->files[k].decoded.data==b.data&&c->files[k].decoded.size==b.size)++found;
  }
  if(!marvel_product_frontend_disc_unlock(r->disc)||found!=1)return false;
 }
 r->source=b;r->saved_binary=r->disc->process->paris_object_scope;
 if(r->saved_binary!=3)return false;r->disc->process->paris_object_scope=2;r->phase=MMG_BINARY_SCOPE;
 MarvelCookedReader rd={.bytes=b};MarvelCookedBytes tag={0};
 if(!marvel_cooked_string(&rd,&tag)||!(r->menu_reader=marvel_original_binary_readers_retained(r->binary,tag))||
    r->menu_reader->source->type_def!=381||r->menu_reader->linked_type.assembly!=2||r->menu_reader->linked_type.type_def!=2671)return false;
 /* #2268 GameMenu constructor before base Read. Actual same native
    GameMenu object is MainBoot.tree (not parsed MarvelFrontendMenu);
    source List owner allocated separately before base Object. */
 r->phase=MMG_MENU_CTOR;r->menu_object=&r->main->tree;
 if(r->menu_object->id||r->menu_object->live||!identity(r,&r->menu_identity)||!identity(r,&r->list_identity))return false;
 /* Same source GameMenu object is now actually allocated; native
    class storage has not yet read any control. ObjectList backing is
    the separate embedded owner's null rows/count and actual list ID. */
 *r->menu_object=(MarvelNativeMenuTree){.id=r->menu_identity,.content_owner=m->identity,.constructing_source=true};
 r->constructed=true;
 /* #2271 invokes #14040 BeginRead, actual Scope2 -> 1. */
 r->saved_menu=r->disc->process->paris_object_scope;if(r->saved_menu!=2)return false;
 r->disc->process->paris_object_scope=1;r->phase=MMG_READ;
 int32_t roots;if(!marvel_cooked_i32(&rd,&roots)||roots<=0||roots>38)return false;
 r->root_capacity=(size_t)roots;r->object_list=calloc(r->root_capacity,sizeof *r->object_list);
 return r->object_list!=NULL;
}
bool marvel_original_main_gamemenu_bind_typed(MarvelOriginalMainGameMenu*r,const MarvelFrontendMenu*m){
 if(!current(r)||r->phase!=MMG_READ||r->disc->process->paris_object_scope!=1||!r->constructed||r->typed_bound||
    !m||m!=&r->main->typed||m->source.data!=r->source.data||m->source.size!=r->source.size||m->roots!=r->root_capacity||
    !marvel_main_gamemenu_build_read_plan(&r->plan,m))return false;
 r->menu_object->typed=m;r->menu_object->count=m->count;
 r->typed_bound=true;return true; /* plan admission, not actual control Read */
}
bool marvel_original_main_gamemenu_visit(MarvelOriginalMainGameMenu*r,size_t i,const void*object,const MarvelOriginalBinaryReader**out){
 if(!current(r)||!r->typed_bound||r->phase!=MMG_READ||r->disc->process->paris_object_scope!=1||!object||!out||*out||
    i!=r->completed||i>=r->plan.count||r->subjects[i]||r->receipts[i])return false;
 const MarvelMainMenuReadEvent*e=r->plan.events+i;const MarvelOriginalBinaryReader*x=NULL;
 const bool add=e->kind==MMRC_CHILD_ADD||e->kind==MMRC_ROOT_ADD;
 const bool end=e->kind==MMRC_CONTROL_END||e->kind==MMRC_VALUE_END;
 /* Original #10503 retains the actual reader from ReadTypeReader on
    its stack for EndRead, never performs a second source type lookup. */
 if(end){if(e->mate>=i)return false;x=r->receipts[e->mate];if(!x)return false;}
 else if(!add){x=marvel_original_binary_readers_retained(r->binary,e->tag);if(!x)return false;}
 if(e->kind==MMRC_CONTROL_BEGIN||e->kind==MMRC_CONTROL_END||add){
  const MarvelNativeMenuControl*c=object;
  if(e->node>=r->plan.typed->count||c!=r->menu_object->node+e->node)return false;
  if(e->kind==MMRC_CONTROL_BEGIN){
   /* #10505 ReadTypeReader occurs BEFORE original concrete constructor.
      The actual native slot exists as storage, not a live source object. */
   if(c->id||c->live)return false;
  }else if(c->ordinal!=e->node||c->typed!=r->plan.typed||c->source!=r->plan.typed->nodes+e->node||
      !c->id||c->menu!=r->menu_identity||!c->live)return false;
 }
 if((e->kind==MMRC_CONTROL_END||e->kind==MMRC_VALUE_END)&&(e->mate>=i||r->subjects[e->mate]!=object||r->receipts[e->mate]!=x))return false;
 if(add&&(i==0||r->plan.events[i-1].kind!=MMRC_CONTROL_END||r->plan.events[i-1].node!=e->node||r->subjects[i-1]!=object))return false;
 /* Mandatory independently authenticated actual source operation.
    No plan-driven calls or fake completed physical MenuObject leaf. */
 if(!r->ops->owns_reached_event(r->ops->ctx,r,e,object,x))return false;
 if(e->kind==MMRC_ROOT_ADD){
  if(r->root_count>=r->root_capacity)return false;r->object_list[r->root_count++]=object;
 }
 r->subjects[i]=object;r->receipts[i]=x;++r->completed;*out=x;return true;
}
bool marvel_original_main_gamemenu_finish(MarvelOriginalMainGameMenu*r){
 if(!current(r)||r->phase!=MMG_READ||!r->typed_bound||r->completed!=r->plan.count||r->root_count!=r->root_capacity||
    r->menu_object->id!=r->menu_identity||!r->menu_object->live||r->menu_object->failed||r->menu_object->constructing_source||r->menu_object->source_initialized||
    r->menu_object->content_owner!=r->disc->main_menu.identity||r->menu_object->typed!=r->plan.typed||r->menu_object->count!=r->plan.typed->count||
    r->menu_object->source_constructed!=r->menu_object->count||!r->ops->owns_completed_menu(r->ops->ctx,r,r->menu_object)||
    !marvel_original_main_gamemenu_owns_unpublished(r)||r->disc->process->paris_object_scope!=1)return false;
 r->phase=MMG_END;
 /* #2272/#14041 restore2, then #10502 restore3. Unlike normal typed
    objects, #9777 original GameMenu type exclusion leaves cache item
    Obj null, skips TryAdd/Time, but still sends DONE and releases lock. */
 r->disc->process->paris_object_scope=r->saved_menu;if(r->saved_menu!=2||r->saved_binary!=3)return false;
 r->disc->process->paris_object_scope=r->saved_binary;
 if(!r->ops->notice(r->ops->ctx,r,true)||!marvel_original_main_gamemenu_owns_unpublished(r)||!current(r))return false;
 if(SDL_UnlockMutex(r->monitor))return false;r->locked=false;r->phase=MMG_RETURN;return true;
}
bool marvel_original_main_gamemenu_run_ordered(MarvelOriginalMainGameMenu*r,const MarvelNativeMenuArtOps*a){
 return current(r)&&r->phase==MMG_READ&&r->typed_bound&&!r->completed&&a&&
    r->ops->read_ordered_physical(r->ops->ctx,r,a)&&marvel_original_main_gamemenu_finish(r);
}
#endif
