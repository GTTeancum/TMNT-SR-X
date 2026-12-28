#!/usr/bin/env python3
from pathlib import Path
import sys
p=Path(sys.argv[1])/'egr-stage/experiments/marvel/marvel_product_player_save_registry.c';s=p.read_text()
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:100])
 return s.replace(a,b,1)
s=one(s,'''    MarvelProductLocalServices*l=r->globals->local;
    if(!l||l->stat_count!=19||!marvel_product_local_services_owns(l,MARVEL_GLOBAL_STATS_ADD,l->receipt[MARVEL_GLOBAL_STATS_ADD]))return fail(r);
    #ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
    uint64_t achievement_manager=0;''','''#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
    uint64_t achievement_manager=0;''')
s=one(s,'''    o->save.source_achievement_manager_identity=achievement_manager;
#endif
    o->save.source_stat_list_created=true;
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
    /* Actual StatsManager.GenerateStatList #10606 new List then each
       original Stat ctor and append, retained separate source object ID. */
    if(!source_order||*d->serial>UINT64_MAX-20)return fail(r);
    o->save.source_stat_list_identity=++*d->serial;
#endif''','''    o->save.source_achievement_manager_identity=achievement_manager;
#endif
    MarvelProductLocalServices*l=r->globals->local;
    if(!l||l->stat_count!=19||!marvel_product_local_services_owns(l,MARVEL_GLOBAL_STATS_ADD,l->receipt[MARVEL_GLOBAL_STATS_ADD]))return fail(r);
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
    /* Actual StatsManager.GenerateStatList #10606 new List then each
       original Stat ctor and append. _stats is assigned by #13318 only
       after GenerateStatList returns. */
    if(!source_order||*d->serial>UINT64_MAX-20)return fail(r);
    uint64_t stats_list=++*d->serial;
#else
    o->save.source_stat_list_created=true;
#endif''')
s=one(s,'''    #ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
    /* Actual PlayerSave #13347 setter after base StatsAchievementsSave''','''#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
    o->save.source_stat_list_identity=stats_list;o->save.source_stat_list_created=true;
    /* Actual PlayerSave #13347 setter after base StatsAchievementsSave''')
p.write_text(s)
