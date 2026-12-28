#!/usr/bin/env python3
from pathlib import Path
import sys
p=Path(sys.argv[1])/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:100])
 return s.replace(a,b,1)
a=p/'marvel_product_source_singletons.h';s=a.read_text()
s=one(s,'uint64_t generation,*serial,player,character,game_info,names,context_manager;','''uint64_t generation,*serial,player,character,game_info,names,context_manager;
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
 uint64_t player_reserved;bool player_ctor_pending,player_published;
#endif''')
s=one(s,'bool marvel_product_source_player_singleton(void*,uint64_t*);','''bool marvel_product_source_player_singleton(void*,uint64_t*);
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
 bool marvel_product_source_player_publish(MarvelProductSourceSingletons*,uint64_t);
#endif''')
a.write_text(s)
a=p/'marvel_product_source_singletons.c';s=a.read_text()
s=one(s,'if(!s->player&&!alloc(s,&s->player))return fail(s);','''#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
 /* Original #10290 new PlayerManager first, then static field store,
    then virtual Init. Keep the internal allocation identity distinct
    from actual published singleton until native original ctor returns. */
 if(!s->player){
  if(s->player_ctor_pending||s->player_reserved||s->player_published||!alloc(s,&s->player_reserved))return fail(s);
  s->player_ctor_pending=true;*out=s->player_reserved;return true;
 }
 if(!s->player_published||s->player_ctor_pending||s->player_reserved!=s->player)return fail(s);
#else
 if(!s->player&&!alloc(s,&s->player))return fail(s);
#endif''')
s=one(s,'bool marvel_product_source_character_singleton(void*u,uint64_t*out){','''#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
bool marvel_product_source_player_publish(MarvelProductSourceSingletons*s,uint64_t id){
 if(!live(s)||!id||s->player||!s->player_ctor_pending||s->player_published||s->player_reserved!=id||
    !s->ops->owns_player_manager_type(s->ops->ctx)||!s->ops->owns_player_manager_getter(s->ops->ctx))return false;
 const MarvelStage01ProductGlobalData*d=s->globals->data;
 if(!d||!d->players_constructed||d->players_ready||d->player_manager!=id||
    !marvel_source_players_owns_constructor(&d->players,id,true)||!d->players.source_net_sync_identity||
    !d->players.source_player_list_identity||d->players.source_net_sync_identity==d->players.source_player_list_identity)return false;
 s->player=id;s->player_ctor_pending=false;s->player_published=true;return true;
}
#endif
bool marvel_product_source_character_singleton(void*u,uint64_t*out){''')
a.write_text(s)
a=p/'marvel_stage01_product_global_services.c';s=a.read_text()
s=one(s,'''ok=marvel_stage01_product_global_players_prepare(s->data,actual)&&s->data->player_saves&&
           marvel_product_player_saves_init(s->data->player_saves);''','''ok=marvel_stage01_product_global_players_prepare(s->data,actual)&&s->data->player_saves&&
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
           s->source_singletons&&marvel_product_source_player_publish(s->source_singletons,actual)&&
#endif
           marvel_product_player_saves_init(s->data->player_saves);''')
a.write_text(s)
a=p/'marvel_product_native_context_main.c';s=a.read_text()
s=one(s,'a->singletons.failed||a->singletons.player||a->singletons.character||g->data->player_saves','''a->singletons.failed||a->singletons.player||a->singletons.character||
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
    a->singletons.player_reserved||a->singletons.player_ctor_pending||a->singletons.player_published||
#endif
    g->data->player_saves''')
s=one(s,'a->singletons.player&&a->singletons.player==a->data.player_manager&&!a->data.players.count&&','''a->singletons.player&&a->singletons.player==a->data.player_manager&&!a->data.players.count&&
  a->singletons.player_reserved==a->singletons.player&&a->singletons.player_published&&!a->singletons.player_ctor_pending&&''')
s=one(s,'identity[53]=a->character_directory_reached;identity[0]=100;','identity[53]=a->character_directory_reached;identity[54]=(uint32_t)a->singletons.player_reserved;identity[55]=a->singletons.player_published;identity[56]=!a->singletons.player_ctor_pending;identity[0]=100;')
a.write_text(s)
