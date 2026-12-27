#include "marvel_stage01_product_global_services.h"
#include "marvel_product_stage_data_runtime.h"
#include "marvel_product_player_save_registry.h"
#include "marvel_product_boot_overlays.h"
#include "marvel_product_debug_owner.h"
#include "marvel_product_attack_load_owner.h"
#include "marvel_product_source_singletons.h"
#include "marvel_product_animation_message_owner.h"
#include "marvel_product_achievement_owner.h"
#include <string.h>
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_product_process_ctor.h"
#ifdef TMNX_MARVEL_BINARY_READER_SOURCE
#include "marvel_original_binary_readers.h"
#endif
#endif
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool fail(MarvelProductGlobalServices*s){if(s)s->failed=true;return false;}
static bool live(const MarvelProductGlobalServices*s){return s&&s->prepared&&!s->failed&&s->ops&&
    s->ops->owns_epoch(s->ops->ctx,s->generation);}
bool marvel_product_global_services_bind_singletons(MarvelProductGlobalServices*s,MarvelProductSourceSingletons*a){
 if(!live(s)||s->step_live||s->source_singletons||!a||!a->prepared||a->failed||a->globals!=s||a->player||a->character||a->game_info)return false;
 s->source_singletons=a;return true;
}
bool marvel_product_global_services_bind_attack_load(MarvelProductGlobalServices*s,MarvelProductAttackLoadOwner*a){
 if(!live(s)||s->step_live||s->attack_load||!a||!a->prepared||a->failed||a->globals!=s||a->singleton||SDL_AtomicGet(&a->published))return false;
 s->attack_load=a;return true;
}
bool marvel_product_global_services_ctor_current(const MarvelProductGlobalServices*s,MarvelProductCtorStep v)
{return live(s)&&s->constructor_live&&s->ctor_current==v;}
bool marvel_product_global_services_step_current(const MarvelProductGlobalServices*s,MarvelSourceGlobalBootStep v)
{return live(s)&&s->constructed&&s->step_live&&s->current==v;}
bool marvel_product_global_services_resource_current(void*u,MarvelProductResourceStep v){
    MarvelProductGlobalServices*s=u;
    if(v==MARVEL_PRODUCT_RESOURCE_BUTTON_RENDER_INIT)return marvel_product_global_services_step_current(s,MARVEL_GLOBAL_RENDERER_INIT);
    if(v==MARVEL_PRODUCT_RESOURCE_LOC_INIT)return marvel_product_global_services_step_current(s,MARVEL_GLOBAL_LOC_INIT);
    return v==MARVEL_PRODUCT_RESOURCE_RENDERER_LOAD_FONTS&&marvel_product_global_services_step_current(s,MARVEL_GLOBAL_FONTS);
}
static bool ctor_leaf(MarvelProductGlobalServices*s,MarvelProductCtorStep v,MarvelCookedBytes bytes){
    return s->ops->ctor_visit(s->ops->ctx,v,bytes,s->ctor+v)&&s->ctor[v]&&s->ops->owns_ctor(s->ops->ctx,v,s->ctor[v]);
}
bool marvel_product_global_services_construct(MarvelProductGlobalServices*s)
{
    if(!live(s)||s->constructor_live||s->constructed)return fail(s);
    s->constructor_live=true;
    for(unsigned i=0;i<MARVEL_CTOR_COUNT;++i){
        MarvelProductCtorStep v=(MarvelProductCtorStep)i;s->ctor_current=v;MarvelCookedBytes source={0};
        switch(v){
        case MARVEL_CTOR_ENGINE_SETTINGS:
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
            if(s->binary_process){
                MarvelProductProcessCtor*p=s->binary_process;
                if(p->globals!=s||!marvel_product_process_engine_input_begin(p))return fail(s);
                bool ok=marvel_stage01_product_global_content_read(s->content,key("Global/EngineSettings"),262144,&s->engine)&&
#ifdef TMNX_MARVEL_BINARY_READER_SOURCE
                    s->binary_readers&&s->binary_readers->process==p&&marvel_original_binary_readers_engine_ctor(s->binary_readers,s->engine)&&
#endif
                    marvel_product_process_engine_binary_begin(p,s->engine)&&
#ifdef TMNX_MARVEL_BINARY_READER_SOURCE
                    marvel_original_binary_readers_engine_lookup(s->binary_readers,s->engine)&&marvel_original_binary_readers_owns_engine(s->binary_readers)&&
#endif
                    s->ops->ctor_visit(s->ops->ctx,v,s->engine,&p->engine_binary_identity)&&p->engine_binary_identity&&
                    s->ops->owns_ctor(s->ops->ctx,v,p->engine_binary_identity);
                if(!marvel_product_process_engine_input_end(p,ok)||!marvel_product_process_engine_create_or_load_finish(p))return fail(s);
                /* Original Paris .ctor sets actual EngineSettings singleton
                   only after CreateOrLoad returns. Native source parsed
                   object identity is allocated earlier inside Load. */
                s->ctor[v]=p->engine_binary_identity;
                if(!s->ops->owns_ctor(s->ops->ctx,v,s->ctor[v]))return fail(s);
                continue;
            }
#endif
            if(!marvel_stage01_product_global_content_read(s->content,key("Global/EngineSettings"),262144,&s->engine))return fail(s);
            source=s->engine;break;
        case MARVEL_CTOR_GAME_SETTINGS:
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
            if(s->binary_process){
                MarvelProductProcessCtor*p=s->binary_process;
                if(p->globals!=s||!marvel_product_process_game_input_begin(p))return fail(s);
                bool ok=marvel_stage01_product_global_content_read(s->content,key("Global/GameSettings"),262144,&s->game)&&
                    marvel_product_process_game_binary_begin(p,s->game)&&
                    marvel_stage01_product_global_data_prepare(s->data,s->data_ops,s->content,s->engine,s->game,s->storage,s->serial)&&
                    s->ops->ctor_visit(s->ops->ctx,v,s->game,&p->game_binary_identity)&&p->game_binary_identity&&
                    s->ops->owns_ctor(s->ops->ctx,v,p->game_binary_identity);
                if(!marvel_product_process_game_input_end(p,ok)||!marvel_product_process_game_create_or_load_finish(p))return fail(s);
                s->ctor[v]=p->game_binary_identity;
                if(!s->ops->owns_ctor(s->ops->ctx,v,s->ctor[v]))return fail(s);
                continue;
            }
#endif
            if(!marvel_stage01_product_global_content_read(s->content,key("Global/GameSettings"),262144,&s->game)||
               !marvel_stage01_product_global_data_prepare(s->data,s->data_ops,s->content,s->engine,s->game,s->storage,s->serial))return fail(s);
            source=s->game;break;
        case MARVEL_CTOR_MENU_SETTINGS:
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
            if(s->binary_process){
                MarvelProductProcessCtor*p=s->binary_process;
                if(p->globals!=s||!marvel_product_process_menu_input_begin(p))return fail(s);
                bool ok=marvel_stage01_product_global_menu_source_read(s->data)&&
                    marvel_product_process_menu_binary_begin(p,s->data->menu_source)&&
                    marvel_stage01_product_global_menu_source_decode(s->data)&&
                    s->ops->ctor_visit(s->ops->ctx,v,s->data->menu_source,&p->menu_binary_identity)&&p->menu_binary_identity&&
                    s->ops->owns_ctor(s->ops->ctx,v,p->menu_binary_identity);
                if(!marvel_product_process_menu_input_end(p,ok)||!marvel_product_process_menu_create_or_load_finish(p))return fail(s);
                s->ctor[v]=p->menu_binary_identity;
                if(!s->ops->owns_ctor(s->ops->ctx,v,s->ctor[v]))return fail(s);
                continue;
            }
#endif
            if(!marvel_stage01_product_global_menu_load(s->data))return fail(s);
            source=s->data->menu_source;break;
        case MARVEL_CTOR_ACTION_LOAD:
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
            if(s->binary_process){
                if(!marvel_product_process_action_load(s->binary_process))return fail(s);
                source=s->data->input.root;break;
            }
#endif
            if(!marvel_stage01_product_global_input_load(s->data))return fail(s);
            source=s->data->input.root;break;
        case MARVEL_CTOR_ACTION_RESET:
            if(!marvel_source_input_registry_global_reset(&s->data->input))return fail(s);break;
        default:break;
        }
        if(!ctor_leaf(s,v,source))return fail(s);
        if(v==MARVEL_CTOR_BLOCK_SAVE_LOAD){
            uint64_t settings=0;
            if(!s->ops->read_settings_identity(s->ops->ctx,&settings)||!settings||
               !marvel_stage01_product_global_settings_fresh(s->data,settings))return fail(s);
        }
    }
    s->constructor_live=false;s->constructed=true;return true;
}
bool marvel_product_global_services_identity_begin(MarvelProductGlobalServices*s)
{return live(s)&&s->character_lock&&!SDL_LockMutex(s->character_lock);}
bool marvel_product_global_services_identity_end(MarvelProductGlobalServices*s)
{return s&&s->character_lock&&!SDL_UnlockMutex(s->character_lock);}
static bool immutable_character_catalog(const MarvelProductGlobalServices*s,uint64_t actual)
{
    const MarvelStage01ProductGlobalData*d=s?s->data:NULL;
    return s&&s->source_singletons&&s->source_singletons->globals==s&&
        s->source_singletons->character==actual&&actual&&s->character_singleton==actual&&
        d&&d->generation==s->generation&&d->characters_loaded&&d->inventory_complete&&
        d->character_manager==actual&&d->character_count==15&&d->catalog.sealed&&!d->catalog.failed&&
        d->catalog.manager==actual&&d->catalog.content_owner==s->generation&&d->catalog.count==15;
}
bool marvel_product_global_services_character_singleton(MarvelProductGlobalServices*s)
{
    if(!live(s)||!s->constructed||!s->character_lock)return false;
    /* Original source singleton getter must still be reached for each
     * actual CharacterInfo/VO ParseInfo occurrence. After the exact real
     * constructor and complete source catalog are released, its identity
     * and catalog are immutable. Avoid the unrelated durable-ID allocator
     * mutex on this read; no early construction or synthetic getter. */
    if(atomic_load_explicit(&s->character_read_published,memory_order_acquire)){
        uint64_t actual=0;
        bool ok=immutable_character_catalog(s,s->character_singleton)&&
            marvel_product_source_character_singleton(s->source_singletons,&actual)&&
            immutable_character_catalog(s,actual);
        return ok||fail(s);
    }
    if(SDL_LockMutex(s->character_lock))return false;
    uint64_t actual=0;bool ok=(s->source_singletons?marvel_product_source_character_singleton(s->source_singletons,&actual):s->ops->character_singleton(s->ops->ctx,&actual))&&actual;
    if(ok&&!s->character_singleton){
        /* Actual GetSingleton constructor loads complete folder, may be
         * custom preload worker's first visit before source StartInit tail. */
        ok=marvel_stage01_product_global_character_manager(s->data,actual);
        if(ok)s->character_singleton=actual;
    }else if(ok)ok=actual==s->character_singleton;
    /* Constructor load already checks exact complete source inventory,
     * sorted source rows and actual retained ContentManager ownership.
     * Requalify that real immutable authority at publication. */
    bool publish=ok&&s->source_singletons&&immutable_character_catalog(s,actual);
    if(SDL_UnlockMutex(s->character_lock))ok=false;
    if(ok&&publish){
        /* Complete immutable catalog reproof must not nest an additional
         * content lock inside the global durable identity lock. */
        if(!marvel_stage01_product_global_owns_catalog(s->data,&s->data->catalog))return fail(s);
        atomic_store_explicit(&s->character_read_published,true,memory_order_release);
    }
    return ok||fail(s);
}
bool marvel_product_global_services_player_singleton(MarvelProductGlobalServices*s)
{
    if(!live(s)||!s->constructed)return fail(s);
    /* Original PlayerManager getter is read-only after source ctor/Init.
     * Actual normal source early Popup constructor and four SaveGame
     * registrations precede all native preload worker publication.
     * Preserve exact real getter occurrence and same retained complete
     * catalog/Save authority, without taking the common durable identity
     * mutex on every Renderer/Popup/Menu/PlayerManager source Tick. */
    MarvelStage01ProductGlobalData*d=s->data;
    if(s->source_singletons&&d&&d->players_constructed&&d->players_ready&&d->characters_loaded&&d->player_saves&&d->player_saves->initialized&&!d->player_saves->initializing){
        MarvelSourcePlayerManager*m=&d->players;uint64_t actual=0;
        bool ok=s->source_singletons->player&&s->source_singletons->player==d->player_manager&&
            marvel_product_source_player_singleton(s->source_singletons,&actual)&&actual==d->player_manager&&
            /* Same constructor structural gates; exact catalog proof
             * follows once below through actual four Save registry. */
            m->id==actual&&!m->failed&&!m->class_empty_only&&m->serial==s->serial&&m->catalog==&d->catalog&&
            m->ops==&d->player_ops&&m->ops->ctx==d&&m->ops->owns_catalog==marvel_stage01_product_global_owns_catalog&&
            marvel_product_player_saves_owns(d->player_saves);
        return ok||fail(s);
    }
    if(!marvel_product_global_services_identity_begin(s))return fail(s);
    uint64_t actual=0;bool ok=(s->source_singletons?marvel_product_source_player_singleton(s->source_singletons,&actual):s->ops->player_singleton(s->ops->ctx,&actual))&&actual;
    if(ok&&!s->data->players_constructed){
        /* Original GetSingleton publishes actual ctor before virtual Init,
         * then SaveGame(i).Reset reaches nested CharacterManager. */
        ok=marvel_stage01_product_global_players_prepare(s->data,actual)&&s->data->player_saves&&
           marvel_product_player_saves_init(s->data->player_saves);
    }else if(ok)ok=actual==s->data->player_manager&&marvel_source_players_owns_constructor(&s->data->players,actual,false)&&
        s->data->players_ready==s->data->characters_loaded&&s->data->player_saves&&
        (s->data->player_saves->initializing||marvel_product_player_saves_owns(s->data->player_saves));
    if(!marvel_product_global_services_identity_end(s))ok=false;return ok||fail(s);
}
static bool settings(void*u,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t gen){
    MarvelProductGlobalServices*s=u;
    return live(s)&&s->constructed&&gen==s->generation&&e.data==s->engine.data&&e.size==s->engine.size&&
        g.data==s->game.data&&g.size==s->game.size&&marvel_stage01_product_global_content_owns(s->content,key("Global/EngineSettings"),e,gen)&&
        marvel_stage01_product_global_content_owns(s->content,key("Global/GameSettings"),g,gen);
}
static bool step(void*u,MarvelSourceGlobalBootStep v,uint64_t receipt){
    MarvelProductGlobalServices*s=u;
    if(!live(s)||!s->constructed||v>=MARVEL_GLOBAL_BOOT_COUNT||!receipt||s->receipt[v]!=receipt)return false;
    switch(v){
    case MARVEL_GLOBAL_RENDERER_INIT:
        return marvel_product_frontend_buttons_owns(s->frontend,s->buttons)&&
            s->ops->owns_renderer_init(s->ops->ctx,s->renderer_prefix,s->renderer_tail,s->buttons);
    case MARVEL_GLOBAL_CONTEXT_MANAGER_INIT:if(s->overlays)return s->ops->owns_context_manager_init_render_targets(s->ops->ctx,s->context_targets)&&marvel_product_boot_overlays_context_owns(s->overlays,receipt)&&s->ops->owns_game_context_init(s->ops->ctx,s->context_audio_class,s->context_tail);break;
    case MARVEL_GLOBAL_DLC_INIT:if(s->overlays)return marvel_product_boot_overlays_dlc_owns(s->overlays,receipt);break;
    case MARVEL_GLOBAL_VALIDATE_ACHIEVEMENTS:case MARVEL_GLOBAL_ADD_ACHIEVEMENT_ROWS:case MARVEL_GLOBAL_ACHIEVEMENTS_INIT:if(s->achievements)return marvel_product_achievement_owns(s->achievements,v,receipt);break;
    case MARVEL_GLOBAL_DEBUG_LEVEL_MENU:case MARVEL_GLOBAL_DEBUG_SAVE_MENU:case MARVEL_GLOBAL_DEBUG_NETWORK_MENU:
    case MARVEL_GLOBAL_CHEAT_MENU:case MARVEL_GLOBAL_PARIS_CHEATS:case MARVEL_GLOBAL_DEBUG_STATS:
        if(s->debug){uint64_t actual=0;return marvel_product_debug_owns_step(s->debug,v,&actual)&&actual==receipt;}break;
    case MARVEL_GLOBAL_ANIMATION_MESSAGE_INIT:if(s->animation_message)return marvel_product_animation_message_owns(s->animation_message)&&s->animation_message->singleton==receipt;break;
    case MARVEL_GLOBAL_GAMEINFO_INIT:if(s->source_singletons)return marvel_product_source_game_info_owns(s->source_singletons,receipt);break;
    case MARVEL_GLOBAL_PRELOADED_NAMES:if(s->source_singletons){uint64_t actual=0;return marvel_product_source_preloaded_names_owns(s->source_singletons,&actual)&&actual==receipt;}break;
    case MARVEL_GLOBAL_LOC_INIT:return marvel_product_frontend_loc_owns(s->frontend,receipt);
    case MARVEL_GLOBAL_FONTS:return marvel_product_frontend_fonts_owns(s->frontend,receipt);
    case MARVEL_GLOBAL_PRELOAD_START:return marvel_source_preload_owns_start(s->preload,receipt);
    case MARVEL_GLOBAL_STAGE_LIST:return s->data->stage_loaded&&s->data->stage_catalog.live&&receipt==s->data->stage_catalog.generation&&
        (!s->stage_data_runtime?(!s->stage_challenges):marvel_product_stage_data_runtime_owns_loaded(s->stage_data_runtime));
    case MARVEL_GLOBAL_ATTACK_LIST:if(s->attack_load)return marvel_product_attack_load_owns(s->attack_load,receipt);break;
    case MARVEL_GLOBAL_CHARACTER_MANAGER:return s->data->characters_loaded&&s->character_singleton&&
        (s->source_singletons?marvel_product_source_character_owns_init(s->source_singletons,s->character_singleton,s->character_init):s->ops->owns_character_init(s->ops->ctx,s->character_singleton,s->character_init));
    case MARVEL_GLOBAL_LOAD_ALL_SAVES:return marvel_stage01_product_global_save_requests_owns(s->data)&&receipt==s->data->save.save.id;
    default:break;
    }
    return s->local&&marvel_product_local_services_supports(v)?marvel_product_local_services_owns(s->local,v,receipt):s->ops->owns_external(s->ops->ctx,v,receipt);
}
static bool visit(void*u,MarvelSourceGlobalBootStep v,uint64_t*out){
    MarvelProductGlobalServices*s=u;
    if(!live(s)||!s->constructed||s->step_live||!out||v>=MARVEL_GLOBAL_BOOT_COUNT||v==MARVEL_GLOBAL_INITIAL_CONTEXT||s->receipt[v])return fail(s);
    s->step_live=true;s->current=v;uint64_t actual=0;bool ok=false;
    switch(v){
    case MARVEL_GLOBAL_RENDERER_INIT:
        ok=s->ops->renderer_init_prefix(s->ops->ctx,&s->renderer_prefix)&&s->renderer_prefix&&
           marvel_product_frontend_buttons_init(s->frontend,&s->buttons)&&s->buttons&&
           s->ops->renderer_init_tail(s->ops->ctx,&s->renderer_tail)&&s->renderer_tail&&
           s->ops->owns_renderer_init(s->ops->ctx,s->renderer_prefix,s->renderer_tail,s->buttons);
        actual=s->renderer_tail;break;
    case MARVEL_GLOBAL_CONTEXT_MANAGER_INIT:
        ok=s->overlays?s->ops->game_context_init_audio_event_class(s->ops->ctx,&s->context_audio_class)&&s->context_audio_class&&s->ops->context_manager_init_render_targets(s->ops->ctx,&s->context_targets)&&s->context_targets&&marvel_product_boot_overlays_context_init(s->overlays,&actual)&&s->ops->game_context_init_tail(s->ops->ctx,&s->context_tail)&&s->context_tail&&s->ops->owns_game_context_init(s->ops->ctx,s->context_audio_class,s->context_tail):s->ops->visit_external(s->ops->ctx,v,&actual);break;
    case MARVEL_GLOBAL_DLC_INIT:ok=s->overlays?marvel_product_boot_overlays_dlc_init(s->overlays,&actual):s->ops->visit_external(s->ops->ctx,v,&actual);break;
    case MARVEL_GLOBAL_VALIDATE_ACHIEVEMENTS:case MARVEL_GLOBAL_ADD_ACHIEVEMENT_ROWS:case MARVEL_GLOBAL_ACHIEVEMENTS_INIT:
        ok=s->achievements?marvel_product_achievement_visit(s->achievements,v,&actual):s->ops->visit_external(s->ops->ctx,v,&actual);break;
    case MARVEL_GLOBAL_DEBUG_LEVEL_MENU:case MARVEL_GLOBAL_DEBUG_SAVE_MENU:case MARVEL_GLOBAL_DEBUG_NETWORK_MENU:
    case MARVEL_GLOBAL_CHEAT_MENU:case MARVEL_GLOBAL_PARIS_CHEATS:case MARVEL_GLOBAL_DEBUG_STATS:
        ok=s->debug?(marvel_product_debug_visit(s->debug,v)&&marvel_product_debug_owns_step(s->debug,v,&actual)):s->ops->visit_external(s->ops->ctx,v,&actual);break;
    case MARVEL_GLOBAL_ANIMATION_MESSAGE_INIT:
        ok=s->animation_message?(s->read_actual_animation_message_singleton(s->ops->ctx,&actual)&&actual&&
            marvel_product_animation_message_init(s->animation_message,s->animation_message_ops,actual)):s->ops->visit_external(s->ops->ctx,v,&actual);break;
    case MARVEL_GLOBAL_GAMEINFO_INIT:
        ok=s->source_singletons?marvel_product_source_game_info_init(s->source_singletons,&actual):(s->local?marvel_product_local_services_visit(s->local,v,&actual):s->ops->visit_external(s->ops->ctx,v,&actual));break;
    case MARVEL_GLOBAL_PRELOADED_NAMES:
        ok=s->source_singletons?(s->overlays&&marvel_product_source_preloaded_names(s->source_singletons,s->overlays->manager,&actual)):s->ops->visit_external(s->ops->ctx,v,&actual);break;
    case MARVEL_GLOBAL_LOC_INIT:ok=marvel_product_frontend_loc_init(s->frontend,&actual);break;
    case MARVEL_GLOBAL_FONTS:ok=s->debug_font_spec&&marvel_product_frontend_fonts_init_with_debug(s->frontend,s->font_specs,s->font_count,s->debug_font_spec,s->font_cache,&actual);break;
    case MARVEL_GLOBAL_PRELOAD_START:
        ok=s->preload->prepared&&s->preload->generation==s->generation&&marvel_source_preload_start(s->preload);
        if(ok)actual=s->preload->workers[0].id;break;
    case MARVEL_GLOBAL_STAGE_LIST:
        if(!marvel_product_global_services_identity_begin(s))return fail(s);
        ok=marvel_stage01_product_global_stage_list(s->data);
        if(!marvel_product_global_services_identity_end(s))ok=false;
        /* Actual source StageList.Load -> Setup under same global owner.
           Real source child ctor visits and original reverse debug/forward
           Init/forward Setup occur before this source step completes. */
        if(ok&&s->stage_data_runtime)ok=s->stage_challenges&&marvel_stage01_product_challenges_capture(s->stage_challenges)&&
            marvel_product_stage_data_runtime_load_setup(s->stage_data_runtime);
        if(ok)actual=s->data->stage_catalog.generation;break;
    case MARVEL_GLOBAL_ATTACK_LIST:
        ok=s->attack_load?marvel_product_attack_load_visit(s->attack_load,&actual):s->ops->visit_external(s->ops->ctx,v,&actual);break;
    case MARVEL_GLOBAL_CHARACTER_MANAGER:
        ok=marvel_product_global_services_character_singleton(s)&&
            (s->source_singletons?marvel_product_source_character_init(s->source_singletons,s->character_singleton,&s->character_init):s->ops->character_noneditor_init(s->ops->ctx,s->character_singleton,&s->character_init));
        actual=s->character_init;break;
    case MARVEL_GLOBAL_LOAD_ALL_SAVES:
        ok=marvel_stage01_product_global_request_save(s->data);if(ok)actual=s->data->save.save.id;break;
    default:ok=s->local&&marvel_product_local_services_supports(v)?marvel_product_local_services_visit(s->local,v,&actual):s->ops->visit_external(s->ops->ctx,v,&actual);break;
    }
    s->step_live=false;if(!ok||!actual)return fail(s);
    s->receipt[v]=actual;if(!step(s,v,actual))return fail(s);
    *out=actual;return true;
}
static bool branches(void*u,bool*v,size_t*n){
    MarvelProductGlobalServices*s=u;bool actual,typed;MarvelCookedBytes raw={0};
    if(!live(s)||!v||!n||!marvel_cooked_boot_engine_has_online_multiplayer(s->engine,&typed,&raw)||
       raw.size!=1||!s->ops->read_boot_branches(s->ops->ctx,&actual,n)||actual!=typed)return false;
    *v=typed;return true;
}
static bool packs(void*u,bool*v){MarvelProductGlobalServices*s=u;return live(s)&&(s->local?marvel_product_local_services_read_packs_enabled(s->local,v):s->ops->read_asset_pack_enabled(s->ops->ctx,v));}
static bool preload(void*u,unsigned*v){MarvelProductGlobalServices*s=u;return live(s)&&marvel_source_preload_read_original_state(s->preload,v);}
static bool epoch(void*u,uint64_t g){MarvelProductGlobalServices*s=u;return live(s)&&s->generation==g;}
bool marvel_product_global_services_prepare(MarvelProductGlobalServices*s,const MarvelProductGlobalServicesOps*p,
    MarvelStage01ProductGlobalData*d,const MarvelStage01ProductGlobalDataOps*data_ops,MarvelStage01ProductGlobalContent*c,
    MarvelProductFrontendContentOwner*f,MarvelSourcePreloadOwner*pre,const MarvelFrontendFontManifestSpec*fonts,size_t n,size_t cache,
    uint64_t gen,uint64_t storage,uint64_t*serial)
{
    if(!s||s->prepared||s->failed||!p||!d||!data_ops||!c||!f||!pre||!fonts||n!=8||!cache||!gen||!storage||!serial||
       !p->owns_epoch||!p->ctor_visit||!p->owns_ctor||!p->read_settings_identity||!p->visit_external||!p->owns_external||
       !p->renderer_init_prefix||!p->renderer_init_tail||!p->owns_renderer_init||
       !p->character_singleton||!p->player_singleton||!p->character_noneditor_init||!p->owns_character_init||!p->read_boot_branches||
       !p->read_asset_pack_enabled||!p->owns_epoch(p->ctx,gen)||!c->prepared||c->generation!=gen||!f->prepared||f->generation!=gen||
       (pre->prepared&&pre->generation!=gen))return false;
    s->ops=p;s->data=d;s->data_ops=data_ops;s->content=c;s->frontend=f;s->preload=pre;s->font_specs=fonts;s->font_count=n;
    s->font_cache=cache;s->generation=gen;s->storage=storage;s->serial=serial;s->character_lock=SDL_CreateMutex();
    if(!s->character_lock)return fail(s);
    atomic_init(&s->character_read_published,false);
    s->boot_ops=(MarvelSourceGlobalBootOps){s,settings,visit,step,branches,packs,preload,epoch};s->prepared=true;return true;
}
static bool before_later_bind(MarvelProductGlobalServices*s)
{
    if(!live(s)||s->step_live)return false;
    for(unsigned i=0;i<MARVEL_GLOBAL_BOOT_COUNT;++i){
       const bool skip=s->start_prefix_complete&&((i==MARVEL_GLOBAL_DEBUG_ASSET_PACKS&&!s->start_prefix_debug_packs)||
          (i>=MARVEL_GLOBAL_DEFAULT_ASSET_PACKS&&i<=MARVEL_GLOBAL_VO_LANGUAGE_PACK&&!s->start_prefix_packs));
       if(s->initialize_renderer_prefix_complete&&!skip&&i<=(s->start_prefix_complete?MARVEL_GLOBAL_FONTS:s->initialize_context_prefix_complete?MARVEL_GLOBAL_DLC_INIT:MARVEL_GLOBAL_RENDERER_INIT)){
          if(!s->receipt[i]||!step(s,(MarvelSourceGlobalBootStep)i,s->receipt[i]))return false;
       }else if(s->receipt[i])return false;
    }
    return true;
}
bool marvel_product_global_services_commit_renderer_prefix(MarvelProductGlobalServices*s,const MarvelSourceGlobalBootOrder*b)
{
    if(!live(s)||!s->constructed||s->step_live||s->initialize_renderer_prefix_complete||
       !b||b->ops!=&s->boot_ops||b->generation!=s->generation||
       !marvel_source_global_boot_renderer_prefix_owns(b))return false;
    for(unsigned i=0;i<MARVEL_GLOBAL_BOOT_COUNT;++i)if(s->receipt[i]!=b->receipts[i])return false;
    s->initialize_renderer_prefix_complete=true;return before_later_bind(s);
}
bool marvel_product_global_services_commit_context_prefix(MarvelProductGlobalServices*s,const MarvelSourceGlobalBootOrder*b)
{
    if(!live(s)||!s->constructed||s->step_live||!s->initialize_renderer_prefix_complete||s->initialize_context_prefix_complete||
       !b||b->ops!=&s->boot_ops||b->generation!=s->generation||
       !marvel_source_global_boot_context_prefix_owns(b))return false;
    for(unsigned i=0;i<MARVEL_GLOBAL_BOOT_COUNT;++i)if(s->receipt[i]!=b->receipts[i])return false;
    s->initialize_context_prefix_complete=true;return before_later_bind(s);
}
bool marvel_product_global_services_commit_start_prefix(MarvelProductGlobalServices*s,const MarvelSourceGlobalBootOrder*b)
{
 if(!live(s)||!s->constructed||s->step_live||!s->initialize_context_prefix_complete||s->start_prefix_complete||
    !b||b->ops!=&s->boot_ops||b->generation!=s->generation||!marvel_source_global_boot_start_prefix_owns(b))return false;
 for(unsigned i=0;i<MARVEL_GLOBAL_BOOT_COUNT;++i)if(s->receipt[i]!=b->receipts[i])return false;
 s->start_prefix_debug_packs=b->start_prefix_debug_packs;s->start_prefix_packs=b->start_prefix_packs;
 s->start_prefix_complete=true;return before_later_bind(s);
}
bool marvel_product_global_services_bind_context_prefix(MarvelProductGlobalServices*s,MarvelProductBootOverlays*b)
{
    if(!live(s)||s->overlays||s->achievements||!s->initialize_renderer_prefix_complete||s->initialize_context_prefix_complete||
       !s->local||!b||!b->prepared||b->failed||b->globals!=s||b->generation!=s->generation||
       !s->ops->game_context_init_audio_event_class||!s->ops->context_manager_init_render_targets||
       !s->ops->owns_context_manager_init_render_targets||!s->ops->game_context_init_tail||!s->ops->owns_game_context_init||
       !before_later_bind(s))return false;
    s->overlays=b;return true;
}
bool marvel_product_global_services_bind_debug_font(MarvelProductGlobalServices*s,const MarvelFrontendFontManifestSpec*spec){
    if(!live(s)||!spec||s->debug_font_spec||s->step_live||s->frontend->fonts_ready)return false;
    if(!before_later_bind(s))return false;
    s->debug_font_spec=spec;return true;
}
bool marvel_product_global_services_save_complete(MarvelProductGlobalServices*s)
{return live(s)&&s->constructed&&marvel_stage01_product_global_load_save(s->data);}

bool marvel_product_global_services_bind_local(MarvelProductGlobalServices*s,MarvelProductLocalServices*l){
    if(!live(s)||s->local||s->step_live||!l||!l->prepared||l->failed||l->epoch!=s->generation||
       !l->ops||!l->ops->owns_epoch(l->ops->ctx,l->epoch)||!l->network)return false;
    for(size_t i=0;i<MARVEL_GLOBAL_BOOT_COUNT;i++)if(s->receipt[i])return false;
    s->local=l;return true;
}

bool marvel_product_global_services_bind_source_extras(MarvelProductGlobalServices*s,MarvelProductBootOverlays*b,MarvelProductAchievementOwner*a){
    if(!live(s)||(s->overlays&&s->overlays!=b)||s->achievements||s->step_live||!s->local||!b||!b->prepared||b->failed||b->globals!=s||b->generation!=s->generation||
       !a||!a->prepared||a->failed||a->globals!=s||a->local!=s->local||a->epoch!=s->generation||
       !s->ops->game_context_init_audio_event_class||!s->ops->context_manager_init_render_targets||!s->ops->owns_context_manager_init_render_targets||!s->ops->game_context_init_tail||!s->ops->owns_game_context_init)return false;
    if(!before_later_bind(s))return false;
    s->overlays=b;s->achievements=a;return true;
}

bool marvel_product_global_services_bind_debug_animation(MarvelProductGlobalServices*s,MarvelProductDebugOwner*d,
 MarvelProductAnimationMessageOwner*m,const MarvelProductAnimationMessageOwnerOps*o,bool(*read)(void*,uint64_t*)){
 if(!live(s)||s->step_live||s->debug||s->animation_message||!d||!d->prepared||d->failed||d->count||
 !m||m->initialized||m->failed||!o||!read)return false;
 s->debug=d;s->animation_message=m;s->animation_message_ops=o;s->read_actual_animation_message_singleton=read;return true;
}

bool marvel_product_global_services_bind_stage_data_runtime(MarvelProductGlobalServices*s,MarvelStage01ProductChallengeOwner*q,MarvelProductStageDataRuntime*r)
{
 if(!s||!s->prepared||!s->constructed||s->failed||s->step_live||s->stage_challenges||s->stage_data_runtime||
    s->data->stage_loaded||s->receipt[MARVEL_GLOBAL_STAGE_LIST]||!q||!q->prepared||q->captured||q->failed||
    q->globals!=s||q->generation!=s->generation||!r||!r->prepared||r->failed||r->first_complete||r->count||
    r->globals!=s||r->children!=q)return false;
 s->stage_challenges=q;s->stage_data_runtime=r;return true;
}
