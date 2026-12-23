#include "marvel_stage01_product_level_writer.h"
#include "marvel_stage01_engine_shared_settings.h"
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>
typedef struct BuildPlan {
    LvlHeader h;
    MarvelProductTrailer trailer;
    MarvelProductSectionDisposition tables[MARVEL_TABLE_COUNT];
    const void *native_bytes[MARVEL_TABLE_COUNT];
    size_t native_size[MARVEL_TABLE_COUNT];
    MarvelProductSourceStamp sources[MARVEL_PRODUCT_SOURCE_COUNT];
    MarvelProductActorJoin joins[412];
    MarvelProductSharedSetting settings[92];
    MarvelProductAttackPoolRequest attack_pools[1152];
    MarvelCookedDamageType damage[128];
    size_t damage_count,total;
    LvlRoom room;
} BuildPlan;
static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{ return a.size==b.size&&(!a.size|| (a.data&&b.data&&!memcmp(a.data,b.data,a.size))); }
static bool native_room_key(MarvelCookedBytes b,const char *name)
{
    if(!b.data||!name||b.size!=strlen(name))return false;
    for(size_t i=0;i<b.size;++i)if((b.data[i]=='\\'?'/':b.data[i])!=(uint8_t)name[i])return false;
    return true;
}
static bool retained(MarvelCookedBytes a,MarvelCookedBytes b)
{ return a.data==b.data&&a.size==b.size&&a.data&&a.size; }
static bool damage(void *ctx,size_t i,const MarvelCookedDamageType *d)
{
    BuildPlan *p=ctx;
    if(i!=p->damage_count||i>=sizeof p->damage/sizeof p->damage[0])return false;
    p->damage[p->damage_count++]=*d;return true;
}
static bool pool(BuildPlan *p,size_t attack,size_t damage_ordinal,uint32_t kind,MarvelCookedBytes key,int32_t size)
{
    if(!key.size)return true;
    if(!key.data||!size||size<0||key.size>=sizeof p->attack_pools[0].source_key||
       memchr(key.data,0,key.size)||p->trailer.attack_pool_count>=1152)return false;
    MarvelProductAttackPoolRequest *r=p->attack_pools+p->trailer.attack_pool_count++;
    *r=(MarvelProductAttackPoolRequest){.attack_ordinal=(uint32_t)attack,.damage_ordinal=(uint32_t)damage_ordinal,
      .request_kind=kind,.size=size,.persistent=1};
    memcpy(r->source_key,key.data,key.size);return true;
}
static bool source_receipts(const MarvelProductMetadataBuild *m,BuildPlan *p)
{
    const MarvelProductLevelSources *s=m->sources;
    const MarvelStage01TypedCatalog *c=m->placed->catalog;
    if(!s||!s->attack_catalog||!m->stage->original||
       !retained(c->accepted_scene,s->scene)||
       !retained(m->stage->original->scene_bytes,s->scene)||
       !retained(m->stage->original->playfield_bytes,s->playfield)||
       !retained((MarvelCookedBytes){m->stage->decoded_stage,m->stage->stage_extent},s->native_stage)||
       !retained(s->attack_catalog->source,s->attacks)||
       !retained(m->settings->original,s->game)||s->attack_catalog->count!=576||
       !s->attack_catalog->occurrences||s->stage_ordinal!=0||s->raw_room_ordinal!=0)return false;
    MarvelCookedBootEngineSettings engine;
    MarvelCookedStage01Globals game;
    const MarvelCookedGameSettingsOps ops={.ctx=p,.damage=damage};
    MarvelCookedStageOccurrence stage;MarvelCookedBytes key;
    if(!marvel_cooked_boot_engine_settings(s->engine,&engine)||
       engine.logical_resolution[0]!=480||engine.logical_resolution[1]!=270||
       marvel_cooked_game_settings_read(s->game,&ops,&game,NULL)!=MARVEL_GAME_SETTINGS_OK||
       p->damage_count!=game.damage_count||
       marvel_cooked_stage_list_occurrence_at(s->stages,s->stage_ordinal,&stage,NULL)!=MARVEL_STAGE_LIST_OK||
       stage.source_ordinal!=s->stage_ordinal||!stage.row.game_stage||stage.row.index!=1||
       !same(stage.row.name,game.first_stage)||!marvel_cooked_string_equals(game.first_stage,"Stage01")||
       stage.row.room_count!=1||!marvel_cooked_stage_room_at(&stage.row,s->raw_room_ordinal,&key)||
       !native_room_key(key,m->stage->actual_scene_key)||
       !marvel_cooked_attack_list_validate(s->attacks)||
       !marvel_stage01_shared_settings_matches(s->game,m->settings->records,m->settings->count)||
       m->settings->count!=76||m->engine_setting_count!=16||
       !marvel_stage01_engine_shared_settings_matches(s->engine,m->engine_settings,m->engine_setting_count))
        return false;
    memcpy(p->settings,m->settings->records,76*sizeof p->settings[0]);
    memcpy(p->settings+76,m->engine_settings,16*sizeof p->settings[0]);
    const MarvelCookedBytes sources[]={s->engine,s->game,s->stages,s->scene,s->playfield,s->priorities,s->attacks,s->native_stage};
    for(size_t i=0;i<MARVEL_PRODUCT_SOURCE_COUNT;++i) {
        if(!sources[i].data||!sources[i].size||sources[i].size>UINT32_MAX)return false;
        p->sources[i]=(MarvelProductSourceStamp){.kind=(uint32_t)i+1,.byte_extent=(uint32_t)sources[i].size};
        marvel_product_sha256(sources[i].data,sources[i].size,p->sources[i].sha256);
    }
    for(size_t i=0;i<s->attack_catalog->count;++i) {
        const MarvelCookedAttackOccurrence *a=s->attack_catalog->occurrences+i;
        if(a->source_ordinal!=i)return false;
        size_t chosen=SIZE_MAX;
        for(size_t j=0;j<p->damage_count;++j)
            if(a->row.damage_type.size&&same(a->row.damage_type,p->damage[j].name))chosen=j;
        if(chosen==SIZE_MAX)continue; /* actual original empty/missing DamageType returns null */
        const MarvelCookedDamageType *d=p->damage+chosen;
        if(!pool(p,i,chosen,1,d->slowed_fx,d->slowed_fx_pool)||
           !pool(p,i,chosen,2,d->cosmic_hold_fx,d->cosmic_hold_fx_pool))return false;
    }
    for(size_t i=0;i<p->trailer.attack_pool_count;++i){
        bool first=true;
        for(size_t j=0;j<i;++j)if(!strcmp(p->attack_pools[i].source_key,p->attack_pools[j].source_key))first=false;
        if(first)++p->trailer.unique_attack_pool_keys;
    }
    return p->trailer.unique_attack_pool_keys==3;
}
static bool section(const MarvelStage01LevelSection *a,const MarvelStage01LevelSection *b)
{
    return a->complete&&b->complete&&a->conversion==b->conversion&&a->count==b->count&&
        a->size==b->size&&(!a->size||(a->bytes&&b->bytes&&!memcmp(a->bytes,b->bytes,a->size)));
}
static bool no_stock(const MarvelStage01LevelSection *source)
{
    return !source->complete&&!source->bytes&&!source->size&&!source->count;
}
static bool native_exact(const MarvelProductMetadataBuild *m)
{
    const MarvelStage01NativeSections *s=m->native_sections;const MarvelStage01PlacedWriter *w=m->placed;
    if(!s||w->count!=412||!m->basics||!m->camera||!m->cinematics||
       !marvel_stage01_verify_paired_stage_metadata(m->stage,w,m->basics,m->stage_appends,m->stage_append_count))return false;
    MarvelStage01NativeSections recomputed={0};
    if(!marvel_stage01_finish_native_basic(m->basics,w,&recomputed)||
       !marvel_stage01_finish_native_cinematics(m->cinematics,w,&recomputed))return false;
    if(!section(&s->basic_anims,&recomputed.basic_anims)||!section(&s->cutscenes,&recomputed.cutscenes)||
       !section(&s->cutscene_casts,&recomputed.cutscene_casts)||!section(&s->cutscene_actions,&recomputed.cutscene_actions)||
       !section(&s->cutscene_players,&recomputed.cutscene_players)||!section(&s->cutscene_vos,&recomputed.cutscene_vos))return false;
    const uint64_t tx=w->conversion;
    MarvelStage01LevelSection objects={w->rows,w->count*sizeof *w->rows,w->count,tx,true};
    const MarvelStage01CamBlockWriter *cam=m->camera;
    MarvelStage01LevelSection blocks={cam->blocks,cam->block_count*sizeof *cam->blocks,cam->block_count,tx,true};
    if(!section(&s->objects,&objects)||!section(&s->camblocks,&blocks)||cam->end_count||
       !s->end_blocks.complete||s->end_blocks.count||s->end_blocks.size||s->end_blocks.conversion!=tx)return false;
    size_t ordinals[255],member_count=0;LvlGroup groups[185];int32_t indices[255];LvlWave waves[175];
    if(!marvel_stage01_group_source_members(w->catalog,ordinals,255,&member_count)||member_count!=255||
       w->catalog->group_count!=185||cam->block_count!=16||cam->wave_count!=175||
       !marvel_stage01_emit_native_groups(w,ordinals,member_count,groups,185,indices,255)||
       !marvel_stage01_finish_native_camblock_waves(cam,w,groups,185,indices,255,waves,175,NULL,0))return false;
    const MarvelStage01LevelSection g={groups,sizeof groups,185,tx,true},
        members={indices,sizeof indices,255,tx,true},v={waves,sizeof waves,175,tx,true};
    if(!section(&s->groups,&g)||!section(&s->group_members,&members)||!section(&s->waves,&v))return false;
    /* The profile never serializes an unsupported stock table as empty
     * complete. Actual source class owner is explicit in trailer. */
    return no_stock(&s->settings)&&no_stock(&s->players)&&no_stock(&s->enemies)&&no_stock(&s->pools)&&
        no_stock(&s->spawners)&&no_stock(&s->equip_pairs)&&no_stock(&s->projectiles)&&no_stock(&s->breakables)&&
        no_stock(&s->triggers)&&no_stock(&s->fxs)&&no_stock(&s->particle_fxs)&&no_stock(&s->particle_projects)&&
        no_stock(&s->emitter_instances)&&no_stock(&s->emitter_patterns)&&no_stock(&s->particle_instances)&&
        no_stock(&s->particle_patterns)&&no_stock(&s->bosses)&&no_stock(&s->pickups)&&no_stock(&s->coordinators)&&
        no_stock(&s->hazards)&&no_stock(&s->autoscrolls)&&no_stock(&s->sequencers)&&no_stock(&s->arrangements)&&
        no_stock(&s->vehicle_spawners)&&no_stock(&s->static_hazards)&&no_stock(&s->room_exits)&&
        no_stock(&s->exotics)&&no_stock(&s->textures);
}
static bool native(BuildPlan *p,MarvelProductTable id,MarvelProductAuthority owner,const void *bytes,
    size_t n,size_t stride,uint32_t *count,uint32_t *offset)
{
    if(!bytes||!n||n>UINT32_MAX||n>SIZE_MAX/stride||p->total>UINT32_MAX||n*stride>UINT32_MAX-p->total)return false;
    *count=(uint32_t)n;*offset=(uint32_t)p->total;
    p->tables[id]=(MarvelProductSectionDisposition){id,MARVEL_SECTION_NATIVE,owner,*offset,*count,*count};
    p->native_bytes[id]=bytes;p->native_size[id]=n*stride;p->total+=n*stride;return true;
}
static void external(BuildPlan *p,MarvelProductTable t,MarvelProductAuthority owner,uint32_t source_count)
{ p->tables[t]=(MarvelProductSectionDisposition){t,MARVEL_SECTION_SOURCE_OWNER,owner,0,0,source_count}; }
static void absent(BuildPlan *p,MarvelProductTable t,MarvelProductAuthority owner)
{ p->tables[t]=(MarvelProductSectionDisposition){t,MARVEL_SECTION_NO_LOCAL_ROWS,owner,0,0,0}; }
static bool build(const MarvelProductMetadataBuild *m,BuildPlan *p)
{
    if(!m||!m->stage||!m->placed||!m->placed->catalog||!m->native_sections||!m->settings||!m->sources||
       !m->stage->actual_scene_key||!m->stage->approved_level_key)return false;
    MarvelNativeLevelKey key;
    if(!marvel_native_level_key(m->stage->actual_stage_key,true,m->stage->approved_level_key,&key)||
       !native_exact(m)||!source_receipts(m,p))return false;
    const MarvelStage01PlacedWriter *w=m->placed;
    const MarvelStage01NativeSections *s=m->native_sections;
    const MarvelStage01TypedCatalog *c=w->catalog;
    size_t actor_types[24]={0},textures=0,equipment=0,projectiles=0,particle_projects=0;
    MarvelCookedBytes projects[3]={0};
    for(size_t i=0;i<c->object_count;++i){
        const MarvelStage01TypedActor *a=c->objects+i;
        if(a->is_texture){++textures;continue;}
        if((unsigned)a->type>=24)return false;
        ++actor_types[a->type];
        const MarvelCookedRoleField *eq=marvel_stage01_typed_scalar(c,a,"Character","EquipmentAnimationPairs");
        if(eq){if(eq->kind!=MARVEL_ROLE_LIST_COUNT||eq->value.count>UINT32_MAX-equipment)return false;equipment+=eq->value.count;}
        if(a->type==MARVEL_COOKED_STAGE_PARTICLE_FX){
            const MarvelCookedRoleField *f=c->fields+a->first_field+2;
            if(a->field_count!=6||f->kind!=MARVEL_ROLE_STRING||strcmp(f->name,"Path")||!f->value.text[0].size)return false;
            bool found=false;for(size_t k=0;k<particle_projects;++k)if(same(projects[k],f->value.text[0]))found=true;
            if(!found){if(particle_projects==3)return false;projects[particle_projects++]=f->value.text[0];}
        }
    }
    for(size_t i=0;i<m->sources->attack_catalog->count;++i)
        if(m->sources->attack_catalog->occurrences[i].row.kind==MARVEL_ATTACK_PROJECTILE)++projectiles;
    size_t enemies=actor_types[MARVEL_COOKED_STAGE_ENEMY]+actor_types[MARVEL_COOKED_STAGE_ENEMY_RUSHER]+
        actor_types[MARVEL_COOKED_STAGE_TROOPER_SHIELD]+actor_types[MARVEL_COOKED_STAGE_BEETLE];
    size_t breaks=actor_types[MARVEL_COOKED_STAGE_BREAKABLE]+actor_types[MARVEL_COOKED_STAGE_CUBE_BREAKABLE];
    size_t pickups=actor_types[MARVEL_COOKED_STAGE_HEALTH_PICKUP]+actor_types[MARVEL_COOKED_STAGE_ENERGY_PICKUP]+actor_types[MARVEL_COOKED_STAGE_CUBE_PICKUP];
    if(c->object_count!=417||enemies!=211||breaks!=13||pickups!=9||textures!=5||particle_projects!=2||
       actor_types[MARVEL_COOKED_STAGE_ANIMATED_SPAWNER]!=11||actor_types[MARVEL_COOKED_STAGE_SOUND_TRIGGER]!=3||
       actor_types[MARVEL_COOKED_STAGE_PARTICLE_FX]!=3||actor_types[MARVEL_COOKED_STAGE_BEETLE]!=1||
       actor_types[MARVEL_COOKED_STAGE_ROOM_EXIT])return false;
    p->h=(LvlHeader){.magic=LVL_MAGIC,.version=LVL_VERSION_MARVEL};p->total=sizeof(LvlHeader);
#define N(ID,F,C,O,T) if(!native(p,ID,MARVEL_AUTH_PLACED,s->F.bytes,s->F.count,sizeof(T),&p->h.C,&p->h.O))return false
    external(p,MARVEL_TABLE_ATTACKS,MARVEL_AUTH_GLOBAL_ATTACK,576);
    N(MARVEL_TABLE_OBJECTS,objects,objectCount,objectsOffset,LvlObject);
    external(p,MARVEL_TABLE_ENEMIES,MARVEL_AUTH_ENEMY,211);
    N(MARVEL_TABLE_CAMBLOCKS,camblocks,camBlockCount,camBlocksOffset,LvlCamBlock);
    N(MARVEL_TABLE_WAVES,waves,waveCount,wavesOffset,LvlWave);
    absent(p,MARVEL_TABLE_ENDS,MARVEL_AUTH_SOURCE_ROOM);
    N(MARVEL_TABLE_GROUPS,groups,groupCount,groupsOffset,LvlGroup);
    N(MARVEL_TABLE_MEMBERS,group_members,groupMemberCount,groupMembersOffset,int32_t);
    external(p,MARVEL_TABLE_SETTINGS,MARVEL_AUTH_GLOBAL_GAME,1);
    external(p,MARVEL_TABLE_PLAYERS,MARVEL_AUTH_CHARACTER_MANAGER,MARVEL_SOURCE_COUNT_EXTERNAL);
    external(p,MARVEL_TABLE_POOLS,MARVEL_AUTH_GAME_OBJECT_POOL,MARVEL_SOURCE_COUNT_EXTERNAL);
    external(p,MARVEL_TABLE_SPAWNERS,MARVEL_AUTH_ANIMATED_SPAWNER,11);
    external(p,MARVEL_TABLE_EQUIP,MARVEL_AUTH_SOURCE_CHARACTER_EQUIPMENT,(uint32_t)equipment);
    external(p,MARVEL_TABLE_PROJECTILES,MARVEL_AUTH_GLOBAL_ATTACK,(uint32_t)projectiles);
    external(p,MARVEL_TABLE_BREAKABLES,MARVEL_AUTH_BREAKABLE,13);
    external(p,MARVEL_TABLE_TRIGGERS,MARVEL_AUTH_SOURCE_TRIGGER,3);
    external(p,MARVEL_TABLE_FX,MARVEL_AUTH_GAME_OBJECT_POOL,MARVEL_SOURCE_COUNT_EXTERNAL);
    external(p,MARVEL_TABLE_PARTICLE_FX,MARVEL_AUTH_PARTICLE_PROJECT,3);
    external(p,MARVEL_TABLE_PARTICLE_PROJECTS,MARVEL_AUTH_PARTICLE_PROJECT,2);
    external(p,MARVEL_TABLE_EMITTER_INSTANCES,MARVEL_AUTH_PARTICLE_PROJECT,MARVEL_SOURCE_COUNT_EXTERNAL);
    external(p,MARVEL_TABLE_EMITTER_PATTERNS,MARVEL_AUTH_PARTICLE_PROJECT,MARVEL_SOURCE_COUNT_EXTERNAL);
    external(p,MARVEL_TABLE_PARTICLE_INSTANCES,MARVEL_AUTH_PARTICLE_PROJECT,MARVEL_SOURCE_COUNT_EXTERNAL);
    external(p,MARVEL_TABLE_PARTICLE_PATTERNS,MARVEL_AUTH_PARTICLE_PROJECT,MARVEL_SOURCE_COUNT_EXTERNAL);
    N(MARVEL_TABLE_BASICS,basic_anims,basicAnimCount,basicAnimsOffset,LvlBasicAnim);
    N(MARVEL_TABLE_CUTSCENES,cutscenes,cutsceneCount,cutscenesOffset,LvlCutscene);
    N(MARVEL_TABLE_CASTS,cutscene_casts,cutsceneCastCount,cutsceneCastsOffset,LvlCutsceneCast);
    N(MARVEL_TABLE_ACTIONS,cutscene_actions,cutsceneActionCount,cutsceneActionsOffset,LvlCutsceneAction);
    N(MARVEL_TABLE_CONTROLLERS,cutscene_players,cutscenePlayerCount,cutscenePlayersOffset,LvlCutscenePlayer);
    external(p,MARVEL_TABLE_BOSSES,MARVEL_AUTH_ENEMY,1);
    external(p,MARVEL_TABLE_PICKUPS,MARVEL_AUTH_PICKUP,9);
    N(MARVEL_TABLE_VOS,cutscene_vos,cutsceneVOCount,cutsceneVOsOffset,LvlCutsceneVO);
#undef N
    for(size_t i=MARVEL_TABLE_COORDINATORS;i<=MARVEL_TABLE_STATIC_HAZARDS;++i)absent(p,(MarvelProductTable)i,MARVEL_AUTH_SOURCE_ROOM);
    p->room=(LvlRoom){.firstObject=0,.objectCount=(int32_t)w->count};
    if(strlen(m->stage->actual_stage_key)>=sizeof p->room.stagePath||strlen(m->stage->actual_scene_key)>=sizeof p->room.scenePath)return false;
    strcpy(p->room.stagePath,m->stage->actual_stage_key);strcpy(p->room.scenePath,m->stage->actual_scene_key);
    if(!native(p,MARVEL_TABLE_ROOMS,MARVEL_AUTH_SOURCE_ROOM,&p->room,1,sizeof p->room,&p->h.roomCount,&p->h.roomsOffset))return false;
    absent(p,MARVEL_TABLE_EXITS,MARVEL_AUTH_SOURCE_ROOM);absent(p,MARVEL_TABLE_EXOTICS,MARVEL_AUTH_SOURCE_ROOM);
    external(p,MARVEL_TABLE_TEXTURES,MARVEL_AUTH_STAGE_ART,5);
    absent(p,MARVEL_TABLE_HOWTOPLAY,MARVEL_AUTH_STAGE_LIST);absent(p,MARVEL_TABLE_SURVIVAL_PORTALS,MARVEL_AUTH_STAGE_LIST);
    absent(p,MARVEL_TABLE_SURVIVAL,MARVEL_AUTH_STAGE_LIST);
    for(size_t i=0;i<w->count;++i) {
        const MarvelStage01ActorJoin *j=w->joins+i;
        if(j->emitted_index!=i||j->source_ordinal>=c->object_count)return false;
        const MarvelStage01TypedActor *a=c->objects+j->source_ordinal;
        if(a->is_texture||memcmp(j->source_guid.identity,a->common.id.identity,16)||a->field_count>UINT32_MAX)return false;
        MarvelProductActorJoin *dst=p->joins+i;
        *dst=(MarvelProductActorJoin){.source_ordinal=(uint32_t)j->source_ordinal,.emitted_index=j->emitted_index,
            .native_kind=(uint32_t)j->native_kind,.packed_kind=(uint32_t)j->packed_kind,.packed_data=j->packed_data,
            .field_count=(uint32_t)a->field_count,.source_type=(uint32_t)a->type};
        memcpy(dst->guid,j->source_guid.identity,16);
    }
    p->h.stringsOffset=(uint32_t)p->total;MarvelProductTrailer *t=&p->trailer;
    t->magic=MARVEL_PRODUCT_TRAILER_MAGIC;t->version=MARVEL_PRODUCT_TRAILER_VERSION;
    t->section_count=MARVEL_TABLE_COUNT;t->source_count=MARVEL_PRODUCT_SOURCE_COUNT;t->join_count=412;t->setting_count=92;
    t->stage_ordinal=(uint32_t)m->sources->stage_ordinal;t->raw_room_ordinal=(uint32_t)m->sources->raw_room_ordinal;
    t->original_row_count=417;t->original_group_count=185;t->metadata_only=1;
    t->sections_offset=sizeof *t;t->sources_offset=t->sections_offset+sizeof p->tables;
    t->joins_offset=t->sources_offset+sizeof p->sources;t->settings_offset=t->joins_offset+sizeof p->joins;
    t->attack_pools_offset=t->settings_offset+sizeof p->settings;
    t->extent=t->attack_pools_offset+t->attack_pool_count*sizeof p->attack_pools[0];
    p->total+=t->extent;return p->total<=UINT32_MAX;
}
static void write_bytes(const BuildPlan *p,uint8_t *b)
{
    memcpy(b,&p->h,sizeof p->h);
    for(size_t i=0;i<MARVEL_TABLE_COUNT;++i)if(p->native_size[i])
        memcpy(b+p->tables[i].native_offset,p->native_bytes[i],p->native_size[i]);
    uint8_t *t=b+p->h.stringsOffset;
    memcpy(t,&p->trailer,sizeof p->trailer);
#define COPY(F,O) memcpy(t+p->trailer.O,p->F,sizeof p->F)
    COPY(tables,sections_offset);COPY(sources,sources_offset);COPY(joins,joins_offset);COPY(settings,settings_offset);
#undef COPY
    memcpy(t+p->trailer.attack_pools_offset,p->attack_pools,p->trailer.attack_pool_count*sizeof p->attack_pools[0]);
}
bool marvel_stage01_write_product_metadata_level(const MarvelProductMetadataBuild *m,void *output,size_t capacity,
    MarvelProductMetadataArtifact *out)
{
    if(!output||!out||(uintptr_t)output%4)return false;
    BuildPlan *p=calloc(1,sizeof *p);if(!p)return false;
    if(!build(m,p)||p->total>capacity||!marvel_level_stage_disjoint(output,p->total,out,sizeof *out)){
        free(p);return false;
    }
    for(size_t i=0;i<MARVEL_TABLE_COUNT;++i)if(p->native_size[i]&&
       !marvel_level_stage_disjoint(output,p->total,p->native_bytes[i],p->native_size[i])){free(p);return false;}
    /* Separate immutable output. All source resource owners must retain
     * their exact bytes, not permit output to overwrite them. */
    const MarvelProductLevelSources *s=m->sources;
    const MarvelCookedBytes all[]={s->engine,s->game,s->stages,s->scene,s->playfield,s->priorities,s->attacks,s->native_stage};
    for(size_t i=0;i<8;++i)if(!marvel_level_stage_disjoint(output,p->total,all[i].data,all[i].size)){free(p);return false;}
    write_bytes(p,output);MarvelProductLevelView view;
    bool ok=marvel_product_level_profile_parse(output,p->total,&view);
    if(ok)*out=(MarvelProductMetadataArtifact){output,p->total,view};
    free(p);return ok;
}
bool marvel_stage01_verify_product_metadata_level(const MarvelProductMetadataBuild *m,const void *bytes,size_t n)
{
    MarvelProductLevelView view;
    if(!marvel_product_level_profile_parse(bytes,n,&view))return false;
    BuildPlan *p=calloc(1,sizeof *p);if(!p)return false;
    if(!build(m,p)||p->total!=n){free(p);return false;}
    uint8_t *expected=malloc(n);if(!expected){free(p);return false;}
    write_bytes(p,expected);const bool ok=!memcmp(expected,bytes,n);
    free(expected);free(p);return ok;
}
