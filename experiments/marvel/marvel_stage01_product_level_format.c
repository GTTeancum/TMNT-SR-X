#include "marvel_stage01_product_level_format.h"
#include <string.h>
#include <limits.h>
#include <math.h>
typedef struct TableSpec { size_t count,offset,stride; } TableSpec;
#define T(C,O,S) {offsetof(LvlHeader,C),offsetof(LvlHeader,O),sizeof(S)}
#define SINGLE(O) {SIZE_MAX,offsetof(LvlHeader,O),0}
static const TableSpec tables[MARVEL_TABLE_COUNT]={
 T(attackCount,attacksOffset,LvlAttack),T(objectCount,objectsOffset,LvlObject),
 T(enemyCount,enemiesOffset,LvlEnemy),T(camBlockCount,camBlocksOffset,LvlCamBlock),
 T(waveCount,wavesOffset,LvlWave),T(endBlockCount,endBlocksOffset,LvlWave),
 T(groupCount,groupsOffset,LvlGroup),T(groupMemberCount,groupMembersOffset,int32_t),
 SINGLE(settingsOffset),T(playerClassCount,playerClassesOffset,LvlPlayerClass),
 T(poolCount,poolsOffset,LvlPool),T(spawnerCount,spawnersOffset,LvlSpawner),T(equipPairCount,equipPairsOffset,LvlEquipPair),
 T(projectileCount,projectilesOffset,LvlProjectile),T(breakableCount,breakablesOffset,LvlBreakable),
 T(trigger3DCount,trigger3DsOffset,LvlTrigger3D),T(fxCount,fxOffset,LvlFX),
 T(particleFXCount,particleFXOffset,LvlParticleFX),T(particleProjectCount,particleProjectsOffset,LvlParticleProject),
 T(emitterInstanceCount,emitterInstancesOffset,LvlEmitterInstance),T(emitterPatternCount,emitterPatternsOffset,LvlEmitterPattern),
 T(particleInstanceCount,particleInstancesOffset,LvlParticleInstance),T(particlePatternCount,particlePatternsOffset,LvlParticlePattern),
 T(basicAnimCount,basicAnimsOffset,LvlBasicAnim),T(cutsceneCount,cutscenesOffset,LvlCutscene),
 T(cutsceneCastCount,cutsceneCastsOffset,LvlCutsceneCast),T(cutsceneActionCount,cutsceneActionsOffset,LvlCutsceneAction),
 T(cutscenePlayerCount,cutscenePlayersOffset,LvlCutscenePlayer),T(bossCount,bossesOffset,LvlBoss),
 T(pickupCount,pickupsOffset,LvlPickup),T(cutsceneVOCount,cutsceneVOsOffset,LvlCutsceneVO),
 T(spawnCoordinatorCount,spawnCoordinatorsOffset,LvlSpawnCoordinator),T(hazardCount,hazardsOffset,LvlHazard),
 T(autoScrollCount,autoScrollsOffset,LvlAutoScroll),T(sequencerCount,sequencersOffset,LvlSequencer),
 T(arrangementCount,arrangementsOffset,LvlArrangement),T(vehicleSpawnerCount,vehicleSpawnersOffset,LvlVehicleSpawner),
 T(staticHazardCount,staticHazardsOffset,LvlStaticHazard),T(roomCount,roomsOffset,LvlRoom),
 T(roomExitCount,roomExitsOffset,LvlRoomExit),T(exoticCount,exoticsOffset,LvlExotic),T(textureCount,texturesOffset,LvlTexture),
 T(howToPlayCount,howToPlayOffset,LvlHowToPlaySequence),T(survivalPortalCount,survivalPortalsOffset,LvlSurvivalPortal),
 SINGLE(survivalOffset)
};
#undef T
#undef SINGLE
static uint32_t u32at(const void *p,size_t offset)
{
    uint32_t n;memcpy(&n,(const uint8_t*)p+offset,4);return n;
}
static bool skip(size_t *at,size_t limit,uint32_t count,size_t stride)
{
    if(*at>limit||!stride||count>(limit-*at)/stride)return false;
    *at+=(size_t)count*stride;return true;
}
static bool exact_table(MarvelProductTable t,uint32_t count)
{
    switch(t) {
    case MARVEL_TABLE_OBJECTS:return count==412;
    case MARVEL_TABLE_CAMBLOCKS:return count==16;
    case MARVEL_TABLE_WAVES:return count==175;
    case MARVEL_TABLE_GROUPS:return count==185;
    case MARVEL_TABLE_MEMBERS:return count==255;
    case MARVEL_TABLE_BASICS:return count==60;
    case MARVEL_TABLE_CUTSCENES:case MARVEL_TABLE_CONTROLLERS:return count==30;
    case MARVEL_TABLE_CASTS:return count==140;
    case MARVEL_TABLE_ACTIONS:return count==420;
    case MARVEL_TABLE_VOS:return count==13;
    case MARVEL_TABLE_ROOMS:return count==1;
    default:return false;
    }
}
static bool mode_owner(MarvelProductTable t,uint32_t mode,uint32_t authority)
{
    switch(t) {
    case MARVEL_TABLE_OBJECTS:case MARVEL_TABLE_CAMBLOCKS:case MARVEL_TABLE_WAVES:
    case MARVEL_TABLE_GROUPS:case MARVEL_TABLE_MEMBERS:case MARVEL_TABLE_BASICS:case MARVEL_TABLE_CUTSCENES:
    case MARVEL_TABLE_CASTS:case MARVEL_TABLE_ACTIONS:case MARVEL_TABLE_CONTROLLERS:case MARVEL_TABLE_VOS:
        return mode==MARVEL_SECTION_NATIVE&&authority==MARVEL_AUTH_PLACED;
    case MARVEL_TABLE_ATTACKS:case MARVEL_TABLE_PROJECTILES:return mode==MARVEL_SECTION_SOURCE_OWNER&&authority==MARVEL_AUTH_GLOBAL_ATTACK;
    case MARVEL_TABLE_SETTINGS:return mode==MARVEL_SECTION_SOURCE_OWNER&&authority==MARVEL_AUTH_GLOBAL_GAME;
    case MARVEL_TABLE_PLAYERS:return mode==MARVEL_SECTION_SOURCE_OWNER&&authority==MARVEL_AUTH_CHARACTER_MANAGER;
    case MARVEL_TABLE_POOLS:case MARVEL_TABLE_FX:return mode==MARVEL_SECTION_SOURCE_OWNER&&authority==MARVEL_AUTH_GAME_OBJECT_POOL;
    case MARVEL_TABLE_ENEMIES:case MARVEL_TABLE_BOSSES:return mode==MARVEL_SECTION_SOURCE_OWNER&&authority==MARVEL_AUTH_ENEMY;
    case MARVEL_TABLE_BREAKABLES:return mode==MARVEL_SECTION_SOURCE_OWNER&&authority==MARVEL_AUTH_BREAKABLE;
    case MARVEL_TABLE_PICKUPS:return mode==MARVEL_SECTION_SOURCE_OWNER&&authority==MARVEL_AUTH_PICKUP;
    case MARVEL_TABLE_SPAWNERS:return mode==MARVEL_SECTION_SOURCE_OWNER&&authority==MARVEL_AUTH_ANIMATED_SPAWNER;
    case MARVEL_TABLE_TRIGGERS:return mode==MARVEL_SECTION_SOURCE_OWNER&&authority==MARVEL_AUTH_SOURCE_TRIGGER;
    case MARVEL_TABLE_EQUIP:return mode==MARVEL_SECTION_SOURCE_OWNER&&authority==MARVEL_AUTH_SOURCE_CHARACTER_EQUIPMENT;
    case MARVEL_TABLE_PARTICLE_FX:case MARVEL_TABLE_PARTICLE_PROJECTS:case MARVEL_TABLE_EMITTER_INSTANCES:
    case MARVEL_TABLE_EMITTER_PATTERNS:case MARVEL_TABLE_PARTICLE_INSTANCES:case MARVEL_TABLE_PARTICLE_PATTERNS:
        return mode==MARVEL_SECTION_SOURCE_OWNER&&authority==MARVEL_AUTH_PARTICLE_PROJECT;
    case MARVEL_TABLE_TEXTURES:return mode==MARVEL_SECTION_SOURCE_OWNER&&authority==MARVEL_AUTH_STAGE_ART;
    case MARVEL_TABLE_ROOMS:return mode==MARVEL_SECTION_NATIVE&&authority==MARVEL_AUTH_SOURCE_ROOM;
    case MARVEL_TABLE_HOWTOPLAY:case MARVEL_TABLE_SURVIVAL:case MARVEL_TABLE_SURVIVAL_PORTALS:
        return mode==MARVEL_SECTION_NO_LOCAL_ROWS&&authority==MARVEL_AUTH_STAGE_LIST;
    default:return mode==MARVEL_SECTION_NO_LOCAL_ROWS&&authority==MARVEL_AUTH_SOURCE_ROOM;
    }
}
static bool nested_tables(const uint8_t *b,const LvlHeader *h)
{
    const LvlGroup *groups=(const LvlGroup*)(b+h->groupsOffset);
    const int32_t *members=(const int32_t*)(b+h->groupMembersOffset);
    size_t pos=0;
    for(size_t i=0;i<h->groupCount;++i){
        const LvlGroup *g=groups+i;
        if(g->firstMember<0||g->memberCount<0||(size_t)g->firstMember!=pos||
           (size_t)g->memberCount>h->groupMemberCount-pos)return false;
        pos+=(size_t)g->memberCount;
    }
    if(pos!=h->groupMemberCount)return false;
    for(size_t i=0;i<pos;++i)if(members[i]<0||(uint32_t)members[i]>=h->objectCount)return false;
    const LvlCamBlock *blocks=(const LvlCamBlock*)(b+h->camBlocksOffset);
    const LvlWave *waves=(const LvlWave*)(b+h->wavesOffset);
    pos=0;
    for(size_t i=0;i<h->camBlockCount;++i){
        const LvlCamBlock *c=blocks+i;
        if(c->firstWave<0||c->waveCount<0||(size_t)c->firstWave!=pos||
           c->waveCount>64||(size_t)c->waveCount>h->waveCount-pos||
           c->introWave < -1||c->introWave>=c->waveCount||c->firstEndBlock||c->endBlockCount||
           !isfinite(c->pathPosRatio)||!isfinite(c->pathMin)||!isfinite(c->pathMax)||!isfinite(c->delayStart))
            return false;
        pos+=(size_t)c->waveCount;
    }
    if(pos!=h->waveCount)return false;
    for(size_t i=0;i<pos;++i)if(waves[i].group<0||(uint32_t)waves[i].group>=h->groupCount||
        (waves[i].startActive!=0&&waves[i].startActive!=1)||!isfinite(waves[i].delayToNextWave))return false;
    const LvlCutscene *cuts=(const LvlCutscene*)(b+h->cutscenesOffset);
    const LvlCutscenePlayer *controllers=(const LvlCutscenePlayer*)(b+h->cutscenePlayersOffset);
    const LvlCutsceneCast *casts=(const LvlCutsceneCast*)(b+h->cutsceneCastsOffset);
    const LvlCutsceneAction *actions=(const LvlCutsceneAction*)(b+h->cutsceneActionsOffset);
    const LvlCutsceneVO *vos=(const LvlCutsceneVO*)(b+h->cutsceneVOsOffset);
    size_t nc=0,na=0,nv=0;
    for(size_t i=0;i<h->cutsceneCount;++i){
        const LvlCutscene *c=cuts+i;
        if(controllers[i].cutscene!=(int32_t)i||c->firstCast!=(int32_t)nc||c->firstAction!=(int32_t)na||
           c->castCount<0||c->actionCount<=0||(size_t)c->castCount>h->cutsceneCastCount-nc||
           (size_t)c->actionCount>h->cutsceneActionCount-na)return false;
        for(size_t k=0;k<(size_t)c->castCount;++k) {
            const LvlCutsceneCast *cast=casts+nc+k;
            if(cast->kind<CS_CAST_GAMEOBJECT||cast->kind>CS_CAST_TEXT||
               !memchr(cast->objectName,0,sizeof cast->objectName)||!memchr(cast->animSet,0,sizeof cast->animSet)||
               !memchr(cast->startAnimation,0,sizeof cast->startAnimation))return false;
        }
        for(size_t k=0;k<(size_t)c->actionCount;++k) {
            const LvlCutsceneAction *a=actions+na+k;
            if(a->kind<CS_MARVEL_SPAWN_PLAYER||a->kind>CS_MARVEL_SET_INITIAL_POSITION||
               a->cast < -1||a->cast>=c->castCount||a->targetCast < -1||a->targetCast>=c->castCount||
               a->voCount<0||!isfinite(a->duration))return false;
            if(a->voCount) {
                if(a->kind!=CS_MARVEL_VO_FROM_LIST_TYPED||a->firstVO!=(int32_t)nv||
                   (size_t)a->voCount>h->cutsceneVOCount-nv)return false;
                nv+=(size_t)a->voCount;
            }
        }
        nc+=(size_t)c->castCount;na+=(size_t)c->actionCount;
    }
    if(nc!=h->cutsceneCastCount||na!=h->cutsceneActionCount||nv!=h->cutsceneVOCount)return false;
    for(size_t i=0;i<nv;++i)if(!memchr(vos[i].character,0,sizeof vos[i].character)||
       !memchr(vos[i].sound,0,sizeof vos[i].sound))return false;
    const LvlBasicAnim *basics=(const LvlBasicAnim*)(b+h->basicAnimsOffset);
    for(size_t i=0;i<h->basicAnimCount;++i)if(!basics[i].animSet[0]||
       !memchr(basics[i].animSet,0,sizeof basics[i].animSet)||
       !memchr(basics[i].currentAnimation,0,sizeof basics[i].currentAnimation)||basics[i].initialFrame<0)return false;
    return true;
}
bool marvel_product_level_profile_parse(const void *data,size_t size,MarvelProductLevelView *out)
{
    if(!data||!out||(uintptr_t)data%_Alignof(LvlHeader)||size<sizeof(LvlHeader)||size>UINT32_MAX)return false;
    const uint8_t *b=data;const LvlHeader *h=data;
    if(h->magic!=LVL_MAGIC||h->version!=LVL_VERSION_MARVEL||h->settingsOffset||h->playerClassCount||
       h->stringsOffset<sizeof *h||h->stringsOffset>size||h->stringsOffset%4||
       sizeof(MarvelProductTrailer)>size-h->stringsOffset)return false;
    const uint8_t *start=b+h->stringsOffset;const MarvelProductTrailer *t=(const MarvelProductTrailer*)start;
    if(t->magic!=MARVEL_PRODUCT_TRAILER_MAGIC||t->version!=MARVEL_PRODUCT_TRAILER_VERSION||
       t->extent!=size-h->stringsOffset||t->section_count!=MARVEL_TABLE_COUNT||
       t->source_count!=MARVEL_PRODUCT_SOURCE_COUNT||t->join_count!=h->objectCount||
       t->join_count!=412||t->setting_count!=92||t->stage_ordinal!=0||t->raw_room_ordinal!=0||
       t->original_row_count!=417||t->original_group_count!=185||t->metadata_only!=1||t->attack_pool_count>1152||!t->attack_pool_count||
       t->unique_attack_pool_keys!=3||t->reserved)return false;
    size_t at=sizeof *t;
#define TRAILER(NAME,C,TYPE) \
    if(t->NAME##_offset!=at||!skip(&at,t->extent,t->C,sizeof(TYPE)))return false; \
    const TYPE *NAME=(const TYPE*)(start+t->NAME##_offset);
    TRAILER(sections,section_count,MarvelProductSectionDisposition)
    TRAILER(sources,source_count,MarvelProductSourceStamp)
    TRAILER(joins,join_count,MarvelProductActorJoin)
    TRAILER(settings,setting_count,MarvelProductSharedSetting)
    TRAILER(attack_pools,attack_pool_count,MarvelProductAttackPoolRequest)
#undef TRAILER
    if(at!=t->extent)return false;
    size_t cursor=sizeof *h;
    for(size_t i=0;i<MARVEL_TABLE_COUNT;++i) {
        const MarvelProductSectionDisposition *d=sections+i;
        const TableSpec *s=tables+i;
        const uint32_t count=s->count==SIZE_MAX?0:u32at(h,s->count);
        const uint32_t offset=u32at(h,s->offset);
        if(d->table!=i||!mode_owner((MarvelProductTable)i,d->mode,d->authority)||
           d->native_offset!=offset||d->native_count!=count)return false;
        if(d->mode==MARVEL_SECTION_NATIVE) {
            if(!exact_table((MarvelProductTable)i,count)||d->source_count!=count||offset!=cursor||
               !skip(&cursor,h->stringsOffset,count,s->stride))return false;
        } else {
            if(count||offset)return false;
            if(d->mode==MARVEL_SECTION_NO_LOCAL_ROWS&&d->source_count)return false;
        }
    }
    if(cursor!=h->stringsOffset||!nested_tables(b,h))return false;
    for(size_t i=0;i<t->source_count;++i) {
        if(sources[i].kind!=i+1||!sources[i].byte_extent)return false;
        uint8_t nonzero=0;for(size_t k=0;k<32;++k)nonzero|=sources[i].sha256[k];
        if(!nonzero)return false;
    }
    const LvlObject *objects=(const LvlObject*)(b+h->objectsOffset);
    for(size_t i=0;i<t->join_count;++i){
        const MarvelProductActorJoin *j=joins+i;
        if(j->emitted_index!=i||j->source_ordinal>=t->original_row_count||j->native_kind>63||
           (i&&joins[i-1].source_ordinal>=j->source_ordinal)||j->packed_kind!=(uint32_t)objects[i].kind||
           j->packed_data!=objects[i].data||objects[i].flags&LVL_OBJ_POOLED||
           !memchr(objects[i].name,0,sizeof objects[i].name)||!memchr(objects[i].type,0,sizeof objects[i].type))return false;
        uint8_t nonzero=0;for(size_t k=0;k<16;++k)nonzero|=j->guid[k];if(!nonzero)return false;
        for(size_t k=0;k<i;++k)if(!memcmp(joins[k].guid,j->guid,16))return false;
        const LvlObject *o=objects+i;
        uint32_t limit=0;
        switch(o->kind){
        case LVL_OBJ_OTHER:case LVL_OBJ_CAMERA:case LVL_OBJ_PLAYER_SPAWN:if(o->data!=-1)return false;break;
        case LVL_OBJ_CAMBLOCK:limit=h->camBlockCount;break;
        case LVL_OBJ_BASICANIM:limit=h->basicAnimCount;break;
        case LVL_OBJ_CUTSCENE_PLAYER:limit=h->cutscenePlayerCount;break;
        default:return false; /* no stock unowned payload kind */
        }
        if(limit&&(o->data<0||(uint32_t)o->data>=limit))return false;
    }
    for(size_t i=0;i<t->setting_count;++i){
        const MarvelProductSharedSetting *r=settings+i;
        if((i<76&&(r->source_field&MARVEL_SETTING_ENGINE_FIELD))||
           (i>=76&&!(r->source_field&MARVEL_SETTING_ENGINE_FIELD))||
           !r->byte_count||r->byte_count>16||r->native_offset>sizeof(LvlSettings)||
           r->byte_count>sizeof(LvlSettings)-r->native_offset||(i&&r->source_field<=settings[i-1].source_field))return false;
        for(size_t j=0;j<i;++j)if(r->native_offset<settings[j].native_offset+settings[j].byte_count&&
            settings[j].native_offset<r->native_offset+r->byte_count)return false;
    }
    for(size_t i=0;i<t->attack_pool_count;++i) {
        const MarvelProductAttackPoolRequest *r=attack_pools+i;
        if(r->attack_ordinal>=576||r->size<=0||r->persistent!=1||r->request_kind<1||r->request_kind>2||
           !r->source_key[0]||!memchr(r->source_key,0,sizeof r->source_key)||
           (i&&(attack_pools[i-1].attack_ordinal>r->attack_ordinal||
            (attack_pools[i-1].attack_ordinal==r->attack_ordinal&&attack_pools[i-1].request_kind>=r->request_kind))))return false;
    }
    size_t unique=0;
    for(size_t i=0;i<t->attack_pool_count;++i) {
        bool first=true;for(size_t k=0;k<i;++k)if(!strcmp(attack_pools[i].source_key,attack_pools[k].source_key))first=false;
        if(first)++unique;
    }
    if(unique!=t->unique_attack_pool_keys)return false;
    const LvlRoom *room=(const LvlRoom*)(b+h->roomsOffset);
    if(room->firstObject||room->objectCount!=(int32_t)h->objectCount||
       !memchr(room->stagePath,0,sizeof room->stagePath)||!memchr(room->scenePath,0,sizeof room->scenePath)||
       strcmp(room->stagePath,"stage/Level/Scene2d/Level01/Level01.stg")||
       strcmp(room->scenePath,"Level/Scene2d/Level01/Level01"))return false;
    *out=(MarvelProductLevelView){h,t,sections,sources,joins,settings,attack_pools};return true;
}
