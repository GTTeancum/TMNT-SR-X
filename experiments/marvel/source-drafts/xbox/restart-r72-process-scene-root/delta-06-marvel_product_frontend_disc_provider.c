#include "marvel_product_frontend_disc_provider.h"
#include "marvel_product_main_boot_owner.h"
#include "marvel_product_multidash_owner.h"
#include "marvel_product_native_overlay_boot.h"
#include "marvel_owned_files.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <xboxkrnl/xboxkrnl.h>
#include <stdlib.h>
#include <stdio.h>
extern FILE *tmnx_fopen(const char*,const char*);
#include <string.h>

static const char master_key[]="manifest/ProductAssets.manb";
static const char master_digest[]="544419e18acd1e06973b6b731f604c1001472d58ff4e244d58a0190d68176078";
static const char controller_digest[]="98a85173f06e8e6f29d8b2dbf2a5eae2d8a0195338460a455b69de47a0c21873";
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,s?strlen(s):0};}
static bool span(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.size&&a.data==b.data&&a.size==b.size;}
static bool same(MarvelProductContentContext a,MarvelProductContentContext b){return a.context==b.context&&a.manager==b.manager&&a.global==b.global;}
static bool normalize(MarvelCookedBytes k,char out[192]){
 if(!k.data||!k.size||k.size>=192)return false;
 size_t part=0;
 for(size_t i=0;i<=k.size;i++){
  unsigned c=i==k.size?0:k.data[i];if(i<k.size&&!c)return false;
  if(c=='/'||c=='\\'||!c){
   size_t n=i-part;if(!n||(n==1&&k.data[part]=='.')||(n==2&&k.data[part]=='.'&&k.data[part+1]=='.'))return false;
   out[i]=c?'/':0;part=i+1;
  }else if(c<32||c>=127||strchr(":*?\"<>|",(int)c))return false;
  else out[i]=(char)c;
 }
 return true;
}
static bool digest(const char*s,uint8_t out[32]){
 if(!s||strlen(s)!=64)return false;
 for(size_t i=0;i<32;i++){unsigned a=0;for(unsigned j=0;j<2;j++){
  char c=s[2*i+j];unsigned b;if(c>='0'&&c<='9')b=c-'0';else if(c>='a'&&c<='f')b=c-'a'+10;else return false;a=16*a+b;
 }out[i]=(uint8_t)a;}return true;
}
static bool read_manifest(const char*path,const uint8_t expected[32],MarvelCookedBytes*out){
 size_t n=0;uint8_t got[32];void*b=dataReadFile(path,&n);
 if(!b||!n){free(b);return false;}marvel_source_sha256(b,n,got);
 if(memcmp(got,expected,32)){free(b);return false;}
 *out=(MarvelCookedBytes){b,n};return true;
}
static bool epoch(void*u,uint64_t g){
 MarvelProductFrontendDiscProvider*p=u;MarvelProductProcessCtor*c=p?p->process:NULL;
 return p&&p->prepared&&!p->failed&&p->source&&c&&c->prepared&&!c->failed&&c->source&&
    p->generation&&g==p->generation&&c->generation==g&&c->globals==p->globals&&c->boot==p->boot&&c->content&&
    c->source->owns_application(c->source->ctx,g,p->boot);
}
static bool global_active(MarvelProductFrontendDiscProvider*p){
 MarvelProductProcessCtor*c=p?p->process:NULL;
 return p&&epoch(p,p->generation)&&p->global_active&&p->global_manager&&c->context&&c->content_root&&
   !strcmp(c->content_root,"Content")&&c->asset_registry_lock&&c->content->prepared&&c->content->ops==&c->content_ops&&
   c->content->generation==p->generation&&marvel_product_context_state_owns_boot(&c->source_context_state,p->boot,p->globals);
}
static MarvelProductContentContext global_context(const MarvelProductFrontendDiscProvider*p){
 return (MarvelProductContentContext){.manager=p->global_manager,.global=true};
}
bool marvel_product_frontend_disc_lock(void*u){
 MarvelProductFrontendDiscProvider*p=u;return global_active(p)&&SDL_LockMutex(p->process->asset_registry_lock)==0;
}
bool marvel_product_frontend_disc_unlock(void*u){
 MarvelProductFrontendDiscProvider*p=u;return p&&p->process&&p->process->asset_registry_lock&&SDL_UnlockMutex(p->process->asset_registry_lock)==0;
}
static bool source_id(MarvelProductFrontendDiscProvider*p,uint64_t*out){
 if(!p||!out||*out||!p->process||!p->process->serial||!marvel_product_global_services_identity_begin(p->globals))return false;
 bool ok=*p->process->serial<UINT64_MAX;if(ok)*out=++*p->process->serial;
 return marvel_product_global_services_identity_end(p->globals)&&ok;
}
bool marvel_product_frontend_disc_activate_global(MarvelProductFrontendDiscProvider*p){
 if(!p||!epoch(p,p->generation)||p->global_active||p->global_manager||!p->globals->prepared||
    !marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT)||
    !p->process->context||!p->process->asset_registry_lock||p->process->thread!=SDL_ThreadID()||
    p->process->content->count||p->process->content->source_bytes||!source_id(p,&p->global_manager))return false;
 p->global_active=true;return global_active(p);
}
static bool loader(const MarvelProductFrontendDiscProvider*p){
 const MarvelStage01NativeBootLoadWorker*w=&p->boot->worker;
 return marvel_stage01_native_boot_load_on_worker((void*)w,w->worker,&w->request);
}
static MarvelProductFrontendDiscContext*context(MarvelProductFrontendDiscProvider*p,const MarvelProductContentContext*c){
 if(!p||!c||c->global)return NULL;
 for(size_t i=0;i<p->contexts_used;i++){MarvelProductFrontendDiscContext*r=p->contexts+i;if(r->allocated&&r->attached&&!r->retired&&same(r->source,*c))return r;}
 return NULL;
}
static bool record_live(MarvelProductFrontendDiscProvider*p,const MarvelProductFrontendDiscContext*r){
 const MarvelStage01NativeBootContextInfo*c=r?r->record:NULL;
 MarvelProductContextSnapshot s={0};
 return p&&r&&r->allocated&&r->attached&&!r->retired&&c&&
   marvel_product_context_state_read(&p->process->source_context_state,&s)&&s.context==r->source.context&&s.ticket==r->ticket&&
   s.actual_source_object==c->actual_source_object&&s.kind==c->kind&&c==p->boot->registry.current&&
   c->registered&&!c->retired&&c->id==r->source.context&&c->worker==r->worker&&c->ticket==r->ticket;
}
bool marvel_product_frontend_disc_create_context(void*u,const MarvelBootContextRequest*q){
 MarvelProductFrontendDiscProvider*p=u;
 if(!global_active(p)||!q||!q->ticket||!loader(p)||
    !marvel_stage01_native_boot_load_on_worker(&p->boot->worker,p->boot->worker.worker,q)||
    p->contexts_used>=sizeof p->contexts/sizeof p->contexts[0])return false;
 /* Allocate original ContentManager identity under the actual short global
  * identity lock BEFORE acquiring asset registry lock. Character preload
  * holds the shared dictionary/identity lock while resolving source art;
  * inverse nesting here could deadlock the genuine original worker. */
 uint64_t manager=0;if(!source_id(p,&manager)||!marvel_product_frontend_disc_lock(p))return false;
 bool ok=false;
 for(size_t i=0;i<p->contexts_used;i++)if(p->contexts[i].allocated&&!p->contexts[i].retired)goto done;
 MarvelProductFrontendDiscContext*r=p->contexts+p->contexts_used;
 if(r->allocated||r->source.manager)goto done;
 r->source.manager=manager;
 r->capacity=p->master.count;r->files=calloc(r->capacity,sizeof *r->files);
 if(!r->files){r->source.manager=0;goto done;}
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 /* At the real local ContentManager constructor, not during a future
    diagnostic's first lookup. No new static Monitor under asset lock. */
 if(!marvel_source_object_cache_construct(&r->typed_cache,manager,p->generation)){
  free(r->files);r->files=NULL;r->source.manager=0;goto done;
 }
#endif
 r->worker=p->boot->worker.worker;r->ticket=q->ticket;r->allocated=true;p->contexts_used++;ok=true;
done:return marvel_product_frontend_disc_unlock(p)&&ok;
}
static MarvelProductFrontendDiscContext*attach(MarvelProductFrontendDiscProvider*p){
 MarvelProductContextSnapshot s={0};
 if(!marvel_product_context_state_read(&p->process->source_context_state,&s)||!s.context||!s.ticket||!s.actual_source_object)return NULL;
 const MarvelStage01NativeBootContextInfo*c=p->boot->registry.current;
 if(!c||!c->registered||c->retired||c->id!=s.context||c->ticket!=s.ticket||c->actual_source_object!=s.actual_source_object)return NULL;
 for(size_t i=0;i<p->contexts_used;i++){
  MarvelProductFrontendDiscContext*r=p->contexts+i;
  if(!r->allocated||r->retired||r->ticket!=c->ticket||r->worker!=c->worker)continue;
  if(!r->attached){
   if(r->source.context||!marvel_stage01_native_boot_registry_owns_registered(&p->boot->registry,c->kind,c->id,c->ticket))return NULL;
   r->record=c;r->source.context=c->id;r->attached=true;
  }
  return record_live(p,r)?r:NULL;
 }
 return NULL;
}
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_product_frontend_disc_typed_cache(MarvelProductFrontendDiscProvider*p,MarvelProductContentContext c,MarvelSourceObjectCache**out){
 if(!global_active(p)||!out||*out||!c.manager)return false;
 MarvelSourceObjectCache*z=NULL;
 if(c.global){
  if(c.context||c.manager!=p->global_manager||p->process->typed_disc!=p)return false;
  z=&p->process->typed_global;
 }else{
  MarvelProductContentContext actual={0};
  if(!marvel_product_frontend_disc_read_context(p,&actual)||!same(c,actual)||!marvel_product_frontend_disc_lock(p))return false;
  MarvelProductFrontendDiscContext*r=context(p,&c);
  if(r&&record_live(p,r))z=&r->typed_cache;
  if(!marvel_product_frontend_disc_unlock(p))return false;
 }
 if(!z||!z->initialized||z->failed||z->manager!=c.manager||z->generation!=p->generation)return false;
 *out=z;return true;
}
bool marvel_product_frontend_disc_json_cache_miss(MarvelProductFrontendDiscProvider*p,MarvelProductContentContext c,MarvelCookedBytes key){
 MarvelSourceObjectCache*z=NULL;
 if(!key.data||!key.size||!marvel_product_frontend_disc_typed_cache(p,c,&z))return false;
 if(c.global)return marvel_product_process_global_json_cache_empty(p->process);
 if(!marvel_product_frontend_disc_lock(p))return false;
 MarvelProductFrontendDiscContext*r=context(p,&c);
 /* #9766 CLR null on actual local manager, no source local #9772
    ordinary occurrence; any future populated cache must be queried
    rather than pretending an empty local dictionary. */
 bool ok=r&&record_live(p,r)&& &r->typed_cache==z&&!r->compressed_json_cache;
 return marvel_product_frontend_disc_unlock(p)&&ok;
}
#endif
bool marvel_product_frontend_disc_read_context(void*u,MarvelProductContentContext*out){
 MarvelProductFrontendDiscProvider*p=u;if(!global_active(p)||!out||!marvel_product_frontend_disc_lock(p))return false;
 bool worker=loader(p),main=p->process->thread==SDL_ThreadID(),ok=false;
 bool global_worker=!worker&&!main&&p->source->owns_current_global_worker(p->source->ctx,p->generation);
 if(!worker&&!main&&!global_worker)goto done;
 /* Source get_CurrentContextInfo returns last registered ContextInfo,
  * not a special per-thread consumer. Actual loader registration can
  * precede manager.current; actual global-loading-thread affects the
  * later LoadContent selection rather than this source getter. */
 MarvelProductContextSnapshot s={0};
 if(!marvel_product_context_state_read(&p->process->source_context_state,&s))goto done;
 if(!s.context){*out=global_context(p);ok=true;goto done;}
 MarvelProductFrontendDiscContext*r=attach(p);
 if(!r||r->source.context!=s.context||(!worker&&!global_worker&&(!main||s.worker_alive||s.loading_state==0||!r->record->loaded)))goto done;
 *out=r->source;ok=true;
done:return marvel_product_frontend_disc_unlock(p)&&ok;
}
static bool owns_context(void*u,const MarvelProductContentContext*c){
 MarvelProductFrontendDiscProvider*p=u;if(!global_active(p)||!c)return false;
 if(c->global)return same(*c,global_context(p));
 return record_live(p,context(p,c));
}
static bool reached(void*u,MarvelProductResourceStep s){
 MarvelProductFrontendDiscProvider*p=u;return global_active(p)&&p->globals->frontend==p->frontend&&
   p->process->thread==SDL_ThreadID()&&marvel_product_global_services_resource_current(p->globals,s);
}
static const char*const early_menu_keys[]={"Menu/Project/SavingHUD","Menu/Project/Popup","Menu/Project/DLC","Menu/Project/MultiplayerDash"};
static bool early_stage(MarvelProductFrontendDiscProvider*p,MarvelProductEarlyMenuKind kind){
 if(!global_active(p)||kind>=MARVEL_EARLY_MENU_COUNT||p->process->thread!=SDL_ThreadID())return false;
 return marvel_product_global_services_step_current(p->globals,kind==MARVEL_EARLY_MENU_DLC?MARVEL_GLOBAL_DLC_INIT:MARVEL_GLOBAL_CONTEXT_MANAGER_INIT);
}
static bool early_context(MarvelProductFrontendDiscProvider*p,MarvelProductEarlyMenuKind kind,MarvelProductContextSnapshot*out){
 MarvelProductContentContext c;
 return early_stage(p,kind)&&marvel_product_frontend_disc_read_context(p,&c)&&same(c,global_context(p))&&
    marvel_product_context_state_read(&p->process->source_context_state,out)&&!out->context;
}
static bool early_source_live(MarvelProductFrontendDiscProvider*p,MarvelProductEarlyMenuKind kind){
 if(!p||kind>=MARVEL_EARLY_MENU_COUNT)return false;
 MarvelProductEarlyMenuRead*r=p->early_menu+kind;
 return r->identity&&r->manager==p->global_manager&&r->source.data&&r->source.size&&
    marvel_stage01_product_global_content_owns(p->process->content,key(early_menu_keys[kind]),r->source,p->generation);
}
bool marvel_product_frontend_disc_read_early_menu(MarvelProductFrontendDiscProvider*p,MarvelProductEarlyMenuKind kind,const char*k,uint64_t*out,MarvelCookedBytes*b){
 char n[192];MarvelProductContextSnapshot state={0};
 if(!p||!out||*out||!b||kind>=MARVEL_EARLY_MENU_COUNT||!normalize(key(k),n)||strcmp(n,early_menu_keys[kind])||
   !early_context(p,kind,&state)||p->early_menu[kind].identity||p->early_control||p->early_notification_item||p->early_pending[0])return false;
 uint64_t id=0;if(!source_id(p,&id)||!marvel_product_frontend_disc_lock(p))return false;
 bool ok=false;MarvelCookedBytes actual={0};
 if(p->early_menu[kind].identity||p->early_pending[0]||p->early_control)goto done;
 /* ContextManager.Init #20061 / MenuContext ctor #13895 default
  * source LoadContent; real current Global manager, no fake local owner. */
 memcpy(p->early_pending,n,strlen(n)+1);p->early_kind=kind;
 ok=marvel_stage01_product_global_content_read(p->process->content,key(n),256u*1024u,&actual);
 p->early_pending[0]=0;
 if(!ok||!marvel_stage01_product_global_content_owns(p->process->content,key(n),actual,p->generation)){ok=false;goto done;}
 p->early_menu[kind]=(MarvelProductEarlyMenuRead){.source=actual,.identity=id,.manager=p->global_manager};
 *out=id;*b=actual;
done:return marvel_product_frontend_disc_unlock(p)&&ok;
}
bool marvel_product_frontend_disc_bind_early_typed(MarvelProductFrontendDiscProvider*p,MarvelProductEarlyMenuKind kind,uint64_t id,const MarvelFrontendMenu*m){
 char n[192];MarvelProductContextSnapshot state={0};
 if(!p||!m||!m->count||!m->nodes||!m->fields||m->count>m->capacity||m->field_count>m->field_capacity||
   (!m->field_count&&!(kind==MARVEL_EARLY_MENU_DLC&&m->count==1&&m->roots==1&&
      marvel_cooked_string_equals(m->nodes[0].base.reader_name,"ParisSerializer.GroupControlReadWriter")))||
   kind>=MARVEL_EARLY_MENU_COUNT||!early_context(p,kind,&state)||!normalize(m->key,n)||strcmp(n,early_menu_keys[kind])||
   !early_source_live(p,kind))return false;
 MarvelProductEarlyMenuRead*r=p->early_menu+kind;
 if(r->identity!=id||!span(r->source,m->source)||(r->typed&&r->typed!=m))return false;
 r->typed=m;return true;
}
bool marvel_product_frontend_disc_begin_early_control(MarvelProductFrontendDiscProvider*p,MarvelProductEarlyMenuKind kind,const MarvelNativeMenuControl*c){
 MarvelProductContextSnapshot state={0};
 if(!p||p->early_control||p->early_notification_item||p->early_pending[0]||kind>=MARVEL_EARLY_MENU_COUNT||!early_context(p,kind,&state)||
    !early_source_live(p,kind)||!c||!c->live||!c->id||!c->menu||!c->typed||p->early_menu[kind].typed!=c->typed||
    c->ordinal>=c->typed->count||c->source!=c->typed->nodes+c->ordinal)return false;
 p->early_kind=kind;p->early_control=c;return true;
}
bool marvel_product_frontend_disc_end_early_control(MarvelProductFrontendDiscProvider*p,const MarvelNativeMenuControl*c){
 if(!p||!c||c!=p->early_control||p->early_pending[0]||!early_stage(p,p->early_kind))return false;
 p->early_control=NULL;return true;
}
static bool control_key(MarvelProductFrontendDiscProvider*p,const MarvelNativeMenuControl*c,MarvelCookedBytes k,bool raw){
 if(!p||!c||!c->typed||c->ordinal>=c->typed->count||c->source!=c->typed->nodes+c->ordinal)return false;
 static const char*const anim[]={"AnimationPath","CursorAnim","OffCursorAnim","ScrollArrowAnimationPath"};
 static const char*const tex[]={"TexturePath","BoxTexturePath","MoreArrowPath","ScrollArrowPath","ScrollThumbPath"};
 const char*const*names=raw?tex:anim;size_t n=raw?sizeof tex/sizeof tex[0]:sizeof anim/sizeof anim[0];
 char expected[192],actual[192];
 if(!normalize(k,expected))return false;
 /* Source SelectionMenuControl ctor always reads actual Engine.GameCursor
  * before the serialized CursorAnim replacement. Same original typed
  * EngineSettings occurrence, not an arbitrary resource alias. */
 if(!raw&&marvel_cooked_string_equals(c->source->base.reader_name,"ParisSerializer.GameSelectionMenuControlReadWriter")){
  MarvelCookedBytes cursor={0},field={0};
  if(marvel_cooked_boot_engine_cursor(p->globals->engine,&cursor,&field)&&cursor.size&&normalize(cursor,actual)&&!strcmp(expected,actual))return true;
 }
 for(size_t i=0;i<n;i++){
  const MarvelFrontendField*f=marvel_cooked_frontend_field(c->typed,c->ordinal,names[i]);
  if(f&&f->kind==MARVEL_FRONTEND_STRING&&f->value.text.size&&normalize(f->value.text,actual)&&!strcmp(expected,actual))return true;
 }
 return false;
}
/* MultiplayerDash.Init original mnuInvites dynamic constructor,
 * distinct from authored InviteNotif AnimatedObjectControl source. */
static bool early_dash_notification_live(MarvelProductFrontendDiscProvider*p,const MarvelProductNativeOverlayBoot*b,const MarvelProductMultiDashOwner*d,const MarvelProductDashItem*i){
 MarvelProductContextSnapshot snap={0};
 if(!p||!b||!d||!i||!b->prepared||b->failed||b->disc!=p||b->globals!=p->globals||
    b->process!=p->process||b->dash!=d||d->tree!=&b->dash_tree.tree||
    b->dash_tree.content!=p->early_menu[MARVEL_EARLY_MENU_MULTIDASH].identity||
    b->dash_tree.context!=d->context||!d->ops||d->ops->ctx!=b||
    !early_context(p,MARVEL_EARLY_MENU_MULTIDASH,&snap)||
    !early_source_live(p,MARVEL_EARLY_MENU_MULTIDASH)||!d->prepared||d->initialized||d->failed||
    !d->ops||!d->tree||!d->tree->live||d->tree->failed||!d->main||!d->main->live||
    d->tree->typed!=p->early_menu[MARVEL_EARLY_MENU_MULTIDASH].typed||
    d->tree->content_owner!=p->early_menu[MARVEL_EARLY_MENU_MULTIDASH].identity||
    !d->ops->owns_actual_context(d->ops->ctx,d->context,d->tree)||
    !d->ops->owns_base_menu_init(d->ops->ctx,d->context,d->tree))return false;
 return d->notification_ctor_live==i&&d->count==3&&i==d->items+d->count&&i->id&&
    i->notification&&i->has_notification&&i->control==d->main->id&&i->source_index==1&&i->loc&&!strcmp(i->loc,"mnuInvites");
}
bool marvel_product_frontend_disc_begin_early_dash_notification(MarvelProductFrontendDiscProvider*p,const MarvelProductNativeOverlayBoot*b,const MarvelProductMultiDashOwner*d,const MarvelProductDashItem*i){
 if(!early_dash_notification_live(p,b,d,i)||p->early_control||p->early_pending[0]||
    p->early_notification_root||p->early_notification_dash||p->early_notification_item)return false;
 p->early_kind=MARVEL_EARLY_MENU_MULTIDASH;p->early_notification_root=b;p->early_notification_dash=d;p->early_notification_item=i;return true;
}
bool marvel_product_frontend_disc_end_early_dash_notification(MarvelProductFrontendDiscProvider*p,const MarvelProductDashItem*i){
 if(!p||p->early_notification_item!=i||!early_dash_notification_live(p,p->early_notification_root,p->early_notification_dash,i)||
    p->early_control||p->early_pending[0])return false;
 p->early_notification_root=NULL;p->early_notification_dash=NULL;p->early_notification_item=NULL;return true;
}
static bool early_control_key(MarvelProductFrontendDiscProvider*p,MarvelCookedBytes k,bool raw){
 if(!p||!p->process||p->process->thread!=SDL_ThreadID()||!early_stage(p,p->early_kind))return false;
 if(p->early_notification_item){
  char n[192];return !raw&&!p->early_control&&early_dash_notification_live(p,p->early_notification_root,p->early_notification_dash,p->early_notification_item)&&
    normalize(k,n)&&!strcmp(n,"Animations/Menu/Common/Notification/Notification");
 }
 return p->early_control&&early_source_live(p,p->early_kind)&&
   p->early_control->typed==p->early_menu[p->early_kind].typed&&control_key(p,p->early_control,k,raw);
}
static bool registered_raw_pending(MarvelProductFrontendDiscProvider*,const MarvelProductContentContext*,MarvelCookedBytes);
bool marvel_product_frontend_disc_owns_early_global_load(MarvelProductFrontendDiscProvider*p,uint64_t g,MarvelCookedBytes k){
 char n[192];return p&&g==p->generation&&p->early_pending[0]&&early_stage(p,p->early_kind)&&normalize(k,n)&&!strcmp(p->early_pending,n);
}
bool marvel_product_frontend_disc_owns_early_raw(void*u,const MarvelProductContentContext*c,MarvelCookedBytes k){
 MarvelProductFrontendDiscProvider*p=u;MarvelProductContextSnapshot state={0};
 return p&&c&&same(*c,global_context(p))&&((early_context(p,p->early_kind,&state)&&early_control_key(p,k,true))||registered_raw_pending(p,c,k));
}
static bool early_anim_route(MarvelProductFrontendDiscProvider*p,const MarvelProductContentContext*c,MarvelCookedBytes k,MarvelProductFrontendLoadRoute*out){
 MarvelProductContextSnapshot state={0};
 if(!p||!c||!out||!same(*c,global_context(p))||!early_context(p,p->early_kind,&state)||!early_control_key(p,k,false))return false;
 /* Actual ContextManager constructor initializes empty preloaded names
  * dictionary; later source replacement not reached here. Default overload
  * passes live source UseGlobal; no local ContextInfo exists. */
 *out=(MarvelProductFrontendLoadRoute){.force_global=state.use_global_content,.use_global=state.use_global_content,
   .uses_default_overload=true,.preloaded_names_present=true};return true;
}
static bool font_key_kind(const char*k,MarvelFrontendFontSourceKind kind){
 if(kind==MARVEL_FONT_SOURCE_LIST_FORCE_GLOBAL)return !strcmp(k,"Global/Fonts");
 if(kind!=MARVEL_FONT_SOURCE_GAME_DEFAULT&&kind!=MARVEL_FONT_SOURCE_TEXTURE_DEFAULT)return false;
 return !strncmp(k,"Fonts/",6)&&k[6];
}
static bool font_context(MarvelProductFrontendDiscProvider*p,MarvelProductContextSnapshot*out){
 /* Original FontList.Get LoadContent explicit (true,false) #16144;
  * GameFontInfo #16106 and ReloadableTexture #15450 use default overload
  * #20057. At actual StartInit Renderer.LoadFonts there is no registered
  * local source ContextInfo: both routes select the real Global manager,
  * irrespective of the independently observed live UseGlobal flag. */
 MarvelProductContentContext actual;
 return reached(p,MARVEL_PRODUCT_RESOURCE_RENDERER_LOAD_FONTS)&&
   marvel_product_frontend_disc_read_context(p,&actual)&&same(actual,global_context(p))&&
   marvel_product_context_state_read(&p->process->source_context_state,out)&&!out->context;
}
static bool font_begin(void*u,MarvelCookedBytes k,MarvelFrontendFontSourceKind kind,uint64_t generation,uint64_t*out){
 MarvelProductFrontendDiscProvider*p=u;char n[192];MarvelProductContextSnapshot state={0};
 if(!p||!out||*out||generation!=p->generation||!normalize(k,n)||!font_key_kind(n,kind)||
   !font_context(p,&state)||!marvel_product_frontend_disc_lock(p))return false;
 bool ok=false;
 if(p->font_pending.key[0]||p->font_count>=sizeof p->font_files/sizeof p->font_files[0]||
     (!p->font_count)!=(kind==MARVEL_FONT_SOURCE_LIST_FORCE_GLOBAL))goto done;
 for(size_t i=0;i<p->font_count;i++)if(!strcmp(p->font_files[i].key,n))goto done;
 p->font_pending=(MarvelProductFontReadOccurrence){.manager=p->global_manager,.generation=generation,.kind=kind,.default_use_global=state.use_global_content};
 memcpy(p->font_pending.key,n,strlen(n)+1);*out=p->global_manager;ok=true;
done:return marvel_product_frontend_disc_unlock(p)&&ok;
}
static bool font_accept(void*u,MarvelCookedBytes k,MarvelFrontendFontSourceKind kind,uint64_t generation,uint64_t manager,MarvelCookedBytes actual){
 MarvelProductFrontendDiscProvider*p=u;char n[192];MarvelProductContextSnapshot state={0};
 if(!p||!actual.data||!actual.size||!normalize(k,n)||!font_key_kind(n,kind)||generation!=p->generation||
   manager!=p->global_manager||!font_context(p,&state)||!marvel_product_frontend_disc_lock(p))return false;
 bool ok=false;MarvelProductFontReadOccurrence*q=&p->font_pending;
 if(q->accepted||strcmp(q->key,n)||q->kind!=kind||q->generation!=generation||q->manager!=manager||
   p->font_count>=sizeof p->font_files/sizeof p->font_files[0])goto done;
 /* This is the actual file loader's source byte occurrence; its exact
  * compact typed GameFont and original page-backed native owner validates
  * the independent MFNB separately. Keep only the compact native source
  * owner plus this occurrence receipt, not a duplicate entire font cache. */
 marvel_source_sha256(actual.data,actual.size,q->sha);q->extent=actual.size;q->accepted=true;
 p->font_files[p->font_count++]=*q;memset(q,0,sizeof *q);ok=true;
done:return marvel_product_frontend_disc_unlock(p)&&ok;
}
static bool font_owns(void*u,MarvelCookedBytes k,MarvelFrontendFontSourceKind kind,uint64_t generation,uint64_t manager,const uint8_t sha[32],size_t extent){
 MarvelProductFrontendDiscProvider*p=u;char n[192];
 if(!p||!sha||!extent||generation!=p->generation||manager!=p->global_manager||!normalize(k,n)||
   !font_key_kind(n,kind)||!global_active(p)||!marvel_product_frontend_disc_lock(p))return false;
 bool ok=false;
 for(size_t i=0;i<p->font_count;i++){const MarvelProductFontReadOccurrence*r=p->font_files+i;
  if(strcmp(r->key,n))continue;
  ok=r->accepted&&r->kind==kind&&r->manager==manager&&r->generation==generation&&r->extent==extent&&!memcmp(r->sha,sha,32);
  break;
 }
 return marvel_product_frontend_disc_unlock(p)&&ok;
}
static bool read_cooked(void*u,const char*k,MarvelCookedBytes*out,uint64_t*g){
 MarvelProductFrontendDiscProvider*p=u;
 if(!out||!g||!k||!reached(p,MARVEL_PRODUCT_RESOURCE_LOC_INIT)||!marvel_product_frontend_disc_lock(p))return false;
 bool actual=false;for(size_t i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++)if(!strcmp(k,marvel_original_loc_languages[i].source_key))actual=true;
 bool ok=actual&&marvel_stage01_product_global_content_read(p->process->content,key(k),2u*1024u*1024u,out)&&
    marvel_stage01_product_global_content_owns(p->process->content,key(k),*out,p->generation);
 if(ok)*g=p->generation;return marvel_product_frontend_disc_unlock(p)&&ok;
}
static bool owns_cooked(void*u,const char*k,MarvelCookedBytes b,uint64_t g){
 MarvelProductFrontendDiscProvider*p=u;if(!global_active(p)||g!=p->generation||!k||!marvel_product_frontend_disc_lock(p))return false;
 bool ok=marvel_stage01_product_global_content_owns(p->process->content,key(k),b,g);return marvel_product_frontend_disc_unlock(p)&&ok;
}
static bool read_locale(void*u,MarvelCookedBytes*out){
 MarvelProductFrontendDiscProvider*p=u;ULONG type=0,value=0,bytes=0;
 if(!out||!reached(p,MARVEL_PRODUCT_RESOURCE_LOC_INIT)||
    !NT_SUCCESS(ExQueryNonVolatileSetting(XC_LANGUAGE,&type,&value,sizeof value,&bytes))||bytes!=sizeof value)return false;
 static const char*const labels[]={"","en","ja","de","fr","sp","it","kr","zh-hant","pt-br"};
 *out=key(value<sizeof labels/sizeof labels[0]?labels[value]:"");return true;
}
static bool lang_change(void*u,int n){MarvelProductFrontendDiscProvider*p=u;return global_active(p)&&p->source->owns_actual_language_change(p->source->ctx,n);}
static bool japanese(void*u,bool value){MarvelProductFrontendDiscProvider*p=u;return global_active(p)&&p->source->set_actual_japanese(p->source->ctx,value);}
static bool lang_notice(void*u){MarvelProductFrontendDiscProvider*p=u;return global_active(p)&&p->source->send_actual_language_changed(p->source->ctx);}
static bool owns_manifest(void*u,const MarvelRetainedAnimOwner*m,uint64_t g){
 MarvelProductFrontendDiscProvider*p=u;return epoch(p,g)&&m==&p->master&&m->accepted_manifest&&m->count==100;
}
static MarvelRetainedAnimAsset*asset(MarvelProductFrontendDiscProvider*p,const char*n){
 for(size_t i=0;i<p->master.count;i++)if(!strcmp(n,p->master.assets[i].source_key))return p->master.assets+i;
 return NULL;
}
static MarvelProductFrontendDiscFile*file(MarvelProductFrontendDiscContext*c,const char*n){
 for(size_t i=0;i<c->count;i++)if(!strcmp(n,c->files[i].key))return c->files+i;return NULL;
}
static bool local_read(MarvelProductFrontendDiscContext*c,const char*n,MarvelCookedBytes*out){
 MarvelProductFrontendDiscFile*f=file(c,n);if(f){*out=f->decoded;return true;}
 if(c->count>=c->capacity)return false;
 size_t cap=512u*1024u;uint8_t*b=malloc(cap);if(!b)return false;
 char path[512];uint8_t window[4096];MarvelCookedBytes v={0};
 MarvelXboxOwnedFiles native={.compressed_limit=cap};MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&native);
 if(marvel_cooked_open_typed(key(n),&ops,path,sizeof path,b,cap,window,sizeof window,&v)!=MARVEL_COOKED_CONTENT_OK||!v.size||v.data!=b){free(b);return false;}
 uint8_t*q=realloc(b,v.size);if(q)v.data=q;
 f=c->files+c->count++;memcpy(f->key,n,strlen(n)+1);f->decoded=v;*out=v;return true;
}
static bool owns_anim(void*u,const MarvelProductAnimatorSource*s){
 MarvelProductFrontendDiscProvider*p=u;char n[192];
 if(!global_active(p)||!s||!normalize(s->key,n)||!asset(p,n)||s->source_generation!=p->generation||!marvel_product_frontend_disc_lock(p))return false;
 bool ok=false;
 if(s->owner.global)ok=same(s->owner,global_context(p))&&marvel_stage01_product_global_content_owns(p->process->content,key(n),s->decoded,s->source_generation);
 else {MarvelProductFrontendDiscContext*c=context(p,&s->owner);MarvelProductFrontendDiscFile*f=c?file(c,n):NULL;ok=record_live(p,c)&&f&&span(f->decoded,s->decoded);}
 return marvel_product_frontend_disc_unlock(p)&&ok;
}
static bool global_loaded(MarvelProductFrontendDiscProvider*p,const char*n,bool*out){
 MarvelStage01ProductGlobalContent*c=p->process->content;
 if(!c||!c->lock||!out||SDL_LockMutex(c->lock))return false;
 bool found=false;for(size_t i=0;i<c->count;i++)if(!strcmp(n,c->files[i].key)){found=true;break;}
 *out=found;return SDL_UnlockMutex(c->lock)==0;
}
static const char main_key[]="Menu/Project/MainMenu";
static bool main_context_live(MarvelProductFrontendDiscProvider*p,uint64_t id,uint64_t ticket,MarvelProductContentContext*out,MarvelProductContextSnapshot*ss){
 if(!p||!id||!ticket||!out||!ss||!global_active(p)||
   !marvel_product_frontend_disc_read_context(p,out)||out->global||out->context!=id||
   !marvel_product_context_state_read(&p->process->source_context_state,ss)||ss->context!=id||ss->ticket!=ticket||
   ss->kind!=MARVEL_BOOT_MAIN)return false;
 MarvelProductFrontendDiscContext*c=context(p,out);
 return c&&c->ticket==ticket&&record_live(p,c);
}
static bool main_context(MarvelProductFrontendDiscProvider*p,uint64_t id,uint64_t ticket,MarvelProductContentContext*out,MarvelProductContextSnapshot*ss){
 return loader(p)&&main_context_live(p,id,ticket,out,ss)&&ss->worker_alive;
}
static bool main_source_live(MarvelProductFrontendDiscProvider*p){
 if(!p)return false;
 MarvelProductRegisteredMainMenu*m=&p->main_menu;MarvelProductContentContext c;MarvelProductContextSnapshot s={0};
 if(!m->identity||!m->source.data||!m->source.size||!main_context_live(p,m->consumer.context,m->ticket,&c,&s)||!same(c,m->consumer))return false;
 if(m->owner.global)return same(m->owner,global_context(p))&&marvel_stage01_product_global_content_owns(p->process->content,key(main_key),m->source,p->generation);
 MarvelProductFrontendDiscContext*r=context(p,&m->owner);MarvelProductFrontendDiscFile*f=r?file(r,main_key):NULL;
 return record_live(p,r)&&f&&span(f->decoded,m->source);
}
static bool main_select(MarvelProductFrontendDiscProvider*p,const MarvelProductContentContext*c,const MarvelProductContextSnapshot*s,const char*n,MarvelProductContentContext*out){
 bool loaded=false;
 /* Actual ContextManager ctor has empty names dictionary, source
  * PreloadedGlobalAssets list is empty; original #20055 checks global
  * cache IsAssetLoaded and the live default overload UseGlobal. This
  * is actual context loader, not the global preload worker. */
 if(!p||!c||!s||!n||!out||!global_loaded(p,n,&loaded))return false;
 *out=(s->use_global_content||loaded)?global_context(p):*c;return true;
}
bool marvel_product_frontend_disc_owns_registered_global_load(MarvelProductFrontendDiscProvider*p,uint64_t g,MarvelCookedBytes k){
 char n[192];MarvelProductContentContext c;MarvelProductContextSnapshot s={0};MarvelProductRegisteredMainMenu*m=p?&p->main_menu:NULL;
 return p&&m&&g==p->generation&&m->pending[0]&&normalize(k,n)&&!strcmp(n,m->pending)&&
   main_context(p,m->consumer.context,m->ticket,&c,&s)&&same(c,m->consumer);
}
bool marvel_product_frontend_disc_read_registered_main_menu(MarvelProductFrontendDiscProvider*p,uint64_t id,uint64_t ticket,const char*k,uint64_t*out,MarvelCookedBytes*b){
 MarvelProductContentContext c,target;MarvelProductContextSnapshot s={0};char n[192];uint64_t content=0;
 if(!p||!k||!out||*out||!b||p->main_menu.identity||p->main_menu.consumer.context||
    !normalize(key(k),n)||strcmp(n,main_key)||!main_context(p,id,ticket,&c,&s)||!source_id(p,&content)||
    !marvel_product_frontend_disc_lock(p))return false;
 bool ok=false;MarvelCookedBytes actual={0};MarvelProductRegisteredMainMenu*m=&p->main_menu;
 if(m->identity||m->pending[0]||!main_select(p,&c,&s,n,&target))goto done;
 m->consumer=c;m->ticket=ticket;m->owner=target;
 if(target.global){
  memcpy(m->pending,n,strlen(n)+1);
  ok=marvel_stage01_product_global_content_read(p->process->content,key(n),512u*1024u,&actual);
  m->pending[0]=0;
  if(!ok||!marvel_stage01_product_global_content_owns(p->process->content,key(n),actual,p->generation)){ok=false;goto done;}
 }else{
  MarvelProductFrontendDiscContext*r=context(p,&target);
  if(!record_live(p,r)||!local_read(r,n,&actual))goto done;
 }
 m->source=actual;m->identity=content;*out=content;*b=actual;ok=true;
done:if(!ok)memset(m,0,sizeof *m);return marvel_product_frontend_disc_unlock(p)&&ok;
}
bool marvel_product_frontend_disc_bind_registered_main_typed(MarvelProductFrontendDiscProvider*p,uint64_t id,uint64_t ticket,uint64_t content,const MarvelFrontendMenu*m){
 char n[192];if(!p||!loader(p)||!m||!m->count||!m->field_count||!m->nodes||!m->fields||m->count>m->capacity||m->field_count>m->field_capacity||
   !main_source_live(p)||p->main_menu.consumer.context!=id||p->main_menu.ticket!=ticket||p->main_menu.identity!=content||
   !normalize(m->key,n)||strcmp(n,main_key)||!span(m->source,p->main_menu.source)||(p->main_menu.typed&&p->main_menu.typed!=m))return false;
 p->main_menu.typed=m;return true;
}
bool marvel_product_frontend_disc_owns_registered_main_menu(MarvelProductFrontendDiscProvider*p,uint64_t id,uint64_t ticket,uint64_t content,const MarvelFrontendMenu*m){
 return p&&m&&main_source_live(p)&&p->main_menu.consumer.context==id&&p->main_menu.ticket==ticket&&p->main_menu.identity==content&&p->main_menu.typed==m&&span(m->source,p->main_menu.source);
}
bool marvel_product_frontend_disc_begin_registered_main_control(MarvelProductFrontendDiscProvider*p,uint64_t id,uint64_t ticket,const MarvelNativeMenuControl*c){
 if(!p||!loader(p)||!main_source_live(p)||p->main_menu.consumer.context!=id||p->main_menu.ticket!=ticket||p->main_menu.control||p->main_menu.notification_item||p->main_menu.pending[0]||p->main_menu.raw_pending[0]||
    !c||!c->live||!c->id||!c->menu||c->typed!=p->main_menu.typed||c->ordinal>=c->typed->count||
    c->source!=c->typed->nodes+c->ordinal)return false;
 p->main_menu.control=c;return true;
}
bool marvel_product_frontend_disc_end_registered_main_control(MarvelProductFrontendDiscProvider*p,const MarvelNativeMenuControl*c){
 if(!p||!c||p->main_menu.control!=c||p->main_menu.pending[0]||p->main_menu.raw_pending[0]||!main_source_live(p))return false;
 p->main_menu.control=NULL;return true;
}
/* Actual dynamic NotificationSelectionItem constructor source visit,
 * distinct from deserializing a typed menu control. */
static bool main_notification_live(MarvelProductFrontendDiscProvider*p,const MarvelProductMainMenuInit*m,const MarvelProductMainMenuItem*i){
 if(!p||!m||!i||!loader(p)||!main_source_live(p)||!p->boot||!p->boot->registry.current||
    m->context!=p->main_menu.consumer.context||!m->prepared||m->initialized||m->failed||
    m->notification_ctor_live!=i||m->count>=MARVEL_MAIN_DYNAMIC_ITEMS||i!=m->items+m->count||
    !i->id||!i->loc||i->type!=MARVEL_MAIN_NOTIFICATION_ITEM||!i->has_notification)return false;
 MarvelProductContentContext c;MarvelProductContextSnapshot snap={0};
 if(!main_context(p,m->context,p->main_menu.ticket,&c,&snap)||!snap.actual_source_object||
    p->boot->registry.current->actual_source_object!=snap.actual_source_object)return false;
 const MarvelProductMainBootOwner*b=snap.actual_source_object;
 if(m!=&b->main||b->context!=m->context||b->ticket!=p->main_menu.ticket||!b->menu.initialized||
    b->entered||m->tree!=&b->tree||b->tree.typed!=p->main_menu.typed||!m->main_selection||!m->extras_selection)return false;
 return (i->control==m->main_selection->id&&i->source_index==2&&!strcmp(i->loc,"mnuExtras"))||
    (i->control==m->extras_selection->id&&((i->source_index==1&&!strcmp(i->loc,"mnuCosmicVault"))||
                                          (i->source_index==2&&!strcmp(i->loc,"mnuCorpsFiles"))));
}
bool marvel_product_frontend_disc_begin_registered_main_notification(MarvelProductFrontendDiscProvider*p,const MarvelProductMainMenuInit*m,const MarvelProductMainMenuItem*i){
 if(!main_notification_live(p,m,i)||p->main_menu.control||p->main_menu.notification_main||p->main_menu.notification_item||
    p->main_menu.pending[0]||p->main_menu.raw_pending[0])return false;
 p->main_menu.notification_main=m;p->main_menu.notification_item=i;return true;
}
bool marvel_product_frontend_disc_end_registered_main_notification(MarvelProductFrontendDiscProvider*p,const MarvelProductMainMenuItem*i){
 if(!p||p->main_menu.notification_item!=i||!main_notification_live(p,p->main_menu.notification_main,i)||
    p->main_menu.control||p->main_menu.pending[0]||p->main_menu.raw_pending[0])return false;
 p->main_menu.notification_main=NULL;p->main_menu.notification_item=NULL;return true;
}
static bool main_control_key(MarvelProductFrontendDiscProvider*p,MarvelCookedBytes k,bool raw){
 if(!p||!loader(p))return false;
 if(p->main_menu.notification_item){
  char n[192];return !raw&&!p->main_menu.control&&main_notification_live(p,p->main_menu.notification_main,p->main_menu.notification_item)&&
    normalize(k,n)&&!strcmp(n,"Animations/Menu/Common/Notification/Notification");
 }
 return p->main_menu.control&&main_source_live(p)&&p->main_menu.control->typed==p->main_menu.typed&&control_key(p,p->main_menu.control,k,raw);
}
static bool main_anim_route(MarvelProductFrontendDiscProvider*p,const MarvelProductContentContext*c,MarvelCookedBytes k,MarvelProductFrontendLoadRoute*out){
 MarvelProductContextSnapshot s={0};MarvelProductContentContext actual;
 if(!p||!c||!out||!main_control_key(p,k,false)||!same(*c,p->main_menu.consumer)||
    !main_context(p,c->context,p->main_menu.ticket,&actual,&s))return false;
 *out=(MarvelProductFrontendLoadRoute){.force_global=s.use_global_content,.use_global=s.use_global_content,.uses_default_overload=true,.preloaded_names_present=true};return true;
}
static bool registered_raw_pending(MarvelProductFrontendDiscProvider*p,const MarvelProductContentContext*c,MarvelCookedBytes k){
 char n[192];return p&&c&&same(*c,global_context(p))&&p->main_menu.raw_pending[0]&&normalize(k,n)&&
    !strcmp(n,p->main_menu.raw_pending)&&main_control_key(p,k,true);
}
bool marvel_product_frontend_disc_load_registered_main_texture(MarvelProductFrontendDiscProvider*p,MarvelProductMenuTextureContent*local,MarvelProductMenuTextureContent*global,MarvelCookedBytes k,const MarvelNativeControllerTexture**out){
 MarvelProductContentContext c;MarvelProductContextSnapshot s={0};char n[192];
 if(!p||!out||!local||!global||!global->global_lifetime||local->global_lifetime||local->global!=p->frontend||global->global!=p->frontend||
    !main_control_key(p,k,true)||!main_context(p,p->main_menu.consumer.context,p->main_menu.ticket,&c,&s)||
    !same(c,local->context)||!same(global_context(p),global->context)||!normalize(k,n)||!marvel_product_frontend_disc_lock(p))return false;
 bool ok=false;const MarvelNativeControllerTexture*t=marvel_native_menu_texture_find(&global->textures,k);
 if(!t||p->main_menu.raw_pending[0])goto done;
 bool global_loaded=t->live;
 if(global_loaded&&!marvel_native_menu_texture_owns(&global->textures,&global->raw.content,t))goto done;
 if(s.use_global_content||global_loaded){
  memcpy(p->main_menu.raw_pending,n,strlen(n)+1);
  ok=marvel_product_menu_texture_load(global,k,out);p->main_menu.raw_pending[0]=0;
 }else ok=marvel_product_menu_texture_load(local,k,out);
done:return marvel_product_frontend_disc_unlock(p)&&ok;
}
static bool completed(void*,uint64_t);
static bool retired(void*,const MarvelProductContentContext*,const MarvelRetainedAnimAsset*);
static bool logo_context(MarvelProductFrontendDiscProvider*p,uint64_t id,uint64_t ticket,MarvelProductContentContext*out,MarvelProductContextSnapshot*s){
 if(!p||!id||!ticket||!out||!s||!global_active(p)||!marvel_product_frontend_disc_read_context(p,out)||out->global||out->context!=id||
   !marvel_product_context_state_read(&p->process->source_context_state,s)||s->context!=id||s->ticket!=ticket||s->kind!=MARVEL_BOOT_LOGO)return false;
 MarvelProductFrontendDiscContext*r=context(p,out);return r&&r->ticket==ticket&&record_live(p,r);
}
static bool logo_live(MarvelProductFrontendDiscProvider*p){
 MarvelProductContentContext c;MarvelProductContextSnapshot s={0};
 return p&&p->logo_source.prepared&&logo_context(p,p->logo_source.consumer.context,p->logo_source.ticket,&c,&s)&&same(c,p->logo_source.consumer);
}
static bool logo_begin(void*u,uint64_t id,const MarvelSourceLogoInfo*l,unsigned ordinal){
 MarvelProductFrontendDiscProvider*p=u;MarvelProductRegisteredLogoContent*z=p?&p->logo_source:NULL;
 if(!z||!logo_live(p)||z->consumer.context!=id||z->inflight||ordinal!=z->next||ordinal>=3||l!=marvel_source_original_logos+ordinal||
    !marvel_product_frontend_disc_lock(p))return false;
 z->inflight=l;return true;
}
static bool logo_end(void*u,uint64_t id,const MarvelSourceLogoInfo*l,unsigned ordinal,bool success){
 MarvelProductFrontendDiscProvider*p=u;MarvelProductRegisteredLogoContent*z=p?&p->logo_source:NULL;
 if(!z||z->inflight!=l)return false;
 bool ok=logo_live(p)&&z->consumer.context==id&&ordinal==z->next&&!z->global_pending[0];
 z->inflight=NULL;if(ok&&success)++z->next;
 return marvel_product_frontend_disc_unlock(p)&&ok;
}
static bool logo_key(MarvelProductFrontendDiscProvider*p,MarvelCookedBytes k,bool animated){
 char n[192],wanted[192];return logo_live(p)&&p->logo_source.inflight&&p->logo_source.inflight->animated==animated&&
    normalize(k,n)&&normalize(key(p->logo_source.inflight->path),wanted)&&!strcmp(n,wanted);
}
static bool logo_route(MarvelProductFrontendDiscProvider*p,const MarvelProductContentContext*c,MarvelCookedBytes k,MarvelProductFrontendLoadRoute*out){
 MarvelProductContextSnapshot s={0};MarvelProductContentContext actual;
 if(!p||!c||!out||!logo_key(p,k,true)||!same(*c,p->logo_source.consumer)||
   !logo_context(p,c->context,p->logo_source.ticket,&actual,&s))return false;
 /* Animator2d.Load #16991 -> LoadReloadableAsset #20058 with actual
  * source UseGlobalContentManager and no force reload. */
 *out=(MarvelProductFrontendLoadRoute){.force_global=s.use_global_content,.use_global=s.use_global_content,.uses_default_overload=true,.preloaded_names_present=true};return true;
}
bool marvel_product_frontend_disc_owns_logo_global_load(MarvelProductFrontendDiscProvider*p,uint64_t g,MarvelCookedBytes k){
 char n[192];return p&&g==p->generation&&p->logo_source.global_pending[0]&&normalize(k,n)&&
   !strcmp(n,p->logo_source.global_pending)&&logo_key(p,k,true);
}
static bool logo_acquire(void*u,MarvelCookedBytes k,MarvelFrontendAnimLease*out){
 MarvelProductFrontendDiscProvider*p=u;return logo_key(p,k,true)&&marvel_product_frontend_anim_acquire(p->frontend,k,(MarvelCookedBytes){0},0,out);
}
static bool logo_owns(void*u,MarvelCookedBytes k,const MarvelFrontendAnimLease*l){
 MarvelProductFrontendDiscProvider*p=u;return logo_live(p)&&marvel_product_frontend_anim_owns(p->frontend,k,l);
}
static bool logo_clip(void*u,const MarvelFrontendAnimLease*l,unsigned clip){
 MarvelProductFrontendDiscProvider*p=u;return logo_live(p)&&clip==0&&marvel_product_frontend_anim_prepare_clip(p->frontend,l,clip);
}
static bool logo_release(void*u,const MarvelFrontendAnimLease*l){
 MarvelProductFrontendDiscProvider*p=u;return logo_live(p)&&marvel_product_frontend_anim_release(p->frontend,l);
}
static bool logo_raw_owns(void*u,const char*k,MarvelCookedBytes b,uint64_t g){
 MarvelProductFrontendDiscProvider*p=u;MarvelProductRegisteredLogoContent*z=p?&p->logo_source:NULL;
 if(!z||!global_active(p)||!k||strcmp(k,MARVEL_ORIGINAL_FMOD_LOGO_KEY)||g!=p->generation||!span(z->raw,b))return false;
 if(z->static_owner.global)return same(z->static_owner,global_context(p));
 return logo_live(p)&&same(z->static_owner,z->consumer);
}
static bool logo_raw_read(void*u,const char*k,MarvelCookedBytes*out,uint64_t*g){
 MarvelProductFrontendDiscProvider*p=u;MarvelProductContextSnapshot s={0};MarvelProductContentContext c;
 if(!p||!k||strcmp(k,MARVEL_ORIGINAL_FMOD_LOGO_KEY)||!out||!g||!logo_key(p,key(k),false)||
   !logo_context(p,p->logo_source.consumer.context,p->logo_source.ticket,&c,&s)||!marvel_product_frontend_disc_lock(p))return false;
 MarvelProductRegisteredLogoContent*z=&p->logo_source;bool ok=false;
 if(!z->raw.data){
  /* Original static LoadNextLogo default Texture2D load: use actual live
   * global flag (or actual previously retained global static texture).
   * The original source file is read once by this selected real manager. */
  z->static_owner=s.use_global_content?global_context(p):c;
  FILE*f=tmnx_fopen("D:/Marvel/Global/Logos/fmod-logo.zxnb","rb");if(!f)goto done;
  if(fseek(f,0,SEEK_END)){fclose(f);goto done;}long n=ftell(f);
  if(n<=0||n>8*1024*1024||fseek(f,0,SEEK_SET)){fclose(f);goto done;}
  uint8_t*b=malloc((size_t)n);if(!b){fclose(f);goto done;}
  bool read=fread(b,1,(size_t)n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f),closed=fclose(f)==0;
  if(!read||!closed){free(b);goto done;}
  uint8_t h[32];marvel_source_sha256(b,(size_t)n,h);
  if(memcmp(h,z->texture.source_sha,32)){free(b);goto done;}
  z->raw=(MarvelCookedBytes){b,(size_t)n};
 }
 *out=z->raw;*g=p->generation;ok=logo_raw_owns(p,k,*out,*g);
done:return marvel_product_frontend_disc_unlock(p)&&ok;
}
static bool logo_texture_retired(void*u,const MarvelNativeLogoTextureOwner*t,uint64_t frame){
 MarvelProductFrontendDiscProvider*p=u;return p&&t==&p->logo_source.texture&&completed(p,frame)&&
   retired(p,&p->logo_source.static_owner,NULL);
}
static bool logo_static_retire(void*u,MarvelNativeLogoTextureOwner*t,uint64_t frame){
 MarvelProductFrontendDiscProvider*p=u;MarvelProductRegisteredLogoContent*z=p?&p->logo_source:NULL;
 if(!z||t!=&z->texture||!logo_live(p)||z->inflight||!completed(p,frame)||
   !marvel_product_frontend_disc_lock(p))return false;
 bool ok=false;
 if(t->live&&z->static_owner.global){
  /* Actual original global source texture lives beyond Logo context. No
   * local retirement of source bytes or native backing. */
  z->prepared=false;ok=true;goto done;
 }
 if(t->live){if(!marvel_native_logo_texture_retire(t,p,frame,logo_texture_retired))goto done;}
 else if(!marvel_native_logo_texture_release_unloaded(t))goto done;
 free((void*)z->raw.data);memset(z,0,sizeof *z);ok=true;
done:return marvel_product_frontend_disc_unlock(p)&&ok;
}
bool marvel_product_frontend_disc_retire_logo_global(MarvelProductFrontendDiscProvider*p,uint64_t frame){
 if(!p||!marvel_product_frontend_disc_lock(p))return false;
 bool ok=!p->logo_source.prepared&&p->logo_source.texture.live&&p->logo_source.static_owner.global&&
   completed(p,frame)&&p->source->owns_actual_global_retired(p->source->ctx,p->generation)&&
   marvel_native_logo_texture_retire(&p->logo_source.texture,p,frame,logo_texture_retired);
 if(ok){free((void*)p->logo_source.raw.data);memset(&p->logo_source,0,sizeof p->logo_source);}
 return marvel_product_frontend_disc_unlock(p)&&ok;
}
bool marvel_product_frontend_disc_prepare_logo_content(MarvelProductFrontendDiscProvider*p,MarvelStage01NativeLogoContent*c,uint64_t id,uint64_t ticket,const char*am,const uint8_t ah[32],const char*tm,const uint8_t th[32]){
 MarvelProductContentContext actual;MarvelProductContextSnapshot state={0};MarvelCookedBytes manifest={0};
 if(!p||!c||!loader(p)||p->logo_source.prepared||p->logo_source.texture.prepared||!am||strcmp(am,"manifest/OriginalLogoAnimations.manb")||
   !tm||strcmp(tm,"manifest/OriginalLogoStatic.mltx")||!ah||!th||!logo_context(p,id,ticket,&actual,&state)||
   !read_manifest(tm,th,&manifest))return false;
 MarvelProductRegisteredLogoContent*z=&p->logo_source;
 bool ok=marvel_native_logo_texture_prepare(&z->texture,manifest,p->generation);free((void*)manifest.data);
 if(!ok)return false;
 z->consumer=actual;z->ticket=ticket;
 z->raw_source=(MarvelControllerOriginalContent){p,logo_raw_read,logo_raw_owns};
 z->animation=(MarvelStage01NativeLogoProductAnimOps){p,logo_begin,logo_end,logo_acquire,logo_owns,logo_clip,logo_release,&z->native_static_serial};
 z->prepared=true;
 return marvel_stage01_native_logo_content_prepare_product(c,am,ah,&p->master,&z->animation,&z->texture,&z->raw_source,p,logo_static_retire,p->generation);
}
static bool resolve_anim(void*u,const MarvelProductContentContext*c,MarvelCookedBytes k,MarvelProductAnimatorSource*out){
 MarvelProductFrontendDiscProvider*p=u;char n[192];MarvelProductContentContext current;
 if(!global_active(p)||!c||!out||!normalize(k,n)||!marvel_product_frontend_disc_read_context(p,&current)||!same(*c,current)||
    !marvel_product_frontend_disc_lock(p))return false;
 bool ok=false,loaded=false;MarvelProductFrontendLoadRoute route={0};
 MarvelRetainedAnimAsset*a=asset(p,n);MarvelCookedBytes b={0};MarvelProductContentContext target=*c;
 bool early=early_anim_route(p,c,key(n),&route);
 bool registered=!early&&main_anim_route(p,c,key(n),&route);
 bool logo=!early&&!registered&&logo_route(p,c,key(n),&route);
 if(!a||(!early&&!registered&&!logo&&!p->source->read_actual_load_route(p->source->ctx,c,key(n),&route))||
    route.force_reload||(route.uses_default_overload&&route.force_global!=route.use_global)||
    (!route.preloaded_names_present&&route.named_global))goto done;
 /* Source #20055: if names dictionary exists, ContainsKey(original) OR
  * actual GlobalContentManager.IsAssetLoaded; explicit force argument
  * OR that result OR exact _globalLoadingThread switches the manager.
  * Otherwise use current ContextInfo.Content or global when none. */
 if(route.preloaded_names_present&&!route.named_global&&!global_loaded(p,n,&loaded))goto done;
 if(c->global||route.force_global||(route.preloaded_names_present&&(route.named_global||loaded))||route.is_actual_global_loading_thread)target=global_context(p);
 if(target.global){
  if(early){if(p->early_pending[0])goto done;memcpy(p->early_pending,n,strlen(n)+1);}
  if(registered){if(p->main_menu.pending[0])goto done;memcpy(p->main_menu.pending,n,strlen(n)+1);}
  if(logo){if(p->logo_source.global_pending[0])goto done;memcpy(p->logo_source.global_pending,n,strlen(n)+1);}
  bool read=marvel_stage01_product_global_content_read(p->process->content,key(n),512u*1024u,&b);
  if(early)p->early_pending[0]=0;
  if(registered)p->main_menu.pending[0]=0;
  if(logo)p->logo_source.global_pending[0]=0;
  if(!read||!marvel_stage01_product_global_content_owns(p->process->content,key(n),b,p->generation))goto done;
 }else{
  MarvelProductFrontendDiscContext*r=context(p,&target);
  if(!record_live(p,r)||!local_read(r,n,&b))goto done;
 }
 *out=(MarvelProductAnimatorSource){.key=key(a->source_key),.decoded=b,.owner=target,.source_generation=p->generation};ok=true;
done:return marvel_product_frontend_disc_unlock(p)&&ok;
}
static bool adopted(void*u,const MarvelProductAnimatorSource*s,const MarvelRetainedAnimAsset*a){
 MarvelProductFrontendDiscProvider*p=u;char n[192];
 return owns_anim(p,s)&&a&&normalize(s->key,n)&&asset(p,n)==a&&a->live&&span(a->source_data,s->decoded)&&
    a->source_generation==s->source_generation&&p->source->owns_actual_existing_master(p->source->ctx,s,a);
}
static bool boundary(void*u,const MarvelProductAnimatorSource*s,bool paged){
 MarvelProductFrontendDiscProvider*p=u;return owns_anim(p,s)&&((paged&&((s->owner.global&&early_control_key(p,s->key,false))||main_control_key(p,s->key,false)||logo_key(p,s->key,true)))||p->source->owns_actual_native_load(p->source->ctx,s,paged));
}
static bool main_default_cursor_release(MarvelProductFrontendDiscProvider*p,const MarvelProductContentContext*c,const MarvelFrontendAnimLease*l){
 if(!p||!c||!l||!loader(p)||!main_source_live(p)||!same(*c,p->main_menu.consumer)||!p->main_menu.control||
   !marvel_cooked_string_equals(p->main_menu.control->source->base.reader_name,"ParisSerializer.GameSelectionMenuControlReadWriter"))return false;
 MarvelCookedBytes cursor={0},field={0};
 /* Actual source selection ctor replaces default authored Engine cursor
  * with its serialized cursor. Require exact tracked current native view;
  * not general permission to release other live source views. */
 return marvel_cooked_boot_engine_cursor(p->globals->engine,&cursor,&field)&&cursor.size&&
   marvel_product_frontend_anim_owns(p->frontend,cursor,l);
}
static bool logo_view_release(MarvelProductFrontendDiscProvider*p,const MarvelProductContentContext*c,const MarvelFrontendAnimLease*l){
 if(!p||!c||!l||!logo_live(p)||!same(*c,p->logo_source.consumer))return false;
 MarvelProductRegisteredLogoContent*z=&p->logo_source;unsigned which;
 if(z->inflight&&z->next==1)which=0; /* original second logo replaces first */
 else{
  MarvelProductFrontendDiscContext*r=context(p,c);
  if(z->inflight||!record_live(p,r)||r->record->base_uninit!=1||!z->next)return false;
  which=z->next>=2?1:0;
 }
 return marvel_product_frontend_anim_owns(p->frontend,key(marvel_source_original_logos[which].path),l);
}
static bool release_view(void*u,const MarvelProductContentContext*c,const MarvelFrontendAnimLease*l){
 MarvelProductFrontendDiscProvider*p=u;return owns_context(p,c)&&l&&
  (main_default_cursor_release(p,c,l)||logo_view_release(p,c,l)||p->source->owns_actual_view_release(p->source->ctx,c,l));
}
static bool retired(void*u,const MarvelProductContentContext*c,const MarvelRetainedAnimAsset*a){
 MarvelProductFrontendDiscProvider*p=u;if(!global_active(p)||!c)return false;
 if(c->global){if(!same(*c,global_context(p))||!p->source->owns_actual_global_retired(p->source->ctx,p->generation))return false;}
 else {MarvelProductFrontendDiscContext*r=context(p,c);if(!record_live(p,r)||!r->record->base_uninit)return false;}
 return p->source->owns_actual_context_retirement(p->source->ctx,c,a);
}
static bool completed(void*u,uint64_t f){MarvelProductFrontendDiscProvider*p=u;return global_active(p)&&p->source->owns_actual_completed_frame(p->source->ctx,f);}
static bool promote(void*u,const MarvelProductAnimatorSource*s,const MarvelRetainedAnimAsset*a){
 MarvelProductFrontendDiscProvider*p=u;return owns_anim(p,s)&&a&&p->source->owns_actual_promotion(p->source->ctx,s,a);
}
static bool global_retired(void*u,uint64_t g){
 MarvelProductFrontendDiscProvider*p=u;if(!global_active(p)||g!=p->generation)return false;
 for(size_t i=0;i<p->contexts_used;i++)if(p->contexts[i].allocated&&!p->contexts[i].retired)return false;
 return p->source->owns_actual_global_retired(p->source->ctx,g);
}
static const char video_key[]="Videos/MCI_IntroAnimation";
static bool video_context(MarvelProductFrontendDiscProvider*p,uint64_t id,uint64_t ticket,MarvelProductContentContext*out,MarvelProductContextSnapshot*s){
 if(!p||!id||!ticket||!out||!s||!global_active(p)||!marvel_product_frontend_disc_read_context(p,out)||out->global||out->context!=id||
   !marvel_product_context_state_read(&p->process->source_context_state,s)||s->context!=id||s->ticket!=ticket||
   s->kind!=MARVEL_BOOT_VIDEO||s->actual_source_object!=&p->boot->session.opening)return false;
 MarvelProductFrontendDiscContext*r=context(p,out);return r&&r->ticket==ticket&&record_live(p,r);
}
static bool video_lease_matches(MarvelProductFrontendDiscProvider*p,const MarvelStage01OriginalVideoSourceLease*l){
 MarvelProductRegisteredVideoContent*z=&p->video_source;
 return z->accepted&&z->proof==&p->boot->video_proof&&l==&z->proof->source&&l->verified&&!l->failed&&
   l->generation==p->generation&&l->proof==&z->proof->proof&&z->proof->prepared&&!z->proof->failed&&
   l->owns_source_conversion&&l->owns_source_conversion(l->content_owner,l->proof);
}
bool marvel_product_frontend_disc_prepare_video_source(MarvelProductFrontendDiscProvider*p,MarvelStage01OpeningVideoProofOwner*o,
 uint64_t id,uint64_t ticket,MarvelCookedBytes original,const char*manifest,const uint8_t sha[32]){
 MarvelProductContentContext c;MarvelProductContextSnapshot state={0};char n[192];
 if(!p||o!=&p->boot->video_proof||!manifest||strcmp(manifest,"manifest/OriginalOpeningVideo.mvop")||!sha||
   !normalize(original,n)||strcmp(n,video_key)||!loader(p)||!video_context(p,id,ticket,&c,&state)||!state.worker_alive||
   !marvel_product_frontend_disc_lock(p))return false;
 MarvelProductRegisteredVideoContent*z=&p->video_source;MarvelProductFrontendDiscContext*r=context(p,&c);
 bool loaded=false,ok=false;
 /* The authorized original preloaded-assets dictionary is empty. This
  * key's only source LoadContent<Video> is here; a cooked-decoded entry
  * of the same name would be a wrong resource type, never an alias. */
 if(!r||r->record->base_init!=1||r->record->base_reset||r->record->base_uninit||r->record->loaded||
   !p->boot->session.opening.live||p->boot->session.opening.context!=id||p->boot->session.video.prepared||
   o->prepared||o->failed||z->loading||z->accepted||z->proof||
   !global_loaded(p,n,&loaded)||loaded)goto done;
 *z=(MarvelProductRegisteredVideoContent){.consumer=c,.owner=state.use_global_content?global_context(p):c,
    .proof=o,.ticket=ticket,.loading=true};
 /* Raw source verification streams actual original OGV, no 153MB
  * resident allocation. Snapshot metadata/proof and original key are
  * independent; no source/native bytes published on failed read. */
 if(!marvel_stage01_opening_video_proof_prepare_disc(o,manifest,sha,p->generation))goto done;
 z->accepted=true;z->loading=false;
 ok=video_lease_matches(p,&o->source);
done:return marvel_product_frontend_disc_unlock(p)&&ok;
}
bool marvel_product_frontend_disc_owns_video_source(MarvelProductFrontendDiscProvider*p,const MarvelStage01OriginalVideoSourceLease*l,uint64_t id){
 MarvelProductContentContext c;MarvelProductContextSnapshot s={0};
 if(!p||!video_context(p,id,p->video_source.ticket,&c,&s)||!marvel_product_frontend_disc_lock(p))return false;
 MarvelProductRegisteredVideoContent*z=&p->video_source;
 bool ok=!z->loading&&!z->consumer_retired&&same(c,z->consumer)&&video_lease_matches(p,l)&&
   (z->owner.global?same(z->owner,global_context(p)):same(z->owner,c));
 return marvel_product_frontend_disc_unlock(p)&&ok;
}
static bool video_proof_retired(void*u,const MarvelStage01OpeningVideoProofOwner*o){
 MarvelProductFrontendDiscProvider*p=u;MarvelProductRegisteredVideoContent*z=&p->video_source;
 return z->proof==o&&z->consumer_retired&&video_lease_matches(p,&o->source)&&
   retired(p,&z->owner,NULL);
}
bool marvel_product_frontend_disc_retire_video_source(MarvelProductFrontendDiscProvider*p,MarvelStage01OpeningVideoProofOwner*o,uint64_t id,uint64_t frame){
 MarvelProductContentContext c;MarvelProductContextSnapshot s={0};
 if(!p||o!=&p->boot->video_proof||!loader(p)||!video_context(p,id,p->video_source.ticket,&c,&s)||
   !marvel_product_frontend_disc_lock(p))return false;
 MarvelProductRegisteredVideoContent*z=&p->video_source;MarvelProductFrontendDiscContext*r=context(p,&c);
 MarvelStage01NativeBootSession*b=&p->boot->session;
 bool ok=r&&r->record->base_uninit==1&&z->proof==o&&!z->loading&&!z->consumer_retired&&same(c,z->consumer)&&
   video_lease_matches(p,&o->source)&&b->video_retired&&!b->video.prepared&&!b->video.playing&&!b->video.frame_file&&
   !b->video.frame_buffer&&!b->video.texture_live&&!b->video.audio.prepared&&!b->video.audio.claimed&&
   !b->video_source&&!b->video.source&&!p->boot->audio.video_proof&&completed(p,frame)&&retired(p,&c,NULL);
 if(ok){z->consumer_retired=true;if(!z->owner.global){
   ok=marvel_stage01_opening_video_proof_release(o,p,video_proof_retired);
   if(ok)memset(z,0,sizeof *z);
 }}
 return marvel_product_frontend_disc_unlock(p)&&ok;
}
bool marvel_product_frontend_disc_retire_video_global(MarvelProductFrontendDiscProvider*p,uint64_t frame){
 if(!p||!marvel_product_frontend_disc_lock(p))return false;
 MarvelProductRegisteredVideoContent*z=&p->video_source;
 bool ok=z->proof&&z->owner.global&&z->consumer_retired&&completed(p,frame)&&
   marvel_stage01_opening_video_proof_release(z->proof,p,video_proof_retired);
 if(ok)memset(z,0,sizeof *z);
 return marvel_product_frontend_disc_unlock(p)&&ok;
}
bool marvel_product_frontend_disc_retire_context(MarvelProductFrontendDiscProvider*p,uint64_t id,uint64_t frame){
 if(!global_active(p)||!id||!marvel_product_frontend_disc_lock(p))return false;
 MarvelProductFrontendDiscContext*r=attach(p);bool current_main=p->main_menu.consumer.context==id;
 bool ok=r&&r->source.context==id&&r->record->base_uninit==1&&
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
   /* No source Unload substitution for actual retained typed objects.
      This future scope has no native typed retirement implementation. */
   !r->typed_cache.loaded.count&&!r->typed_cache.stack.count&&
#endif
   (p->video_source.consumer.context!=id||p->video_source.consumer_retired)&&
   (!current_main||(!p->main_menu.control&&!p->main_menu.notification_item&&!p->main_menu.notification_main&&!p->main_menu.pending[0]&&!p->main_menu.raw_pending[0]))&&
   completed(p,frame)&&retired(p,&r->source,NULL)&&marvel_product_frontend_retire_context(p->frontend,&r->source,frame);
 if(ok&&current_main)memset(&p->main_menu,0,sizeof p->main_menu);
 if(ok){for(size_t i=0;i<r->count;i++)free((void*)r->files[i].decoded.data);free(r->files);r->files=NULL;r->count=r->capacity=0;r->retired=true;}
 return marvel_product_frontend_disc_unlock(p)&&ok;
}
bool marvel_product_frontend_disc_prepare(MarvelProductFrontendDiscProvider*p,const MarvelProductFrontendDiscSourceOps*s,
 MarvelProductProcessCtor*c,MarvelStage01NativeBootRuntime*b,MarvelProductGlobalServices*g,MarvelProductFrontendContentOwner*f,size_t cap){
 if(!p||p->prepared||!s||!c||!c->prepared||c->context||c->globals!=g||c->boot!=b||!b||!g||!f||f->prepared||
    !s->owns_current_global_worker||!s->read_actual_load_route||!s->owns_actual_language_change||!s->set_actual_japanese||!s->send_actual_language_changed||
    !s->owns_actual_native_load||!s->owns_actual_existing_master||!s->owns_actual_view_release||!s->owns_actual_context_retirement||
    !s->owns_actual_completed_frame||!s->owns_actual_promotion||!s->owns_actual_global_retired)return false;
 *p=(MarvelProductFrontendDiscProvider){.source=s,.process=c,.boot=b,.globals=g,.frontend=f,.generation=c->generation,.prepared=true};
 MarvelCookedBytes m={0};
 if(!epoch(p,p->generation)||!digest(master_digest,p->master_sha)||!digest(controller_digest,p->controller_sha)||
    !read_manifest(master_key,p->master_sha,&m)||!marvel_retained_anim_manifest_read(&p->master,m)||p->master.count!=100||
    !read_manifest("manifest/ScopeController.mcbt",p->controller_sha,&p->controller_manifest))goto fail;
 free((void*)m.data);m=(MarvelCookedBytes){0};
 p->ops=(MarvelProductFrontendContentOps){.ctx=p,.owns_epoch=epoch,.owns_reached_resource_step=reached,.read_cooked=read_cooked,.owns_cooked=owns_cooked,
   .read_actual_os_locale=read_locale,.owns_actual_language_change=lang_change,.set_actual_japanese=japanese,.send_actual_language_changed=lang_notice,
   .owns_native_manifest=owns_manifest,.read_actual_context=marvel_product_frontend_disc_read_context,.resolve_animator=resolve_anim,.owns_animator=owns_anim,
   .owns_adopted_master=adopted,.owns_native_load_boundary=boundary,.owns_context=owns_context,.owns_view_release=release_view,
   .owns_context_retired=retired,.owns_completed_frame=completed,.owns_promotion=promote,.owns_global_retired=global_retired};
 p->font_route=(MarvelFrontendFontSourceRoute){p,font_begin,font_accept,font_owns};
 p->frontend_lock=(MarvelProductFrontendSharedLock){p,marvel_product_frontend_disc_lock,marvel_product_frontend_disc_unlock};
 p->master_lock=(MarvelRetainedAnimSharedLock){p,marvel_product_frontend_disc_lock,marvel_product_frontend_disc_unlock};
 if(marvel_product_frontend_content_prepare(f,&p->ops,p->generation,c->serial,"D:/Marvel",&p->master,cap,p->controller_manifest,p->controller_sha)&&
    marvel_product_frontend_bind_font_source_route(f,&p->font_route)&&
    marvel_product_frontend_bind_shared_lock(f,&p->frontend_lock)&&
    marvel_retained_anim_bind_shared_lock(&p->master,&p->master_lock))return true;
fail:free((void*)m.data);free((void*)p->controller_manifest.data);marvel_retained_anim_owner_release(&p->master);p->failed=true;return false;
}
