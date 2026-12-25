#include "marvel_product_character_attach_players.h"
#include "marvel_product_source_singletons.h"
#include "marvel_product_player_save_registry.h"
static bool owns_early_constructor(void*u,const MarvelStage01BodyOwner*assets,const MarvelSourcePlayerManager*m)
{
 MarvelProductCharacterPreloadRuntime*r=u;
 MarvelProductGlobalServices*g=r?r->globals:NULL;
 MarvelStage01ProductGlobalData*d=g?g->data:NULL;
 MarvelProductSourceSingletons*s=g?g->source_singletons:NULL;
 /* Read-only source constructor and registration proof. Do NOT replay
  * original GetSingleton/Init just to attach the body metadata owner. */
 return r&&r->prepared&&!r->failed&&r->completed&&r->session&&assets==&r->session->assets&&
    r->session->catalog_only&&SDL_ThreadID()==r->main_thread&&g&&g->constructed&&!g->failed&&d&&
    d->prepared&&!d->failed&&d->players_constructed&&d->players_ready&&d->characters_loaded&&
    m==&d->players&&d->player_manager==m->id&&m->catalog==&d->catalog&&assets->catalog==&d->catalog&&
    assets->catalog_only_origin&&assets->serial==d->serial&&
    s&&s->prepared&&!s->failed&&s->globals==g&&s->generation==g->generation&&s->serial==g->serial&&
    s->player==m->id&&s->character==d->character_manager&&s->ops&&
    s->ops->owns_actual_application(s->ops->ctx,s->generation)&&s->ops->owns_player_manager_type(s->ops->ctx)&&
    marvel_source_players_owns_constructor(m,s->player,true)&&
    d->player_saves&&d->player_saves->globals==g&&marvel_product_player_saves_owns(d->player_saves);
}
bool marvel_product_character_attach_early_players(MarvelProductCharacterPreloadRuntime*r)
{
 return r&&r->session&&r->globals&&r->globals->data&&r->completed&&SDL_ThreadID()==r->main_thread&&
    owns_early_constructor(r,&r->session->assets,&r->globals->data->players)&&
    marvel_product_character_preload_runtime_attach_players(r,r,owns_early_constructor);
}
