#include "marvel_stage01_source_global_boot_order.h"
#include <string.h>
static bool fail(MarvelSourceGlobalBootOrder*b){if(b)b->failed=true;return false;}
static bool live(const MarvelSourceGlobalBootOrder*b){
    return b&&b->prepared&&!b->failed&&b->ops&&b->generation&&b->fields.ready&&
        b->ops->owns_original_settings(b->ops->ctx,b->engine,b->game,b->generation)&&
        b->ops->owns_live_boot_epoch(b->ops->ctx,b->generation);
}
static bool visit(MarvelSourceGlobalBootOrder*b,MarvelSourceGlobalBootStep s){
    if(!live(b)||s>=MARVEL_GLOBAL_BOOT_COUNT||b->receipts[s]||!b->ops->visit(b->ops->ctx,s,b->receipts+s)||
       !b->receipts[s]||!b->ops->owns_step(b->ops->ctx,s,b->receipts[s]))return fail(b);
    ++b->visits;return true;
}
static bool range(MarvelSourceGlobalBootOrder*b,MarvelSourceGlobalBootStep a,MarvelSourceGlobalBootStep z){
    for(unsigned i=(unsigned)a;i<=(unsigned)z;i++)if(!visit(b,(MarvelSourceGlobalBootStep)i))return false;
    return true;
}
bool marvel_source_global_boot_prepare(MarvelSourceGlobalBootOrder*b,const MarvelSourceGlobalBootOps*o,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t generation){
    if(!b||b->prepared||b->failed||!o||!generation||!o->owns_original_settings||!o->visit||!o->owns_step||
       !o->read_original_boot_branches||!o->read_actual_asset_packs_enabled||!o->read_actual_preload_state||!o->owns_live_boot_epoch||
       !o->owns_original_settings(o->ctx,e,g,generation)||!o->owns_live_boot_epoch(o->ctx,generation))return false;
    MarvelCookedBootEngineSettings engine={0};MarvelSourceBootFrontendFields fields={0};
    if(!marvel_cooked_boot_engine_settings(e,&engine)||!marvel_source_boot_frontend_fields_read(g,&fields)||engine.save_slots<1)return false;
    *b=(MarvelSourceGlobalBootOrder){.ops=o,.engine=e,.game=g,.generation=generation,.engine_fields=engine,.fields=fields,.prepared=true};
    return true;
}
bool marvel_source_global_boot_start(MarvelSourceGlobalBootOrder*b){
    if(!live(b)||b->initializing||b->initialized||b->start_returned||b->visits)return fail(b);
    /* Actual Paris.Initialize order before StartInit._initializing=true. */
    if(!range(b,MARVEL_GLOBAL_ENGINE_INITIALIZE,MARVEL_GLOBAL_DLC_INIT))return false;
    b->initializing=true;
    if(!range(b,MARVEL_GLOBAL_LEADERBOARDS,MARVEL_GLOBAL_ASSET_PACKS_CREATE))return false;
    bool online,enabled;size_t debug_packs;
    if(!b->ops->read_original_boot_branches(b->ops->ctx,&online,&debug_packs))return fail(b);
    /* Original platform normal source branch enables AssetPackManager, then
     * loads default pack folder and enables selected localized text/VO. */
    if(!visit(b,MARVEL_GLOBAL_ASSET_PACKS_ENABLE))return false;
    if(debug_packs&&!visit(b,MARVEL_GLOBAL_DEBUG_ASSET_PACKS))return false;
    if(!b->ops->read_actual_asset_packs_enabled(b->ops->ctx,&enabled))return fail(b);
    if(enabled&&!range(b,MARVEL_GLOBAL_DEFAULT_ASSET_PACKS,MARVEL_GLOBAL_VO_LANGUAGE_PACK))return false;
    if(!range(b,MARVEL_GLOBAL_DEBUG_LEVEL_MENU,MARVEL_GLOBAL_STAGE_LIST))return false;
    /* Source HandleCustomEntryPoint literal returns input, then actual initial
     * switch request before achievement/combat/character load tail. */
    b->queue_in_flight=true;
    bool queued=visit(b,MARVEL_GLOBAL_INITIAL_CONTEXT);
    b->queue_in_flight=false;if(!queued)return false;b->initial_request_reached=true;
    if(!range(b,MARVEL_GLOBAL_VALIDATE_ACHIEVEMENTS,MARVEL_GLOBAL_ACHIEVEMENTS_INIT))return false;
    if(b->engine_fields.save_slots>1&&!range(b,MARVEL_GLOBAL_MULTI_SAVE_ACHIEVEMENT_INIT,MARVEL_GLOBAL_MULTI_SAVE_REQUEST_LOAD))return false;
    if(online&&!range(b,MARVEL_GLOBAL_ADD_GAME_PACKETS,MARVEL_GLOBAL_NETWORK_CHANNELS))return false;
    if(!range(b,MARVEL_GLOBAL_IAP_INIT,MARVEL_GLOBAL_CHARACTER_MANAGER))return false;
    b->start_returned=true;return true;
}
bool marvel_source_global_boot_finish_init(MarvelSourceGlobalBootOrder*b,bool*out){
    if(!live(b)||!out||!b->start_returned||!b->initial_request_reached)return fail(b);
    *out=false;
    if(b->initialized)return true;
    unsigned state;if(!b->ops->read_actual_preload_state(b->ops->ctx,&state))return fail(b);
    if(state!=63)return true; /* actual original source PreloadState exact */
    if(!visit(b,MARVEL_GLOBAL_LOAD_ALL_SAVES))return false;
    b->initializing=false;b->initialized=true;*out=true;return true;
}
bool marvel_source_global_boot_owns(void*u,const MarvelSourceBootFrontendFields*f,MarvelCookedBytes e,uint64_t gen){
    MarvelSourceGlobalBootOrder*b=u;
    return live(b)&&f==&b->fields&&e.data==b->engine.data&&e.size==b->engine.size&&b->generation==gen&&
       (b->queue_in_flight||b->initial_request_reached)&&b->receipts[MARVEL_GLOBAL_STAGE_LIST]&&
       b->ops->owns_step(b->ops->ctx,MARVEL_GLOBAL_STAGE_LIST,b->receipts[MARVEL_GLOBAL_STAGE_LIST]);
}
bool marvel_source_global_boot_loader_allowed(const MarvelSourceGlobalBootOrder*b){
    return live(b)&&b->start_returned&&b->initial_request_reached&&!b->queue_in_flight&&
       b->receipts[MARVEL_GLOBAL_ATTACK_LIST]&&b->receipts[MARVEL_GLOBAL_SPAWN_SEQUENCE_LIST]&&b->receipts[MARVEL_GLOBAL_CHARACTER_MANAGER]&&
       b->ops->owns_step(b->ops->ctx,MARVEL_GLOBAL_ATTACK_LIST,b->receipts[MARVEL_GLOBAL_ATTACK_LIST])&&
       b->ops->owns_step(b->ops->ctx,MARVEL_GLOBAL_SPAWN_SEQUENCE_LIST,b->receipts[MARVEL_GLOBAL_SPAWN_SEQUENCE_LIST])&&
       b->ops->owns_step(b->ops->ctx,MARVEL_GLOBAL_CHARACTER_MANAGER,b->receipts[MARVEL_GLOBAL_CHARACTER_MANAGER]);
}
