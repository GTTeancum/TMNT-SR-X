#!/usr/bin/env python3
from pathlib import Path
import sys
p=Path(sys.argv[1])/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:100])
 return s.replace(a,b,1)
a=p/'marvel_stage01_source_save_owner.h';s=a.read_text()
s=one(s,'bool source_validate_achievements;','bool source_validate_achievements,source_player_index_assigned;\n uint64_t source_achievement_manager_identity;')
a.write_text(s)
a=p/'marvel_stage01_source_save_owner.c';s=a.read_text()
# Original SaveBase initializes player index int.MaxValue; PlayerSave writes actual reflected seat argument after base stats.
s=one(s,'o->save.source_validate_achievements=true;','o->save.source_validate_achievements=true;\n    o->save.player_index=INT32_MAX;')
s=one(s,'if(!s->source_achievement_map_identity||!s->source_validate_achievements||!s->source_stat_list_identity)return false;',
'''if(!s->source_achievement_map_identity||!s->source_validate_achievements||!s->source_achievement_manager_identity||
       !s->source_stat_list_identity||!s->source_player_index_assigned)return false;''')
a.write_text(s)
a=p/'marvel_product_player_save_registry.h';s=a.read_text()
s=one(s,'bool (*read_init_save_system)(void*,const struct MarvelProductPlayerSaveRegistry*,unsigned,uint64_t*);','''bool (*read_init_save_system)(void*,const struct MarvelProductPlayerSaveRegistry*,unsigned,uint64_t*);
 /* Original mandatory base StatsAchievementsSave.InitAchievements source
    getter, same earlier constructed empty AchievementManager list. */
 bool (*read_ctor_achievement_manager)(void*,const struct MarvelProductPlayerSaveRegistry*,const MarvelSourceSaveGame*,uint64_t*);''')
a.write_text(s)
a=p/'marvel_product_player_save_registry.c';s=a.read_text()
s=one(s,'o->save.source_stat_list_created=true;','''#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
    uint64_t achievement_manager=0;
    if(!source_order||!r->ops->read_ctor_achievement_manager||
       !r->ops->read_ctor_achievement_manager(r->ops->ctx,r,&o->save,&achievement_manager)||!achievement_manager)return fail(r);
    o->save.source_achievement_manager_identity=achievement_manager;
#endif
    o->save.source_stat_list_created=true;''')
s=one(s,'if((source_order&&!marvel_source_save_product_prehero_reset(o))||','''#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
    /* Actual PlayerSave #13347 setter after base StatsAchievementsSave
       ctor returns, before GameSave virtual Reset. */
    if(!source_order||o->save.player_index!=INT32_MAX||o->save.source_player_index_assigned)return fail(r);
    o->save.player_index=i;o->save.source_player_index_assigned=true;
#endif
    if((source_order&&!marvel_source_save_product_prehero_reset(o))||''')
a.write_text(s)
