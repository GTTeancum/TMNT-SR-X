#!/usr/bin/env python3
from pathlib import Path
import sys
q=Path(sys.argv[1]);p=q/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:100])
 return s.replace(a,b,1)
a=p/'marvel_stage01_source_players.h';s=a.read_text()
s=one(s,'size_t class_net_sync_count;','size_t class_net_sync_count;\n    uint64_t source_net_sync_identity,source_player_list_identity;')
a.write_text(s)
a=p/'marvel_stage01_source_players.c';s=a.read_text()
s=one(s,'*m=(MarvelSourcePlayerManager){.id=manager,.serial=serial,.ops=ops,.class_delay_request_save=3.f};','''*m=(MarvelSourcePlayerManager){.id=manager,.serial=serial,.ops=ops,.class_delay_request_save=3.f};
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
    /* Exact source #10343 new _playerNetSync then _playerInfo, before
       source base ctor. Actual native retained fields/empty list backing. */
    if(*serial>UINT64_MAX-2)return false;
    m->source_net_sync_identity=++*serial;
    m->source_player_list_identity=++*serial;
#endif''')
a.write_text(s)
a=p/'marvel_stage01_source_save_owner.h';s=a.read_text()
s=one(s,'const char*key;\n uint8_t type;','const char*key;\n uint8_t type;\n uint64_t source_identity;')
s=one(s,'unsigned source_prehero_clears;','uint64_t source_ctor_collections[5],source_achievement_map_identity,source_stat_list_identity;\n bool source_validate_achievements;\n unsigned source_prehero_clears;')
a.write_text(s)
a=p/'marvel_stage01_source_save_owner.c';s=a.read_text()
s=one(s,'o->save.source_achievement_map=true; /* actual source SaveSlots=1; earlier AchievementManager rows still empty */','''#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
    /* Exact Game SaveGame #394 fields: cube List<string>, vault List<Guid>,
       corps List<Guid>, Heroes List<HeroInfo>, StoryProgress Dictionary.
       Earlier LastStoryStagePlayed string store is empty, not another list.
       The actual native retained field identities are separate from the
       logical SaveGame identity and its later base source Stat list. */
    if(*serial>UINT64_MAX-6)return false;
    o->save.source_ctor_collections[0]=++*serial;
    o->save.source_ctor_collections[1]=++*serial;
    o->save.source_ctor_collections[2]=++*serial;
    o->save.last_story_stage=(MarvelCookedBytes){0};
    o->save.source_ctor_collections[3]=++*serial;
    o->save.source_ctor_collections[4]=++*serial;
    /* Actual mandatory base #13318 ValidateAchievements=true and #13319
       empty achievementLockState dictionary. No new achievement behavior. */
    o->save.source_validate_achievements=true;
    o->save.source_achievement_map_identity=++*serial;
#endif
    o->save.source_achievement_map=true; /* actual source SaveSlots=1; earlier AchievementManager rows still empty */''')
s=one(s,'MarvelSourceSaveGame*s=&o->save;\n    /* Source #407 Vibration setter','''MarvelSourceSaveGame*s=&o->save;
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
    if(!s->source_achievement_map_identity||!s->source_validate_achievements||!s->source_stat_list_identity)return false;
    for(unsigned i=0;i<5;i++)if(!s->source_ctor_collections[i])return false;
#endif
    /* Source #407 Vibration setter''')
a.write_text(s)
a=p/'marvel_product_player_save_registry.c';s=a.read_text()
s=one(s,'o->save.source_stat_list_created=true;\n    for(unsigned j=0;j<19;j++){','''o->save.source_stat_list_created=true;
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
    /* Actual StatsManager.GenerateStatList #10606 new List then each
       original Stat ctor and append, retained separate source object ID. */
    if(!source_order||*d->serial>UINT64_MAX-20)return fail(r);
    o->save.source_stat_list_identity=++*d->serial;
#endif
    for(unsigned j=0;j<19;j++){''')
s=one(s,'o->save.source_stats[j]=(MarvelSourceSaveStat){.key=l->stats[j].id,.type=l->stats[j].source_type};','''o->save.source_stats[j]=(MarvelSourceSaveStat){.key=l->stats[j].id,.type=l->stats[j].source_type};
#ifdef TMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION
       o->save.source_stats[j].source_identity=++*d->serial;
#endif''')
a.write_text(s)
a=p/'marvel_stage01_product_global_data.h';s=a.read_text()
s=one(s,'uint64_t character_source_list_identity; /* actual source #1099 new List before first source file */','''uint64_t character_source_list_identity; /* actual source #1099 new List before first source file */
    uint64_t character_directory_identity,character_files_identity;
    size_t character_files_count;
    struct {char name[192];size_t extent;uint64_t identity;} character_source_files[15];''')
a.write_text(s)
a=p/'marvel_stage01_product_global_data.c';s=a.read_text()
s=one(s,'if(!d->ops->first_character_fileexists||d->character_source_list_identity||d->character_count||*d->serial==UINT64_MAX)return fail(d);\n        d->character_source_list_identity=++*d->serial;','''if(!d->ops->first_character_fileexists||d->character_source_list_identity||d->character_directory_identity||
           d->character_files_identity||d->character_files_count||d->character_count||*d->serial>UINT64_MAX-18)return fail(d);
        d->character_source_list_identity=++*d->serial;
        /* Actual #1106 DirectoryInfo ctor before GetFiles. Native snapshot
           records each genuine returned file and retains a logical FileInfo
           object identity; array is published only after enumeration. */
        d->character_directory_identity=++*d->serial;''')
s=one(s,'char first[192]={0};size_t count=0,first_size=0;bool valid=true;','size_t count=0;bool valid=true;')
s=one(s,'z>=sizeof first','z>=sizeof d->character_source_files[0].name')
s=one(s,'if(!count){memcpy(first,ent.cFileName,z+1);first_size=ent.nFileSizeLow;}\n            ++count;','''for(size_t j=0;j<count;j++)if(!strcmp(d->character_source_files[j].name,ent.cFileName)){valid=false;break;}
            if(!valid)break;
            memcpy(d->character_source_files[count].name,ent.cFileName,z+1);
            d->character_source_files[count].extent=ent.nFileSizeLow;
            d->character_source_files[count].identity=++*d->serial;
            ++count;''')
s=one(s,'if(!FindClose(f)||!valid||error!=ERROR_NO_MORE_FILES||count!=15||!first_size)return fail(d);','''if(!FindClose(f)||!valid||error!=ERROR_NO_MORE_FILES||count!=15)return fail(d);
        d->character_files_count=count;d->character_files_identity=++*d->serial;
        const char*first=d->character_source_files[0].name;size_t first_size=d->character_source_files[0].extent;
        if(!first_size)return fail(d);''')
a.write_text(s)
