#include "marvel_stage01_source_save_owner.h"
#include <string.h>
static const uint8_t player_name[]="KING"; /* original PlayerSave ctor/reset #13347/#13361 */
static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool rank_field(void *ctx,const MarvelCookedGlobalField *f)
{
    MarvelSourceSaveSettings*s=ctx;
    if(!f->list&&!strcmp(f->owner,"GameSettings")&&!strcmp(f->name,"HeroRanks")){
        if(f->kind!=MARVEL_GLOBAL_LIST_COUNT||f->u.count>128)return false;
        s->count=f->u.count;return true;
    }
    if(!f->list||strcmp(f->list,"HeroRanks")||strcmp(f->owner,"HeroRank"))return true;
    if(f->index>=s->count||f->kind!=MARVEL_GLOBAL_I32||f->width!=1)return false;
    MarvelSourceHeroRank*r=s->ranks+f->index;
    if(!strcmp(f->name,"Reward")){if(r->fields&1)return false;r->reward=f->u.ints[0];r->fields|=1;}
    else if(!strcmp(f->name,"XPRequirement")){if(r->fields&2)return false;r->xp_requirement=f->u.ints[0];r->fields|=2;}
    else return false;
    return true;
}
bool marvel_source_save_settings_read(MarvelCookedBytes b,MarvelSourceSaveSettings *out)
{
    if(!out||!b.size||!b.data)return false;
    MarvelSourceSaveSettings s={.source=b};MarvelCookedStage01Globals g={0};MarvelCookedGameSettingsOps ops={.ctx=&s,.field=rank_field};
    if(marvel_cooked_game_settings_read(b,&ops,&g,NULL)!=MARVEL_GAME_SETTINGS_OK||!s.count)return false;
    for(size_t i=0;i<s.count;++i)if(s.ranks[i].fields!=3)return false;
    s.ready=true;*out=s;return true;
}
static bool live(MarvelSourceSaveOwner *o,uint64_t id)
{return o&&o->live&&!o->failed&&o->save.id==id&&o->ops&&o->ops->owns_catalog(o->ops->ctx,o->save.catalog,o->save.stages,o->save.settings);}
bool marvel_source_save_create_new(MarvelSourceSaveOwner *o,const MarvelSourceSaveOps *ops,uint64_t *serial,uint64_t storage,
    uint64_t gen,unsigned player,unsigned slot,const MarvelSourceCharacterCatalog *c,const MarvelStageDataCatalogOwner *stages,
    const MarvelSourceSaveSettings *settings)
{
    if(!o||o->live||o->failed||!ops||!ops->owns_missing_native_slot||!ops->owns_catalog||!ops->send_original_done_loading9||
        !ops->read_cheat_active||!ops->read_original_dlc_unlocked||!serial||!storage||!gen||!c||!c->sealed||c->failed||
        c->count>MARVEL_SOURCE_MAX_CHARACTERS||!stages||!stages->live||stages->count>64||!settings||!settings->ready||
        *serial>UINT64_MAX-c->count-1||!ops->owns_catalog(ops->ctx,c,stages,settings)||
        !ops->owns_missing_native_slot(ops->ctx,storage,gen,player,slot))return false;
    *o=(MarvelSourceSaveOwner){.ops=ops};
    MarvelSourceSaveGame *s=&o->save;
    *s=(MarvelSourceSaveGame){.id=++*serial,.generation=gen,.storage=storage,.player_index=player,.save_slot=slot,
        .catalog=c,.settings=settings,.stages=stages,.hero_count=c->count,.stage_count=stages->count,
        .player_name={player_name,sizeof player_name-1},.vibration=true,.is_local=true,.save_disabled=true};
    /* Original SaveGame.Reset #407, ResetHeroProgression #414 and
     * HeroInfo.Reset #376; genuine source UnlockCondition empty -> state1,
     * else locked0. Legal acceptance ctor default false, NEVER set here. */
    for(size_t i=0;i<c->count;++i){
        const MarvelStage01CharacterInfo *r=c->rows[i];
        const MarvelCookedRoleField *u=marvel_stage01_character_info_field(r,"UnlockCondition");
        if(!u||u->kind!=MARVEL_ROLE_STRING||u->width!=1){o->failed=true;return false;}
        s->heroes[i]=(MarvelSourceSaveHero){.id=++*serial,.character=r->character_info,.lock_state=u->value.text[0].size?0:1};
    }
    for(size_t i=0;i<stages->count;++i){
        s->stage[i].stage=marvel_stage_data_catalog_at(stages,i);
        if(!s->stage[i].stage){o->failed=true;return false;}
    }
    s->loaded=true;s->ready=true;o->live=true;
    /* Source SaveBase.DoneLoading #13409 global MessageSystem type9. */
    if(!ops->send_original_done_loading9(ops->ctx,s->id)){o->failed=true;return false;}
    return true;
}
bool marvel_source_save_mark_used(MarvelSourceSaveOwner *o,uint64_t id,uint64_t participant)
{
    if(!live(o,id)||!participant||o->save.used)return false;
    o->save.used=true;o->save.owner=participant;o->save.save_disabled=false;return true;
}
bool marvel_source_save_read_ready(MarvelSourceSaveOwner *o,uint64_t id,bool *ready,bool *accepted)
{
    if(!live(o,id)||!ready||!accepted)return false;
    const MarvelSourceSaveGame*s=&o->save;
    *ready=s->loaded&&!s->request_load&&!s->request_save&&!s->request_merge&&!s->request_delete;
    *accepted=s->accepted_eula;return true;
}
bool marvel_source_save_read_story(MarvelSourceSaveOwner *o,uint64_t id,bool *progress,MarvelCookedBytes *last)
{
    if(!live(o,id)||!progress||!last)return false;
    *last=o->save.last_story_stage;*progress=last->size!=0;return true;
}
bool marvel_source_save_hero_locked(MarvelSourceSaveOwner *o,uint64_t id,const MarvelStage01CharacterInfo *c,bool *out)
{
    if(!live(o,id)||!c||!out)return false;
    bool cheat;
    if(!o->ops->read_cheat_active(o->ops->ctx,52,&cheat))return false;
    if(cheat){*out=false;return true;}
    const MarvelCookedRoleField *f=marvel_stage01_character_info_field(c,"DLCRequirement");
    if(!f||f->kind!=MARVEL_ROLE_STRING||f->width!=1)return false;
    if(f->value.text[0].size){
        bool dlc;if(!o->ops->read_original_dlc_unlocked(o->ops->ctx,f->value.text[0],&dlc))return false;
        *out=!dlc;return true;
    }
    for(size_t i=0;i<o->save.hero_count;++i)if(o->save.catalog->rows[i]==c&&o->save.heroes[i].character==c->character_info){
        *out=o->save.heroes[i].lock_state==0;return true;
    }
    return false;
}
static size_t stage_index(MarvelSourceSaveGame *s,MarvelCookedBytes id)
{
    for(size_t i=0;i<s->stage_count;++i)if(same(id,s->stage[i].stage->occurrence.row.name))return i;
    return SIZE_MAX;
}
static bool unlocked(MarvelSourceSaveGame *s,size_t i,uint64_t visiting,bool *out)
{
    if(i>=s->stage_count||i>=64||(visiting&(UINT64_C(1)<<i)))return false;
    visiting|=UINT64_C(1)<<i;
    MarvelCookedBytes req=s->stage[i].stage->occurrence.row.prerequisites;
    size_t start=0;*out=true;
    /* Source StageData prerequisites ordered comma-separated StageID,
     * missing source StageID.GetStage genuinely skipped (#420).
     * Recursively must be unlocked AND completed. */
    for(size_t k=0;k<=req.size;++k)if(k==req.size||req.data[k]==','){
        if(k>start){
            size_t j=stage_index(s,(MarvelCookedBytes){req.data+start,k-start});
            if(j!=SIZE_MAX){
                bool u;if(!unlocked(s,j,visiting,&u))return false;
                if(!u||!s->stage[j].completed){*out=false;return true;}
            }
        }
        start=k+1;
    }
    return true;
}
bool marvel_source_save_stage_locked(MarvelSourceSaveOwner *o,uint64_t id,const MarvelStageDataObject *stage,bool *out)
{
    if(!live(o,id)||!stage||!out)return false;
    /* MissionSelectItem.Setup #1927 has real index0 special unlocked/
     * completed presentation. It does not mark SaveGame completion. */
    if(stage->occurrence.row.index==0){*out=false;return true;}
    bool cheat;if(!o->ops->read_cheat_active(o->ops->ctx,51,&cheat))return false;
    if(cheat){*out=false;return true;}
    size_t i=stage_index(&o->save,stage->occurrence.row.name);bool u;
    if(i==SIZE_MAX||o->save.stage[i].stage!=stage||!unlocked(&o->save,i,0,&u))return false;
    *out=!u;return true;
}
bool marvel_source_save_rank_rewards(MarvelSourceSaveOwner *o,uint64_t id,int32_t ci,int32_t *hp,int32_t *energy)
{
    if(!live(o,id)||!hp||!energy)return false;
    *hp=*energy=0;
    if(ci<0||(size_t)ci>=o->save.hero_count)return true; /* original StartGame rank lookup guard */
    const MarvelSourceSaveSettings*s=o->save.settings;
    int32_t xp=o->save.heroes[ci].total_xp;
    size_t rank=0;
    while(rank<s->count&&xp>=s->ranks[rank].xp_requirement)++rank; /* original ConvertXPToRank #3651 */
    for(size_t i=0;i<rank&&i<s->count;++i){if(s->ranks[i].reward==1)++*hp;if(s->ranks[i].reward==2)++*energy;}
    return true;
}
