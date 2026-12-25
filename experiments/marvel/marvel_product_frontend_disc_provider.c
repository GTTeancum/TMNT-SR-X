#include "marvel_product_frontend_disc_provider.h"
#include "marvel_owned_files.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <xboxkrnl/xboxkrnl.h>
#include <stdlib.h>
#include <string.h>

static const char master_key[]="manifest/ProductAssets.manb";
static const char master_digest[]="99913b9c51427ae4ac1933319783f8016056b739b5dbbcbad268bed964f2247d";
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
   !early_context(p,kind,&state)||p->early_menu[kind].identity||p->early_control||p->early_pending[0])return false;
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
 if(!p||p->early_control||p->early_pending[0]||kind>=MARVEL_EARLY_MENU_COUNT||!early_context(p,kind,&state)||
    !early_source_live(p,kind)||!c||!c->live||!c->id||!c->menu||!c->typed||p->early_menu[kind].typed!=c->typed||
    c->ordinal>=c->typed->count||c->source!=c->typed->nodes+c->ordinal)return false;
 p->early_kind=kind;p->early_control=c;return true;
}
bool marvel_product_frontend_disc_end_early_control(MarvelProductFrontendDiscProvider*p,const MarvelNativeMenuControl*c){
 if(!p||!c||c!=p->early_control||p->early_pending[0]||!early_stage(p,p->early_kind))return false;
 p->early_control=NULL;return true;
}
static bool early_control_key(MarvelProductFrontendDiscProvider*p,MarvelCookedBytes k,bool raw){
 if(!p||!p->early_control||!early_stage(p,p->early_kind)||!early_source_live(p,p->early_kind))return false;
 const MarvelNativeMenuControl*c=p->early_control;
 if(c->typed!=p->early_menu[p->early_kind].typed||c->ordinal>=c->typed->count||c->source!=c->typed->nodes+c->ordinal)return false;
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
bool marvel_product_frontend_disc_owns_early_global_load(MarvelProductFrontendDiscProvider*p,uint64_t g,MarvelCookedBytes k){
 char n[192];return p&&g==p->generation&&p->early_pending[0]&&early_stage(p,p->early_kind)&&normalize(k,n)&&!strcmp(p->early_pending,n);
}
bool marvel_product_frontend_disc_owns_early_raw(void*u,const MarvelProductContentContext*c,MarvelCookedBytes k){
 MarvelProductFrontendDiscProvider*p=u;MarvelProductContextSnapshot state={0};
 return p&&c&&same(*c,global_context(p))&&early_context(p,p->early_kind,&state)&&early_control_key(p,k,true);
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
static bool resolve_anim(void*u,const MarvelProductContentContext*c,MarvelCookedBytes k,MarvelProductAnimatorSource*out){
 MarvelProductFrontendDiscProvider*p=u;char n[192];MarvelProductContentContext current;
 if(!global_active(p)||!c||!out||!normalize(k,n)||!marvel_product_frontend_disc_read_context(p,&current)||!same(*c,current)||
    !marvel_product_frontend_disc_lock(p))return false;
 bool ok=false,loaded=false;MarvelProductFrontendLoadRoute route={0};
 MarvelRetainedAnimAsset*a=asset(p,n);MarvelCookedBytes b={0};MarvelProductContentContext target=*c;
 bool early=early_anim_route(p,c,key(n),&route);
 if(!a||(!early&&!p->source->read_actual_load_route(p->source->ctx,c,key(n),&route))||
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
  bool read=marvel_stage01_product_global_content_read(p->process->content,key(n),512u*1024u,&b);
  if(early)p->early_pending[0]=0;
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
 MarvelProductFrontendDiscProvider*p=u;return owns_anim(p,s)&&((paged&&s->owner.global&&early_control_key(p,s->key,false))||p->source->owns_actual_native_load(p->source->ctx,s,paged));
}
static bool release_view(void*u,const MarvelProductContentContext*c,const MarvelFrontendAnimLease*l){
 MarvelProductFrontendDiscProvider*p=u;return owns_context(p,c)&&l&&p->source->owns_actual_view_release(p->source->ctx,c,l);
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
bool marvel_product_frontend_disc_retire_context(MarvelProductFrontendDiscProvider*p,uint64_t id,uint64_t frame){
 if(!global_active(p)||!id||!marvel_product_frontend_disc_lock(p))return false;
 MarvelProductFrontendDiscContext*r=attach(p);bool ok=r&&r->source.context==id&&r->record->base_uninit==1&&completed(p,frame)&&retired(p,&r->source,NULL)&&
   marvel_product_frontend_retire_context(p->frontend,&r->source,frame);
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
 if(marvel_product_frontend_content_prepare(f,&p->ops,p->generation,c->serial,"D:/Marvel",&p->master,cap,p->controller_manifest,p->controller_sha)&&
    marvel_product_frontend_bind_font_source_route(f,&p->font_route)&&
    marvel_product_frontend_bind_shared_lock(f,&p->frontend_lock))return true;
fail:free((void*)m.data);free((void*)p->controller_manifest.data);marvel_retained_anim_owner_release(&p->master);p->failed=true;return false;
}
