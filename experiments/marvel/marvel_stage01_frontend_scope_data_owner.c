#include "marvel_stage01_frontend_scope_data_owner.h"
#include "tmnx-original-save-slot.h"
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data==b.data&&a.size==b.size&&a.data&&a.size;}
static bool read(MarvelFrontendScopeDataOwner*o,const char*k,size_t cap,MarvelCookedBytes*out){
    MarvelCookedBytes b={0};return o&&o->content&&o->content->read_source(o->content->ctx,key(k),cap,&b)&&b.data&&b.size&&
        o->content->owns_source(o->content->ctx,key(k),b,o->generation)&&(*out=b,true);
}
static bool owns_bytes(MarvelFrontendScopeDataOwner*o,MarvelCookedBytes k,MarvelCookedBytes b){
    return o&&o->content&&!o->failed&&o->content->owns_source(o->content->ctx,k,b,o->generation);
}
static bool folder(void*ctx,uint64_t manager,uint64_t content,const MarvelStage01CharacterInfo*const*r,size_t n){
    MarvelFrontendScopeDataOwner*o=ctx;
    if(!o||!o->inventory_complete||manager!=o->manager_identity||content!=o->generation||n!=o->character_count)return false;
    for(size_t i=0;i<n;++i)if(r[i]!=o->characters+i||r[i]!=o->ordered[i]||
        !same(r[i]->source,o->character_bytes[i])||!owns_bytes(o,key(o->character_keys[i]),r[i]->source))return false;
    return true;
}
/* Original recursive source CharacterManager folder: actual current supplied
 * folder is flat. Reject any nested directory rather than silently skip its
 * original content or fabricate filename order. Native directory enumeration
 * is retained in exact order, no alphabetic/recommendation substitute. */
static bool load_characters(MarvelFrontendScopeDataOwner*o,uint64_t*serial){
    WIN32_FIND_DATAA d={0};
    HANDLE h=FindFirstFileA("D:\\Marvel\\Characters\\*",&d);
    if(h==INVALID_HANDLE_VALUE)return false;
    bool ok=true;
    do{
        if(!strcmp(d.cFileName,".")||!strcmp(d.cFileName,".."))continue;
        size_t len=strlen(d.cFileName),i=o->character_count;
        if((d.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)||len<=5||
            strcmp(d.cFileName+len-5,".zpbn")||memchr(d.cFileName,'\\',len)||memchr(d.cFileName,'/',len)||
            i>=64||*serial==UINT64_MAX){ok=false;break;}
        int w=snprintf(o->character_keys[i],sizeof o->character_keys[i],"Characters\\%.*s",(int)len-5,d.cFileName);
        if(w<=0||(size_t)w>=sizeof o->character_keys[i]||!read(o,o->character_keys[i],65536,&o->character_bytes[i])){ok=false;break;}
        o->fields[i]=calloc(512,sizeof *o->fields[i]);
        if(!o->fields[i]||!marvel_stage01_character_info_decode(o->character_bytes[i],++*serial,o->generation,o->fields[i],512,o->characters+i)){ok=false;break;}
        o->ordered[i]=o->characters+i;++o->character_count;
    }while(FindNextFileA(h,&d));
    const DWORD error=GetLastError();
    if(!FindClose(h)||!ok||error!=ERROR_NO_MORE_FILES||o->character_count!=15)return false;
    o->inventory_complete=true;
    return marvel_source_character_catalog_load(&o->catalog,o->manager_identity,o->generation,o->ordered,o->character_count,folder,o);
}
static bool globals(void*ctx,const MarvelSourceCharacterCatalog*c,const MarvelStageDataCatalogOwner*s){
    MarvelFrontendScopeDataOwner*o=ctx;
    return o&&c==&o->catalog&&s==&o->stage_catalog&&c->sealed&&!c->failed&&s->live&&s->count==16&&
        folder(o,o->manager_identity,o->generation,o->ordered,o->character_count)&&
        same(s->source,o->stage_bytes)&&owns_bytes(o,key("Stages\\StageData"),s->source);
}
static bool save_catalog(void*ctx,const MarvelSourceCharacterCatalog*c,const MarvelStageDataCatalogOwner*s,const MarvelSourceSaveSettings*g){
    MarvelFrontendScopeDataOwner*o=ctx;
    return globals(o,c,s)&&g==&o->save_settings&&g->ready&&same(g->source,o->game_bytes)&&owns_bytes(o,key("Global\\GameSettings"),g->source);
}
static bool save_absent(void*ctx,uint64_t storage,uint64_t generation,unsigned seat,unsigned slot){
    MarvelFrontendScopeDataOwner*o=ctx;unsigned long error=0;
    return o&&storage==o->storage&&generation==o->generation&&seat==0&&slot==0&&
        marvel_cooked_string_equals(o->engine.save_filename,"gamesave.sav")&&
        tmnxOriginalSaveSlotProbe("gamesave.sav",seat,slot,&error)==0&&error==ERROR_FILE_NOT_FOUND;
}
/* Actual release Game.exe CheatManager.IsActive #13970 literal false.
 * No DLC service assumption; actual selected source branch requiring it
 * remains unsupported. All 15 current CharacterInfo source DLC fields are
 * empty, checked by normal lock query, not a made-up service outcome. */
static bool cheat(void*ctx,unsigned id,bool*out){MarvelFrontendScopeDataOwner*o=ctx;if(!o||o->failed||!out||(id!=51&&id!=52))return false;*out=false;return true;}
static bool dlc(void*ctx,MarvelCookedBytes id,bool*out){(void)ctx;(void)id;(void)out;return false;}
static bool scope_menu(void*ctx,const MarvelFrontendMenu*m,uint64_t generation){
    MarvelFrontendScopeDataOwner*o=ctx;
    if(!o||generation!=o->generation||!m)return false;
    for(size_t i=0;i<o->menus;++i)if(m==o->menu+i)return owns_bytes(o,m->key,m->source);
    return false;
}
static bool scope_stage(void*ctx,const MarvelStageDataCatalogOwner*s){MarvelFrontendScopeDataOwner*o=ctx;return o&&globals(o,&o->catalog,s);}
static bool scope_save(void*ctx,const MarvelSourceSaveOwner*s){
    MarvelFrontendScopeDataOwner*o=ctx;
    return o&&s==&o->save&&s->live&&!s->failed&&s->visual_readonly&&s->save.loaded&&!s->save.ready&&
        !s->save.accepted_eula&&s->save.save_disabled&&!s->save.used&&!s->save.request_save&&
        save_catalog(o,s->save.catalog,s->save.stages,s->save.settings)&&save_absent(o,s->save.storage,s->save.generation,s->save.player_index,s->save.save_slot);
}
static bool frame_rect(void*ctx,const MarvelNativeMenuControl*n,const char*clip,int32_t out[4]){
    MarvelFrontendScopeDataOwner*o=ctx;
    if(!o||!n||!clip||!out||!scope_menu(o,n->typed,o->generation)||n->ordinal>=n->typed->count||
        n->source!=n->typed->nodes+n->ordinal)return false;
    const MarvelFrontendField*f=marvel_cooked_frontend_field(n->typed,n->ordinal,"AnimationPath");
    if(!f||f->kind!=MARVEL_FRONTEND_STRING)return false;
    const MarvelRetainedAnimAsset*a=marvel_retained_anim_read_paged(o->content->animation_masters,f->value.text);
    if(!a||!marvel_retained_anim_owns_paged(o->content->animation_masters,a)||
        !owns_bytes(o,f->value.text,a->source_data)||a->source_generation!=o->generation)return false;
    int32_t i;uint64_t res;
    if(!marvel_retained_anim_clip(a,key(clip),&i,&res)||i<0||!res)return false;
    const TanmFrame*r=a->parsed.frames+a->parsed.anims[i].firstFrame;
    out[0]=r->rectX;out[1]=r->rectY;out[2]=r->rectW;out[3]=r->rectH;
    return out[2]>0&&out[3]>0;
}
static bool menu(MarvelFrontendScopeDataOwner*o,const char*k){
    if(o->menus>=2)return false;
    MarvelCookedBytes b;if(!read(o,k,262144,&b))return false;
    MarvelFrontendMenu*m=o->menu+o->menus;
    *m=(MarvelFrontendMenu){.nodes=calloc(128,sizeof *m->nodes),.fields=calloc(2048,sizeof *m->fields),.capacity=128,.field_capacity=2048};
    if(!m->nodes||!m->fields||!marvel_cooked_frontend_menu_read(key(k),b,m))return false;
    ++o->menus;return true;
}
static bool input_content(void*ctx,uint64_t gen,MarvelCookedBytes k,MarvelCookedBytes b){
    MarvelFrontendScopeDataOwner*o=ctx;return o&&gen==o->generation&&owns_bytes(o,k,b);
}
static bool settings_absent(void*ctx,uint64_t storage,uint64_t gen,MarvelCookedBytes filename){
    MarvelFrontendScopeDataOwner*o=ctx;unsigned long err=0;
    return o&&storage==o->storage&&gen==o->generation&&marvel_cooked_string_equals(filename,"Settings.cfg")&&
        tmnxOriginalSettingsProbe("Settings.cfg",&err)==0&&err==ERROR_FILE_NOT_FOUND;
}
static bool settings_default(void*ctx,uint64_t identity,uint64_t gen){
    MarvelFrontendScopeDataOwner*o=ctx;return o&&identity==o->settings_identity&&gen==o->generation&&
        settings_absent(o,o->storage,gen,key("Settings.cfg"));
}
bool marvel_frontend_scope_data_ready(const MarvelFrontendScopeDataOwner*c){
    MarvelFrontendScopeDataOwner*o=(MarvelFrontendScopeDataOwner*)c;
    return o&&o->ready&&!o->failed&&o->scope.ready&&!o->scope.failed&&scope_save(o,&o->save)&&
        (!o->character||(o->input.visual_readonly&&!o->input.controller&&!o->input.gameplay&&o->display_controller.ready&&o->hero_grid.ready));
}
bool marvel_frontend_scope_data_prepare(MarvelFrontendScopeDataOwner*o,const MarvelFrontendScopeDataOps*content,
    uint64_t*serial,uint64_t gen,uint64_t storage,bool character){
    if(!o||o->ready||o->failed||o->phase||!content||!content->read_source||!content->owns_source||!content->animation_masters||
        !serial||*serial>UINT64_MAX-1000||!gen||!storage)return false;
    o->content=content;o->generation=gen;o->storage=storage;o->character=character;
    o->manager_identity=++*serial;o->settings_identity=++*serial;o->phase=1;
    if(!read(o,"Global\\EngineSettings",262144,&o->engine_bytes)||!marvel_cooked_boot_engine_settings(o->engine_bytes,&o->engine)||
        !read(o,"Global\\GameSettings",262144,&o->game_bytes)||marvel_cooked_game_settings_read(o->game_bytes,NULL,&o->game,NULL)!=MARVEL_GAME_SETTINGS_OK||
        !read(o,"Global\\RenderPriorities",65536,&o->priorities)||
        !marvel_source_save_settings_read(o->game_bytes,&o->save_settings)||
        !read(o,"Stages\\StageData",262144,&o->stage_bytes)||!marvel_stage_data_catalog_capture(&o->stage_catalog,o->stage_bytes,o->stages,64,serial))goto fail;
    o->phase=2;
    if(!load_characters(o,serial))goto fail;
    o->phase=3;o->save_ops=(MarvelSourceSaveOps){.ctx=o,.owns_missing_native_slot=save_absent,.owns_catalog=save_catalog,
        .read_cheat_active=cheat,.read_original_dlc_unlocked=dlc};
    if(!marvel_source_save_create_new_visual(&o->save,&o->save_ops,serial,storage,gen,0,0,&o->catalog,&o->stage_catalog,&o->save_settings))goto fail;
    o->phase=4;o->scope_ops=(MarvelFrontendScopeOps){.ctx=o,.owns_source_menu=scope_menu,.owns_source_catalog=scope_stage,
        .owns_source_save=scope_save,.frame_rect=frame_rect};
    if(!menu(o,character?"Menu\\Project\\CharacterSelect":"Menu\\Project\\MissionSelect")||
        !marvel_frontend_render_scope_project(&o->scope,o->menu,gen,serial,&o->scope_ops))goto fail;
    if(!character){
        if(!marvel_frontend_render_scope_mission(&o->scope,&o->stage_catalog,&o->save,o->game.first_stage,o->engine.logical_resolution[0]))goto fail;
    }else{
        if(!marvel_frontend_render_scope_character(&o->scope,&o->stage_catalog,o->game.first_stage,o->engine.max_players)||
           !menu(o,"Menu\\Project\\CharacterSelectPanel"))goto fail;
        for(unsigned i=0;i<4;++i){
            o->panel_ptrs[i]=o->panels+i;
            if(!marvel_frontend_render_scope_project(o->panels+i,o->menu+1,gen,serial,&o->scope_ops)||
                !marvel_frontend_render_scope_panel(o->panels+i,i,o->scope.source_max_players))goto fail;
        }
        o->phase=5;
        MarvelCookedBytes root,menu_input,player_input;
        o->input_ops=(MarvelSourceInputRegistryOps){.ctx=o,.owns_original_content=input_content,.owns_missing_settings=settings_absent,
           .owns_settings_input_defaults=settings_default};
        if(!read(o,"Global\\InputActionSets",65536,&root)||!read(o,"InputActions\\Menu",65536,&menu_input)||
            !read(o,"InputActions\\Player",65536,&player_input)||
            !marvel_source_input_registry_load_visual(&o->input,&o->input_ops,serial,gen,&o->engine,root,menu_input,player_input)||
            !marvel_source_input_registry_fresh_settings(&o->input,o->settings_identity,storage)||
            !marvel_source_default_menu_visual_prepare(&o->display_controller,&o->input,serial)||
            !marvel_source_hero_grid_scope_prepare(&o->hero_grid,&o->scope,&o->catalog,&o->save,o,globals,cheat,dlc))goto fail;
        /* Display owner later associates panel state with disconnected
         * source default display controller. Never register a player. */
    }
    o->phase=6;o->ready=true;if(marvel_frontend_scope_data_ready(o))return true;
fail:o->failed=true;return false;
}
