#include "marvel_stage01_product_global_data.h"
#include "marvel_port_save_codec.h"
#include "marvel_product_player_save_registry.h"
#include "marvel_owned_files.h"
#include "marvel_source_sha256.h"
#include "tmnx-original-save-slot.h"
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.size&&a.data==b.data&&a.size==b.size;}
static bool text_equal(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool normalize(MarvelCookedBytes k,char out[192]){
    if(!k.data||!k.size||k.size>=192)return false;
    size_t part=0;
    for(size_t i=0;i<=k.size;i++){
        unsigned c=i==k.size?0:k.data[i];
        if(i<k.size&&!c)return false;
        if(c=='/'||c=='\\'||!c){
            size_t n=i-part;if(!n||(n==1&&k.data[part]=='.')||(n==2&&k.data[part]=='.'&&k.data[part+1]=='.'))return false;
            out[i]=c?'/':0;part=i+1;
        }else if(c<32||c>=127||strchr(":*?\"<>|",(int)c))return false;
        else out[i]=(char)c;
    }
    return true;
}
static bool content_live(const MarvelStage01ProductGlobalContent*c){
    return c&&c->prepared&&!c->failed&&c->ops&&c->generation&&c->ops->owns_global_epoch(c->ops->ctx,c->generation);
}
/* Same canonical source lookup; this internal helper is used only
 * beneath the genuine current content mutex and epoch qualification.
 * Hash is acceleration only: every colliding candidate is compared to
 * its exact normalized path; a stored ordinal never qualifies a raw
 * span or source generation by itself. */
static uint32_t global_key_hash(const char*k){
    uint32_t q=UINT32_C(2166136261);while(*k){q^=(uint8_t)*k++;q*=UINT32_C(16777619);}return q;
}
static bool global_key_probe(MarvelStage01ProductGlobalContent*c,const char*n,size_t*slot,MarvelStage01ProductGlobalFile**found){
    if(!c||!n||!*n||!slot||!found||c->count>160)return false;
    *found=NULL;size_t j=global_key_hash(n)&511u;
    for(size_t probe=0;probe<512;probe++,j=(j+1)&511u){
        uint16_t v=c->key_index[j];if(!v){*slot=j;return true;}
        if(v>c->count||!c->files[v-1].key[0])return false;
        if(!strcmp(c->files[v-1].key,n)){*slot=j;*found=&c->files[v-1];return true;}
    }
    return false;
}
static MarvelStage01ProductGlobalFile*file_retained_locked(MarvelStage01ProductGlobalContent*c,MarvelCookedBytes k){
    char n[192];size_t slot=0;MarvelStage01ProductGlobalFile*f=NULL;
    return c&&normalize(k,n)&&global_key_probe(c,n,&slot,&f)?f:NULL;
}
static MarvelStage01ProductGlobalFile*file(MarvelStage01ProductGlobalContent*c,MarvelCookedBytes k){
    return content_live(c)?file_retained_locked(c,k):NULL;
}
bool marvel_stage01_product_global_content_prepare(MarvelStage01ProductGlobalContent*c,const MarvelStage01ProductGlobalContentOps*o,uint64_t g){
    if(!c||c->prepared||c->failed||!o||!g||!o->owns_global_epoch||!o->owns_global_load||!o->owns_global_epoch(o->ctx,g))return false;
    if(c->count||c->source_bytes)return false;
    for(size_t i=0;i<512;i++)if(c->key_index[i])return false;
    c->ops=o;c->generation=g;c->lock=SDL_CreateMutex();if(!c->lock)return false;c->prepared=true;return true;
}
bool marvel_stage01_product_global_content_owns(void*u,MarvelCookedBytes k,MarvelCookedBytes b,uint64_t g){
    MarvelStage01ProductGlobalContent*c=u;
    if(!content_live(c)||!c->lock||SDL_LockMutex(c->lock))return false;
    MarvelStage01ProductGlobalFile*f=file(c,k);bool ok=f&&g==c->generation&&same(f->bytes,b);
    if(SDL_UnlockMutex(c->lock))ok=false;return ok;
}
static bool content_read_locked(void*u,MarvelCookedBytes k,size_t cap,MarvelCookedBytes*out){
    MarvelStage01ProductGlobalContent*c=u;char n[192];
    if(!content_live(c)||!out||!cap||cap>4u*1024u*1024u||!normalize(k,n)||!c->ops->owns_global_load(c->ops->ctx,c->generation,key(n)))return false;
    /* The original source epoch is rechecked after the actual load
     * occurrence callback, and the already-normalized exact key is
     * resolved under the same mutex. Missing and corrupt differ. */
    size_t slot=0;MarvelStage01ProductGlobalFile*f=NULL;
    if(!content_live(c)||!global_key_probe(c,n,&slot,&f))return false;
    if(f){if(f->bytes.size>cap)return false;*out=f->bytes;return true;}
    if(c->count>=160)return false;
    uint8_t*b=malloc(cap);if(!b)return false;
    MarvelXboxOwnedFiles native={.compressed_limit=cap};MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&native);
    MarvelCookedBytes v={0};
    if(marvel_cooked_open_typed(k,&ops,c->path,sizeof c->path,b,cap,c->window,sizeof c->window,&v)!=MARVEL_COOKED_CONTENT_OK||
       !v.size||v.data!=b||v.size>SIZE_MAX-c->source_bytes){free(b);return false;}
    uint8_t*p=realloc(b,v.size);if(p)v.data=p;
    /* Publish the immutable exact source row only after bounded original
     * decode and its actual SHA. Both index and file count changes are
     * in the same real source content mutex; no early publish on miss. */
    f=c->files+c->count;memcpy(f->key,n,strlen(n)+1);f->bytes=v;marvel_source_sha256(v.data,v.size,f->sha256);
    c->source_bytes+=v.size;++c->count;c->key_index[slot]=(uint16_t)c->count;*out=v;return true;
}
bool marvel_stage01_product_global_content_read(void*u,MarvelCookedBytes k,size_t cap,MarvelCookedBytes*out){
    MarvelStage01ProductGlobalContent*c=u;
    if(!content_live(c)||!c->lock||SDL_LockMutex(c->lock))return false;
    bool ok=content_read_locked(u,k,cap,out);
    if(SDL_UnlockMutex(c->lock))ok=false;return ok;
}
bool marvel_stage01_product_global_content_retire(MarvelStage01ProductGlobalContent*c,void*u,bool(*owns)(void*,const MarvelStage01ProductGlobalContent*)){
    if(!c||!c->prepared||!c->lock||!owns||!owns(u,c)||SDL_LockMutex(c->lock))return false;
    for(size_t i=0;i<c->count;i++)free((void*)c->files[i].bytes.data);
    SDL_mutex*lock=c->lock;memset(c,0,sizeof *c);bool ok=!SDL_UnlockMutex(lock);SDL_DestroyMutex(lock);return ok;
}
static bool fail(MarvelStage01ProductGlobalData*d){if(d)d->failed=true;return false;}
static bool data_shape(const MarvelStage01ProductGlobalData*d){
    return d&&d->prepared&&!d->failed&&content_live(d->content)&&d->generation==d->content->generation&&d->ops&&d->serial&&d->content->lock;
}
static bool actual_settings_locked(const MarvelStage01ProductGlobalData*d){
    if(!data_shape(d))return false;
    MarvelStage01ProductGlobalFile*e=file_retained_locked(d->content,key("Global/EngineSettings")),*g=file_retained_locked(d->content,key("Global/GameSettings"));
    return e&&g&&same(e->bytes,d->engine_source)&&same(g->bytes,d->game_source);
}
static bool live(const MarvelStage01ProductGlobalData*d){
    if(!data_shape(d)||SDL_LockMutex(d->content->lock))return false;
    bool ok=actual_settings_locked(d);
    if(SDL_UnlockMutex(d->content->lock))ok=false;return ok;
}
static bool read(MarvelStage01ProductGlobalData*d,const char*k,size_t cap,MarvelCookedBytes*out){
    return live(d)&&marvel_stage01_product_global_content_read(d->content,key(k),cap,out)&&
        marvel_stage01_product_global_content_owns(d->content,key(k),*out,d->generation);
}
typedef struct SourceEnergy {int32_t value;unsigned visits;} SourceEnergy;
static bool energy(void*u,const MarvelCookedGlobalField*f){
    SourceEnergy*s=u;
    if(!f->list&&!strcmp(f->owner,"GameSettings")&&!strcmp(f->name,"EnergyPerBar")){
        if(f->kind!=MARVEL_GLOBAL_I32||f->width!=1||s->visits)return false;
        s->value=f->u.ints[0];s->visits=1;
    }
    return true;
}
bool marvel_stage01_product_global_data_prepare(MarvelStage01ProductGlobalData*d,const MarvelStage01ProductGlobalDataOps*o,
    MarvelStage01ProductGlobalContent*c,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t storage,uint64_t*serial){
    if(!d||d->prepared||d->failed||!o||!content_live(c)||!storage||!serial||
       !o->owns_source_visit||!o->owns_character_manager_construct||!o->owns_storage||!o->owns_fresh_settings||!o->owns_controller_visit||!o->owns_controller_tick||
       !o->owns_initial_player_save_request||!o->owns_missing_save_completion||!o->send_save_done_loading9||!o->owns_actual_join||!o->send_player_added3||!o->read_actual_game_mode||!o->energy_bar_filled||
       !o->write_player_packet10||!o->read_earlier_spawn_view||!o->resolve_template_identity||!o->read_source_dlc_unlocked||!o->owns_stage_selection||
       !marvel_stage01_product_global_content_owns(c,key("Global/EngineSettings"),e,c->generation)||
       !marvel_stage01_product_global_content_owns(c,key("Global/GameSettings"),g,c->generation)||
       !o->owns_storage(o->ctx,storage,c->generation))return false;
    d->ops=o;d->content=c;d->generation=c->generation;d->engine_source=e;d->game_source=g;d->storage=storage;d->serial=serial;
    SourceEnergy b={0};MarvelCookedGameSettingsOps visit={.ctx=&b,.field=energy};
    if(!marvel_cooked_boot_engine_settings(e,&d->engine)||d->engine.max_players!=4||d->engine.save_slots!=1||
       !d->engine.share_save_per_account||marvel_cooked_game_settings_read(g,&visit,&d->game,NULL)!=MARVEL_GAME_SETTINGS_OK||
       b.visits!=1||b.value<=0||d->game.starting_hp<=0||d->game.max_heroes_per_seat!=2||!d->game.player_default_template.size||
       !marvel_source_save_settings_read(g,&d->save_settings))return fail(d);
    d->energy_per_bar=b.value;d->prepared=true;return true;
}
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_stage01_product_global_menu_source_read(MarvelStage01ProductGlobalData*d){
 return live(d)&&!d->menu_source.data&&read(d,"Global/MenuSettings",262144,&d->menu_source);
}
bool marvel_stage01_product_global_menu_source_decode(MarvelStage01ProductGlobalData*d){
 return live(d)&&d->menu_source.data&&marvel_stage01_product_global_content_owns(d->content,key("Global/MenuSettings"),d->menu_source,d->generation)&&
   marvel_cooked_boot_menu_settings(d->menu_source,&d->menu);
}
#endif
bool marvel_stage01_product_global_menu_load(MarvelStage01ProductGlobalData*d){
    if(!live(d)||d->menu_source.data||
       !read(d,"Global/MenuSettings",262144,&d->menu_source)||!marvel_cooked_boot_menu_settings(d->menu_source,&d->menu))return fail(d);
    return true;
}
static bool input_content(void*u,uint64_t gen,MarvelCookedBytes k,MarvelCookedBytes b){
    MarvelStage01ProductGlobalData*d=u;return live(d)&&gen==d->generation&&marvel_stage01_product_global_content_owns(d->content,k,b,gen);
}
static bool settings_absent(void*u,uint64_t storage,uint64_t gen,MarvelCookedBytes filename){
    MarvelStage01ProductGlobalData*d=u;unsigned long err=0;
    return live(d)&&storage==d->storage&&gen==d->generation&&d->ops->owns_storage(d->ops->ctx,storage,gen)&&
        marvel_cooked_string_equals(filename,"Settings.cfg")&&tmnxOriginalSettingsProbe("Settings.cfg",&err)==0&&err==ERROR_FILE_NOT_FOUND;
}
static bool settings_default(void*u,uint64_t id,uint64_t gen){
    MarvelStage01ProductGlobalData*d=u;return live(d)&&id==d->settings_identity&&gen==d->generation&&
       d->ops->owns_fresh_settings(d->ops->ctx,id,gen);
}
static bool controller_visit(void*u,uint64_t c,uint64_t x,uint64_t v){MarvelStage01ProductGlobalData*d=u;return live(d)&&d->ops->owns_controller_visit(d->ops->ctx,c,x,v);}
static bool controller_tick(void*u,uint64_t c,uint64_t v){MarvelStage01ProductGlobalData*d=u;return live(d)&&d->ops->owns_controller_tick(d->ops->ctx,c,v);}
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_stage01_product_global_input_source_read(MarvelStage01ProductGlobalData*d,unsigned i,MarvelCookedBytes*out){
 if(!live(d)||d->input_loaded||!out||out->data||out->size||i>2)return false;
 MarvelSourceInputRegistry*r=&d->input;
 if(!i)return !r->source_phased&&marvel_stage01_product_global_content_read(d->content,d->engine.action_sets,65536,out);
 return r->source_serializing&&r->source_set_count==i-1&&
   marvel_stage01_product_global_content_read(d->content,r->source_paths[i-1],65536,out);
}
bool marvel_stage01_product_global_input_source_decode(MarvelStage01ProductGlobalData*d,unsigned i,MarvelCookedBytes b){
 if(!live(d)||d->input_loaded||i>2)return false;
 if(!i){
  d->input_ops=(MarvelSourceInputRegistryOps){d,input_content,settings_absent,settings_default,controller_visit,controller_tick};
  return marvel_source_input_registry_source_list(&d->input,&d->input_ops,d->serial,d->generation,&d->engine,b);
 }
 return marvel_source_input_registry_source_set(&d->input,i-1,d->serial,b);
}
bool marvel_stage01_product_global_input_source_finish(MarvelStage01ProductGlobalData*d){
 if(!live(d)||d->input_loaded||!marvel_source_input_registry_source_finish(&d->input))return fail(d);
 d->input_loaded=true;return true;
}
#endif
bool marvel_stage01_product_global_input_load(MarvelStage01ProductGlobalData*d){
    if(!live(d)||d->input_loaded)return fail(d);
    MarvelCookedBytes root,menu,player;
    d->input_ops=(MarvelSourceInputRegistryOps){d,input_content,settings_absent,settings_default,controller_visit,controller_tick};
    /* Exact original EngineSettings.InputActionSets canonical root and
     * ordered actual Menu/Player references verified by typed registry. */
    if(!marvel_stage01_product_global_content_read(d->content,d->engine.action_sets,65536,&root)||
       !read(d,"InputActions/Menu",65536,&menu)||!read(d,"InputActions/Player",65536,&player)||
       !marvel_source_input_registry_load(&d->input,&d->input_ops,d->serial,d->generation,&d->engine,root,menu,player))return fail(d);
    d->input_loaded=true;return true;
}
bool marvel_stage01_product_global_settings_fresh(MarvelStage01ProductGlobalData*d,uint64_t actual){
    if(!live(d)||!d->input_loaded||d->settings_ready||!actual||!d->ops->owns_fresh_settings(d->ops->ctx,actual,d->generation))return fail(d);
    d->settings_identity=actual;
    if(!marvel_source_input_registry_fresh_settings(&d->input,actual,d->storage))return fail(d);
    d->settings_ready=true;return true;
}
bool marvel_stage01_product_global_stage_list(MarvelStage01ProductGlobalData*d){
    if(!live(d)||d->stage_loaded||!d->ops->owns_source_visit(d->ops->ctx,MARVEL_GLOBAL_STAGE_LIST)||
       !read(d,"Stages/StageData",262144,&d->stage_source)||
       !marvel_stage_data_catalog_capture(&d->stage_catalog,d->stage_source,d->stages,64,d->serial)||d->stage_catalog.count!=16)return fail(d);
    d->stage_loaded=true;return true;
}
static bool folder(void*u,uint64_t manager,uint64_t content,const MarvelStage01CharacterInfo*const*r,size_t n){
    MarvelStage01ProductGlobalData*d=u;
    if(!data_shape(d)||!r||!d->inventory_complete||manager!=d->character_manager||content!=d->generation||n!=d->character_count||
       SDL_LockMutex(d->content->lock))return false;
    /* All original immutable CharacterInfo source objects still joined
     * to the exact real global content entries. One coherent content
     * mutex visit, not fifteen independent lock handoffs against active
     * source preload workers. No cached boolean or omitted source row. */
    bool ok=actual_settings_locked(d);
    for(size_t i=0;ok&&i<n;i++){
        MarvelStage01ProductGlobalFile*f=file_retained_locked(d->content,key(d->character_keys[i]));
        ok=r[i]==d->character+i&&r[i]==d->ordered[i]&&same(r[i]->source,d->character_source[i])&&f&&same(f->bytes,r[i]->source);
    }
    if(SDL_UnlockMutex(d->content->lock))ok=false;return ok;
}
bool marvel_stage01_product_global_character_manager(MarvelStage01ProductGlobalData*d,uint64_t actual_manager){
    if(!live(d)||d->characters_loaded||d->inventory_complete||!actual_manager||!d->ops->owns_character_manager_construct(d->ops->ctx,actual_manager)||
       *d->serial>UINT64_MAX-65)return fail(d);
    d->character_manager=actual_manager;
    WIN32_FIND_DATAA row={0};HANDLE h=FindFirstFileA("D:\\Marvel\\Characters\\*",&row);
    if(h==INVALID_HANDLE_VALUE)return fail(d);
    bool ok=true;
    do{
        if(!strcmp(row.cFileName,".")||!strcmp(row.cFileName,".."))continue;
        size_t n=strlen(row.cFileName),i=d->character_count;
        /* Actual user source Character folder is flat, source recursive
         * unsupported nested directory is a hard error not skipped. */
        if(i>=64||n<=5||strcmp(row.cFileName+n-5,".zpbn")||
           (row.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)||strchr(row.cFileName,'/')||strchr(row.cFileName,'\\')){ok=false;break;}
        int w=snprintf(d->character_keys[i],sizeof d->character_keys[i],"Characters/%.*s",(int)n-5,row.cFileName);
        if(w<=0||(size_t)w>=sizeof d->character_keys[i]||!read(d,d->character_keys[i],65536,d->character_source+i)||
           !marvel_stage01_character_info_decode_owned(d->character_source[i],++*d->serial,d->generation,1024,
               d->character_fields+i,d->character+i)){ok=false;break;}
        d->ordered[i]=d->character+i;++d->character_count;
    }while(FindNextFileA(h,&row));
    DWORD err=GetLastError();
    if(!FindClose(h)||!ok||err!=ERROR_NO_MORE_FILES||d->character_count!=15)return fail(d);
    d->inventory_complete=true;
    if(!marvel_source_character_catalog_load(&d->catalog,d->character_manager,d->generation,d->ordered,d->character_count,folder,d))return fail(d);
    d->characters_loaded=true;
    /* Original earlier MenuContext.ResetController singleton remains the
     * same native owner. Attach only actual newly loaded canonical catalog. */
    if(d->players_constructed){
        if(d->players_ready||!marvel_source_players_attach_catalog(&d->players,&d->catalog))return fail(d);
        d->players_ready=true;
    }
    return true;
}
bool marvel_stage01_product_global_owns_catalog(void*u,const MarvelSourceCharacterCatalog*c){
    MarvelStage01ProductGlobalData*d=u;
    if(!d||!d->characters_loaded||c!=&d->catalog||!c->sealed||c->failed||
       c->manager!=d->character_manager||c->content_owner!=d->generation||!folder(d,d->character_manager,d->generation,d->ordered,d->character_count))return false;
    return c->count==15;
}
bool marvel_stage01_product_global_owns_save_catalog(void*u,const MarvelSourceCharacterCatalog*c,const MarvelStageDataCatalogOwner*s,const MarvelSourceSaveSettings*g){
    MarvelStage01ProductGlobalData*d=u;
    return marvel_stage01_product_global_owns_catalog(d,c)&&d->stage_loaded&&s==&d->stage_catalog&&s->live&&s->count==16&&same(s->source,d->stage_source)&&
       marvel_stage01_product_global_content_owns(d->content,key("Stages/StageData"),s->source,d->generation)&&
       g==&d->save_settings&&g->ready&&same(g->source,d->game_source);
}
static bool missing_save(void*u,uint64_t storage,uint64_t gen,unsigned p,unsigned slot){
    MarvelStage01ProductGlobalData*d=u;unsigned long err=0;
    /* Actual original ShareSavePerAccount and SaveSlots1 yield the same
     * literal gamesave.sav for each of four actual PlayerSaves. Native
     * readonly probe checks this one real shared path, not fake seat files. */
    return live(d)&&storage==d->storage&&gen==d->generation&&p<(unsigned)d->engine.max_players&&slot==0&&
        (p==0||(d->player_saves&&d->engine.share_save_per_account))&&d->ops->owns_storage(d->ops->ctx,storage,gen)&&
        marvel_cooked_string_equals(d->engine.save_filename,"gamesave.sav")&&tmnxOriginalSaveSlotProbe("gamesave.sav",0,slot,&err)==0&&err==ERROR_FILE_NOT_FOUND&&
        marvel_port_save_slot_absent(NULL); /* existing port save/orphan is not fresh */
}
static bool save_done(void*u,uint64_t id){
    MarvelStage01ProductGlobalData*d=u;
    if(!live(d)||!id)return false;
    if(d->player_saves){
        MarvelSourceSaveOwner*o=marvel_product_player_saves_find(d->player_saves,id);
        return o&&o->source_product_ctor&&o->pending_source_load&&o->save.request_load&&!o->save.loaded&&!o->save.accepted_eula&&
            marvel_product_player_saves_owns_load(d->player_saves,&o->save)&&d->ops->send_save_done_loading9(d->ops->ctx,&o->save);
    }
    return d->save.live&&!d->save.visual_readonly&&id==d->save.save.id&&d->save.save.loaded&&!d->save.save.accepted_eula&&
        d->ops->send_save_done_loading9(d->ops->ctx,&d->save.save);
}
static bool cheat(void*u,unsigned id,bool*out){
    MarvelStage01ProductGlobalData*d=u;
    /* Actual release Game.exe CheatManager.IsActive #13970 literal false. */
    if(!live(d)||!out||(id!=51&&id!=52))return false;*out=false;return true;
}
static bool dlc(void*u,MarvelCookedBytes id,bool*out){MarvelStage01ProductGlobalData*d=u;return live(d)&&d->ops->read_source_dlc_unlocked(d->ops->ctx,id,out);}
bool marvel_stage01_product_global_prepare_save_ops(MarvelStage01ProductGlobalData*d){
    if(!live(d)||d->save_ops.ctx||d->save.save.id||!d->ops->owns_missing_save_completion)return false;
    d->save_ops=(MarvelSourceSaveOps){d,missing_save,marvel_stage01_product_global_owns_save_catalog,save_done,cheat,dlc};return true;
}
bool marvel_stage01_product_global_bind_player_saves(MarvelStage01ProductGlobalData*d,MarvelProductPlayerSaveRegistry*r){
    if(!live(d)||d->player_saves||d->players_constructed||d->save.save.id||!r||!r->prepared||r->failed||r->globals->data!=d)return false;
    d->player_saves=r;return true;
}
bool marvel_stage01_product_global_save_requests_owns(MarvelStage01ProductGlobalData*d){
    return live(d)&&d->save_requested&&d->save.live&&(d->player_saves?marvel_product_player_saves_owns_requests(d->player_saves):true);
}
bool marvel_stage01_product_global_request_save(MarvelStage01ProductGlobalData*d){
    if(!live(d)||d->save_requested||d->save_ready||!d->ops->owns_source_visit(d->ops->ctx,MARVEL_GLOBAL_LOAD_ALL_SAVES)||
       !d->stage_loaded||!d->characters_loaded)return fail(d);
    if(d->player_saves){
        if(!marvel_product_player_saves_request(d->player_saves))return fail(d);
        d->save_requested=true;return true;
    }
    if(!d->ops->owns_initial_player_save_request(d->ops->ctx,0,0)||!marvel_stage01_product_global_prepare_save_ops(d))return fail(d);
    if(!marvel_source_save_request_new(&d->save,&d->save_ops,d->serial,d->storage,d->generation,0,0,&d->catalog,&d->stage_catalog,&d->save_settings)||
       !d->save.pending_source_load||!d->save.save.request_load||d->save.save.loaded||d->save.save.ready)return fail(d);
    d->save_requested=true;return true;
}
bool marvel_stage01_product_global_load_save(MarvelStage01ProductGlobalData*d){
    if(!live(d)||!d->save_requested||d->save_ready)return fail(d);
    if(d->player_saves){
        if(!marvel_product_player_saves_finish_missing(d->player_saves)||d->player_saves->completed!=4||d->save.save.loaded||
           !d->save.save.ready||d->save.save.accepted_eula)return fail(d);
        d->save_ready=true;return true;
    }
    if(!d->save.pending_source_load||
       !d->ops->owns_missing_save_completion(d->ops->ctx,&d->save.save)||
       !marvel_source_save_finish_missing(&d->save))return fail(d);
    if(!d->save.save.loaded||!d->save.save.ready||d->save.visual_readonly||d->save.save.accepted_eula||d->save.save.used)return fail(d);
    d->save_ready=true;return true;
}
static bool owns_join(void*u,uint64_t visit,unsigned player,uint64_t controller,uint64_t save){
    MarvelStage01ProductGlobalData*d=u;bool ready,accepted;
    return live(d)&&d->save_ready&&d->settings_ready&&!d->players.class_empty_only&&d->input.controller&&d->input.controller->id==controller&&
        d->save.save.id==save&&marvel_source_save_read_ready(&d->save,save,&ready,&accepted)&&ready&&
        d->ops->owns_actual_join(d->ops->ctx,visit,player,controller,save);
}
static bool added(void*u,const MarvelSourcePlayer*p){
    MarvelStage01ProductGlobalData*d=u;return live(d)&&d->players_ready&&p&&marvel_source_player(&d->players,p->id)==p&&
        p->save==d->save.save.id&&d->ops->send_player_added3(d->ops->ctx,p);
}
static bool settings(void*u,unsigned*players,unsigned*limit,int32_t*hp,int32_t*energy){
    MarvelStage01ProductGlobalData*d=u;if(!live(d)||!players||!limit||!hp||!energy)return false;
    *players=(unsigned)d->engine.max_players;*limit=(unsigned)d->game.max_heroes_per_seat;*hp=d->game.starting_hp;*energy=d->energy_per_bar;return true;
}
static bool mode(void*u,unsigned*out){MarvelStage01ProductGlobalData*d=u;return live(d)&&d->ops->read_actual_game_mode(d->ops->ctx,out);}
static bool reward(void*u,uint64_t s,int32_t c,int32_t*hp,int32_t*energy){
    MarvelStage01ProductGlobalData*d=u;return live(d)&&d->save_ready&&marvel_source_save_rank_rewards(&d->save,s,c,hp,energy);
}
static bool bar(void*u,const MarvelSourcePlayer*p){MarvelStage01ProductGlobalData*d=u;return live(d)&&p&&marvel_source_player(&d->players,p->id)==p&&d->ops->energy_bar_filled(d->ops->ctx,p);}
static bool packet(void*u,const MarvelSourcePlayer*p){MarvelStage01ProductGlobalData*d=u;return live(d)&&p&&marvel_source_player(&d->players,p->id)==p&&d->ops->write_player_packet10(d->ops->ctx,p);}
static bool earlier(void*u,uint64_t scene,uint64_t p,MarvelStage01EarlierSpawnView*out){MarvelStage01ProductGlobalData*d=u;return live(d)&&d->ops->read_earlier_spawn_view(d->ops->ctx,scene,p,out);}
static bool default_template(void*u,MarvelCookedBytes*out){MarvelStage01ProductGlobalData*d=u;if(!live(d)||!out)return false;*out=d->game.player_default_template;return true;}
static bool template_id(void*u,uint64_t c,MarvelCookedBytes k,bool beyond,uint64_t*out){
    MarvelStage01ProductGlobalData*d=u;
    if(!live(d)||!out)return false;
    if(beyond){if(c||!text_equal(k,d->game.player_default_template))return false;}
    else{
        const MarvelStage01CharacterInfo*r=NULL;
        for(size_t i=0;i<d->catalog.count;i++)if(d->catalog.rows[i]->character_info==c){if(r)return false;r=d->catalog.rows[i];}
        if(!r||!text_equal(k,r->actor_template))return false;
    }
    return d->ops->resolve_template_identity(d->ops->ctx,c,k,beyond,out)&&*out;
}
bool marvel_stage01_product_global_players_prepare(MarvelStage01ProductGlobalData*d,uint64_t actual){
    if(!live(d)||d->players_constructed||d->players_ready||!actual)return fail(d);
    d->player_manager=actual;
    d->player_ops=(MarvelSourcePlayerOps){d,marvel_stage01_product_global_owns_catalog,owns_join,added,settings,mode,reward,bar,packet,earlier,default_template,template_id};
    if(!marvel_source_players_construct_empty(&d->players,actual,d->serial,&d->player_ops)||
       !marvel_source_players_owns_constructor(&d->players,actual,true))return fail(d);
    d->players_constructed=true;
    if(d->characters_loaded){
        if(!marvel_source_players_attach_catalog(&d->players,&d->catalog))return fail(d);
        d->players_ready=true;
    }
    return true;
}
bool marvel_stage01_product_global_ready(const MarvelStage01ProductGlobalData*d){
    return live(d)&&d->menu_source.data&&d->input_loaded&&d->settings_ready&&d->stage_loaded&&d->characters_loaded&&
        d->players_ready&&d->save_ready&&(!d->player_saves||marvel_product_player_saves_owns(d->player_saves))&&!d->players.failed&&!d->input.failed&&!d->save.failed&&!d->input.visual_readonly&&!d->save.visual_readonly;
}
bool marvel_stage01_product_global_set_current_stage(void*u,const MarvelStageDataObject*stage){
    MarvelStage01ProductGlobalData*d=u;
    if(!marvel_stage01_product_global_ready(d)||!stage||!d->ops->owns_stage_selection(d->ops->ctx,stage))return false;
    bool owns=false;
    for(size_t i=0;i<d->stage_catalog.count;i++)if(marvel_stage_data_catalog_at(&d->stage_catalog,i)==stage){owns=true;break;}
    if(!owns)return false;d->current_stage=stage;return true;
}
bool marvel_stage01_product_global_clear_current_stage(void*u){
    MarvelStage01ProductGlobalData*d=u;
    if(!marvel_stage01_product_global_ready(d)||!d->ops->owns_stage_selection(d->ops->ctx,NULL))return false;
    d->current_stage=NULL;return true;
}
bool marvel_stage01_product_global_read_stage_lock(void*u,uint64_t save,const MarvelStageDataObject*s,bool*out){
    MarvelStage01ProductGlobalData*d=u;return marvel_stage01_product_global_ready(d)&&marvel_source_save_stage_locked(&d->save,save,s,out);
}

static bool owns_story_globals(void*u,const MarvelNYStoryGlobals*g){
    MarvelStage01ProductGlobalData*d=u;
    return marvel_stage01_product_global_ready(d)&&g==&d->story_globals&&
       same(g->engine_source,d->engine_source)&&same(g->menu_source,d->menu_source)&&same(g->game_source,d->game_source)&&
       same(g->stages,d->stage_source)&&marvel_stage01_product_global_content_owns(d->content,key("Global/MenuSettings"),g->menu_source,d->generation)&&
       marvel_stage01_product_global_owns_save_catalog(d,&d->catalog,&d->stage_catalog,&d->save_settings);
}
bool marvel_stage01_product_global_prepare_story(MarvelStage01ProductGlobalData*d,MarvelNYStoryStartup*s,
    const MarvelNYStoryOps*o,MarvelNYStoryBuffers*b){
    if(!marvel_stage01_product_global_ready(d)||d->story||!s||!o||!b||s->phase!=MARVEL_NY_STORY_EMPTY||d->stage_catalog.story)return false;
    d->story_globals=(MarvelNYStoryGlobals){.engine=d->engine,.menu=d->menu,.game=d->game,.engine_source=d->engine_source,
        .menu_source=d->menu_source,.game_source=d->game_source,.stages=d->stage_source};
    /* Retained immutable actual source spans, borrowed for read-only
     * story validation. Native illustration/room scratch remains owned
     * by the actual product caller and disjoint. */
    b->engine=(MarvelNYStoryBuffer){(uint8_t*)d->engine_source.data,d->engine_source.size};
    b->menu=(MarvelNYStoryBuffer){(uint8_t*)d->menu_source.data,d->menu_source.size};
    b->game=(MarvelNYStoryBuffer){(uint8_t*)d->game_source.data,d->game_source.size};
    b->stages=(MarvelNYStoryBuffer){(uint8_t*)d->stage_source.data,d->stage_source.size};
    d->story=s;
    return (marvel_ny_story_prepare_retained(s,o,b,&d->story_globals,d,owns_story_globals)&&
        d->stage_catalog.story==s)||fail(d);
}
bool marvel_stage01_product_global_adopt_story(void*u,const MarvelNYStoryGlobals*g){
    MarvelStage01ProductGlobalData*d=u;
    return marvel_stage01_product_global_ready(d)&&d->story&&g==&d->story->globals&&
        same(g->engine_source,d->engine_source)&&same(g->menu_source,d->menu_source)&&same(g->game_source,d->game_source)&&same(g->stages,d->stage_source)&&
        marvel_stage_data_catalog_bind_existing_story(&d->stage_catalog,d->story,g);
}
bool marvel_stage01_product_global_lookup_confirmed(void*u,const MarvelCookedStageRow*row,MarvelStage01Id*out){
    MarvelStage01ProductGlobalData*d=u;
    if(!marvel_stage01_product_global_ready(d)||!d->story||!d->current_stage||!row||!out||
       row->name.data!=d->current_stage->occurrence.row.name.data||row->name.size!=d->current_stage->occurrence.row.name.size)return false;
    return marvel_stage_data_lookup_confirmed(&d->stage_catalog,row,out)&&*out==d->current_stage->handle;
}
bool marvel_stage01_product_global_commit_story_stage(void*u,MarvelStage01Id id){
    MarvelStage01ProductGlobalData*d=u;
    return marvel_stage01_product_global_ready(d)&&d->current_stage&&id==d->current_stage->handle&&
        marvel_stage_data_set_current(&d->stage_catalog,id);
}
