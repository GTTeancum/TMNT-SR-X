#!/usr/bin/env python3
from pathlib import Path
import sys
q=Path(sys.argv[1]);p=q/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:100])
 return s.replace(a,b,1)
a=p/'marvel_product_native_context_main.c';s=a.read_text()
s=one(s,'volatile uint32_t marvel_smoke_record[1088];','volatile uint32_t marvel_smoke_record[1152];')
s=one(s,'marvel_source_players_owns_constructor(&a->data.players,a->data.player_manager,true)&&\n  marvel_original_product_messages_owns_player_2_1','''marvel_source_players_owns_constructor(&a->data.players,a->data.player_manager,true)&&
  a->data.players.source_net_sync_identity&&a->data.players.source_player_list_identity&&
  a->data.players.source_net_sync_identity!=a->data.players.source_player_list_identity&&
  marvel_original_product_messages_owns_player_2_1''')
s=one(s,'static bool character_prefix_nested_scope(NativeApp*a,const MarvelStage01ProductGlobalData*d){','''static bool character_prefix_ctor_achievement(void*u,const MarvelProductPlayerSaveRegistry*r,const MarvelSourceSaveGame*s,uint64_t*out){
 NativeApp*a=u;SDL_mutex*lock=NULL;uint64_t actual=0;
 if(!out||*out||!character_prefix_player_scope(a,r)||s!=&a->data.save.save||!s->id||s->player_index!=INT32_MAX||
    s->source_player_index_assigned||!s->source_achievement_map||!s->source_achievement_map_identity||
    !s->source_validate_achievements||s->source_achievement_manager_identity||s->source_achievement_count||
    s->source_stat_list_created||a->settings.engine.save_slots!=1||a->data.engine.save_slots!=1||
    a->messages.achievement_owner||a->achievements.count||a->achievements.ready||
    !marvel_original_product_messages_achievement_ctor(&a->messages,&actual,&lock)||!actual||!lock)return false;
 *out=actual;return true;
}
static bool character_prefix_nested_scope(NativeApp*a,const MarvelStage01ProductGlobalData*d){''')
s=one(s,'!s->id||s->player_index||s->save_slot||!s->is_local','!s->id||!s->source_player_index_assigned||s->player_index||s->save_slot||!s->is_local')
s=one(s,'!s->source_collections_constructed||s->source_collections_reset','''!s->source_collections_constructed||!s->source_validate_achievements||!s->source_achievement_map_identity||
    s->source_achievement_manager_identity!=a->messages.achievement_identity||s->source_achievement_count||
    !s->source_stat_list_identity||s->source_collections_reset''')
s=one(s,'!d->character_source_list_identity||d->character_count','''!d->character_source_list_identity||!d->character_directory_identity||!d->character_files_identity||
    d->character_files_count!=15||d->character_count''')
s=one(s,'if(!t->key||t->key!=a->local.stats[i].id','if(!t->source_identity||!t->key||t->key!=a->local.stats[i].id')
s=one(s,'if(!a||!name||!extent||count!=15||!character_prefix_nested_scope(a,d)||a->character_probe_live||','''if(!a||!name||!extent||count!=15||!character_prefix_nested_scope(a,d)||a->character_probe_live||
    name!=d->character_source_files[0].name||extent!=d->character_source_files[0].extent||!d->character_source_files[0].identity||''')
s=one(s,'volatile uint32_t*w=marvel_smoke_record+976;const MarvelSourceSaveGame*s=&d->save.save;','''const MarvelSourceSaveGame*s=&d->save.save;
 uint64_t ids[47]={d->players.source_net_sync_identity,d->players.source_player_list_identity};
 for(unsigned j=0;j<5;j++)ids[2+j]=s->source_ctor_collections[j];
 ids[7]=s->source_achievement_map_identity;ids[8]=s->source_stat_list_identity;
 for(unsigned j=0;j<19;j++)ids[9+j]=s->source_stats[j].source_identity;
 ids[28]=d->character_source_list_identity;ids[29]=d->character_directory_identity;ids[30]=d->character_files_identity;
 for(unsigned j=0;j<15;j++){if(!d->character_source_files[j].name[0]||!d->character_source_files[j].extent)return false;ids[31+j]=d->character_source_files[j].identity;}
 ids[46]=s->source_achievement_manager_identity;
 for(unsigned j=0;j<47;j++){
  if(!ids[j]||ids[j]==d->player_manager||ids[j]==s->id||ids[j]==a->singletons.character||ids[j]==a->initial.identity)return false;
  for(unsigned k=0;k<j;k++)if(ids[k]==ids[j])return false;
 }
 volatile uint32_t*identity=marvel_smoke_record+1088;
 for(unsigned j=0;j<47;j++)identity[1+j]=(uint32_t)ids[j];
 identity[48]=s->source_validate_achievements;identity[49]=s->source_player_index_assigned;identity[50]=(uint32_t)d->character_files_count;
 identity[51]=(uint32_t)d->character_source_files[0].identity;identity[52]=s->player_index;identity[0]=100;
 volatile uint32_t*w=marvel_smoke_record+976;''')
# Existing actual source ctor callback saw pre-base seat field: selected source explicitly retains original initial Int32.MaxValue until base return.
s=one(s,'s&&s->id&&s->player_index==i&&!s->save_slot','''s&&s->id&&
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
 (!s->source_player_index_assigned?s->player_index==INT32_MAX:s->player_index==i)&&
#else
 s->player_index==i&&
#endif
 !s->save_slot''')
s=one(s,',character_prefix_editor,character_prefix_max_players,character_prefix_save_system',',character_prefix_editor,character_prefix_max_players,character_prefix_save_system,character_prefix_ctor_achievement')
a.write_text(s)
