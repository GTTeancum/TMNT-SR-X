#include "marvel_product_player_save_registry.h"
static bool live(const MarvelProductPlayerSaveRegistry*r){
 return r&&r->prepared&&!r->failed&&r->ops&&r->globals&&r->globals->prepared&&!r->globals->failed&&
 r->globals->data&&r->globals->data->prepared&&!r->globals->data->failed;
}
static bool fail(MarvelProductPlayerSaveRegistry*r){if(r)r->failed=true;return false;}
static MarvelSourceSaveOwner*row(MarvelProductPlayerSaveRegistry*r,unsigned i){
 if(!r||!r->globals||!r->globals->data||i>=4)return NULL;
 return i?r->additional+i-1:&r->globals->data->save;
}
static bool registered(const MarvelProductPlayerSaveRegistry*r,unsigned i){
 if(!live(r)||i>=r->registered||i>=4||!r->receipts[i])return false;
 const MarvelSourceSaveOwner*o=row((MarvelProductPlayerSaveRegistry*)r,i);
 const MarvelSourceSaveGame*s=&o->save;const MarvelStage01ProductGlobalData*d=r->globals->data;
 if(!o->source_product_ctor||!o->source_ctor_complete||!o->live||o->failed||o->visual_readonly||o->source_version!=7||
 !s->id||s->player_index!=i||s->save_slot||s->catalog!=&d->catalog||s->generation!=d->generation||s->storage!=d->storage||
 s->hero_count!=d->catalog.count||!r->ops->owns_registered_save(r->ops->ctx,i,s,r->receipts[i]))return false;
 for(size_t j=0;j<s->hero_count;++j)if(!s->heroes[j].id||s->heroes[j].character!=d->catalog.rows[j]->character_info)return false;
 return true;
}
bool marvel_product_player_saves_prepare(MarvelProductPlayerSaveRegistry*r,const MarvelProductPlayerSaveRegistryOps*o,MarvelProductGlobalServices*g){
 if(!r||r->prepared||r->failed||!o||!g||!g->constructed||g->failed||!g->data||g->data->engine.max_players!=4||
 g->data->engine.save_slots!=1||!g->data->engine.share_save_per_account||!o->owns_original_manager_init||
 !o->owns_original_save_ctor||!o->register_original_save||!o->owns_registered_save||!o->owns_actual_request_visit||
 !o->owns_actual_missing_load_visit)return false;
 *r=(MarvelProductPlayerSaveRegistry){.ops=o,.globals=g,.prepared=true};return live(r);
}
bool marvel_product_player_saves_init(MarvelProductPlayerSaveRegistry*r){
 if(!live(r)||r->initializing||r->initialized||r->registered||r->requested||r->completed)return fail(r);
 MarvelStage01ProductGlobalData*d=r->globals->data;
 if(!d->players_constructed||d->players.count||!marvel_source_players_owns_constructor(&d->players,d->player_manager,true)||
 !r->ops->owns_original_manager_init(r->ops->ctx,d->player_manager,&d->players)||
 !marvel_stage01_product_global_prepare_save_ops(d))return fail(r);
 r->initializing=true;
 for(unsigned i=0;i<4;++i){
    MarvelSourceSaveOwner*o=row(r,i);r->constructing=i;
    /* Actual SaveGame instance allocation before its virtual Reset reaches
     * CharacterManager ctor/getter. The original manager is already
     * published, so nested source ctor is authentic, not preload. */
    if(!marvel_source_save_product_ctor_begin(o,&d->save_ops,d->serial,d->storage,d->generation,i,0,&d->save_settings)||
       !r->ops->owns_original_save_ctor(r->ops->ctx,d->player_manager,i,&o->save)||
       !marvel_product_global_services_character_singleton(r->globals)||
       !marvel_source_save_product_ctor_finish(o,d->serial,&d->catalog,d,marvel_stage01_product_global_owns_catalog)||
       !r->ops->register_original_save(r->ops->ctx,i,&o->save,r->receipts+i)||!r->receipts[i])return fail(r);
    for(unsigned j=0;j<i;++j)if(r->receipts[j]==r->receipts[i]||row(r,j)->save.id==o->save.id)return fail(r);
    ++r->registered;if(!registered(r,i))return fail(r);
 }
 r->initializing=false;r->initialized=true;return marvel_product_player_saves_owns(r)||fail(r);
}
bool marvel_product_player_saves_owns(const MarvelProductPlayerSaveRegistry*r){
 if(!live(r)||!r->initialized||r->initializing||r->registered!=4||!r->globals->data->players_ready||
 !marvel_stage01_product_global_owns_catalog(r->globals->data,&r->globals->data->catalog))return false;
 for(unsigned i=0;i<4;++i)if(!registered(r,i))return false;
 return true;
}
MarvelSourceSaveOwner*marvel_product_player_saves_find(MarvelProductPlayerSaveRegistry*r,uint64_t id){
 if(!live(r)||!id)return NULL;
 for(unsigned i=0;i<r->registered;++i){MarvelSourceSaveOwner*o=row(r,i);if(o->save.id==id&&registered(r,i))return o;}
 return NULL;
}
bool marvel_product_player_saves_request(MarvelProductPlayerSaveRegistry*r){
 if(!marvel_product_player_saves_owns(r)||r->request_started||r->requested||r->completed||
 !marvel_product_global_services_step_current(r->globals,MARVEL_GLOBAL_LOAD_ALL_SAVES)||!r->globals->data->stage_loaded)return fail(r);
 r->request_started=true;
 for(unsigned i=0;i<4;++i){MarvelSourceSaveOwner*o=row(r,i);
 if(!r->ops->owns_actual_request_visit(r->ops->ctx,i,&o->save)||
 !marvel_source_save_product_request(o,&r->globals->data->stage_catalog))return fail(r);++r->requested;}
 return marvel_product_player_saves_owns_requests(r)||fail(r);
}
bool marvel_product_player_saves_owns_requests(const MarvelProductPlayerSaveRegistry*r){
 if(!marvel_product_player_saves_owns(r)||!r->request_started||r->requested!=4||r->completed>4)return false;
 for(unsigned i=0;i<4;++i){const MarvelSourceSaveOwner*o=row((MarvelProductPlayerSaveRegistry*)r,i);
 if(o->save.stages!=&r->globals->data->stage_catalog||o->save.loaded||
    (i<r->completed?(!o->source_load_complete||o->pending_source_load||o->save.request_load):
      (o->source_load_complete||!o->pending_source_load||!o->save.request_load)))return false;}
 return true;
}
bool marvel_product_player_saves_owns_load(const MarvelProductPlayerSaveRegistry*r,const MarvelSourceSaveGame*s){
 return live(r)&&r->load_started&&r->completed<4&&s&&r->current_loading==s&&s==&row((MarvelProductPlayerSaveRegistry*)r,r->completed)->save&&
 r->ops->owns_actual_missing_load_visit(r->ops->ctx,r->completed,s);
}
bool marvel_product_player_saves_finish_missing(MarvelProductPlayerSaveRegistry*r){
 if(!marvel_product_player_saves_owns_requests(r)||r->load_started||r->completed)return fail(r);
 r->load_started=true;
 /* Called from actual SaveSystem.Load visit under actual source lock and
  * native storage path authority for every row. Shared source filename
  * does not collapse four original instances or their DoneLoading9. */
 for(unsigned i=0;i<4;++i){MarvelSourceSaveOwner*o=row(r,i);r->current_loading=&o->save;
 if(!marvel_product_player_saves_owns_load(r,&o->save)||!r->globals->data->ops->owns_missing_save_completion(r->globals->data->ops->ctx,&o->save)||
 !marvel_source_save_finish_missing(o)||o->save.loaded||!o->save.ready||o->save.accepted_eula||o->save.used)return fail(r);
 ++r->completed;r->current_loading=NULL;}
 r->load_started=false;return marvel_product_player_saves_owns_requests(r)||fail(r);
}
