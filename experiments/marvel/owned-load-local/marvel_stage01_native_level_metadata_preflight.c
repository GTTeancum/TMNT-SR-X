#include "marvel_stage01_native_level_metadata_preflight.h"
#include "marvel_stage01_common_settings.h"
#include "marvel_stage01_engine_shared_settings.h"
#include "marvel_source_sha256.h"
#include "viewers.h"
#include <string.h>

static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{
    return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));
}
static bool span(MarvelCookedBytes a,MarvelCookedBytes b)
{
    return a.data&&a.data==b.data&&a.size&&a.size==b.size;
}
static bool request(const MarvelProductLevelView *v,size_t *at,size_t attack,size_t damage,
    uint32_t kind,MarvelCookedBytes source_key,int32_t size)
{
    if (!source_key.size) return true;
    if (!source_key.data || *at>=v->trailer->attack_pool_count) return false;
    const MarvelProductAttackPoolRequest *r=v->attack_pools+*at;
    if (r->attack_ordinal!=attack || r->damage_ordinal!=damage || r->request_kind!=kind ||
        r->persistent!=1 || r->size!=size ||
        !marvel_cooked_string_equals(source_key,r->source_key)) return false;
    ++*at;return true;
}
static bool visit(void *opaque,const char *key,const void *bytes,size_t extent)
{
    MarvelStage01LevelMetadataPreflight *p=opaque;
    MarvelProductLevelView v={0};
    p->step=2;
    if(strcmp(key,"level/Level01_story.lvl") || !marvel_product_level_profile_parse(bytes,extent,&v))
        return false;
    p->bytes=(uint32_t)extent;p->version=v.header->version;p->sections=v.trailer->section_count;
    p->metadata_only=v.trailer->metadata_only==1;
    if(!p->metadata_only||v.trailer->stage_ordinal!=p->source->stage_ordinal||
        v.trailer->raw_room_ordinal!=0||v.trailer->original_row_count!=p->catalog->object_count||
        v.trailer->original_group_count!=p->catalog->group_count||
        !span(p->catalog->accepted_scene,p->source->original.scene_bytes) ||
        !p->stage->loaded || p->stage->source!=p->source ||
        !span(p->attacks->catalog.source,p->attack_source) ||
        !span(p->attacks->settings_source,p->source->visits[MARVEL_SOURCE_GAME].decoded))
        return false;
    for(size_t i=0;i<v.trailer->section_count;++i) {
        switch(v.sections[i].mode) {
        case MARVEL_SECTION_NATIVE:++p->native_tables;break;
        case MARVEL_SECTION_SOURCE_OWNER:++p->source_owner_tables;break;
        case MARVEL_SECTION_NO_LOCAL_ROWS:++p->no_local_tables;break;
        default:return false;
        }
    }
    p->step=3;
    const MarvelCookedBytes source[]={p->source->visits[MARVEL_SOURCE_ENGINE].decoded,
        p->source->visits[MARVEL_SOURCE_GAME].decoded,p->source->visits[MARVEL_SOURCE_STAGES].decoded,
        p->source->original.scene_bytes,p->source->original.playfield_bytes,p->priorities,p->attack_source,
        {p->stage->stage.blob,p->stage->adopted_bytes}};
    for(size_t i=0;i<sizeof source/sizeof source[0];++i) {
        uint8_t digest[32];
        if(!source[i].data||source[i].size!=v.sources[i].byte_extent||v.sources[i].kind!=i+1u)return false;
        marvel_source_sha256(source[i].data,source[i].size,digest);
        if(memcmp(digest,v.sources[i].sha256,32))return false;
        ++p->matched_stamps;
    }
    p->step=4;
    const LvlObject *objects=(const LvlObject*)((const uint8_t*)bytes+v.header->objectsOffset);
    size_t consumed=0;
    for(size_t i=0;i<p->catalog->object_count;++i) {
        const MarvelStage01TypedActor *a=p->catalog->objects+i;
        if(a->is_texture)continue; /* exact distinct Stage static visual owner */
        if(consumed>=v.trailer->join_count)return false;
        const MarvelProductActorJoin *j=v.joins+consumed;
        const LvlObject *o=objects+consumed;
        if(j->source_ordinal!=i||j->emitted_index!=consumed||
            j->source_type!=(uint32_t)a->type||j->field_count!=a->field_count||
            memcmp(j->guid,a->common.id.identity,16)||
            o->pos[0]!=a->common.x||o->pos[1]!=a->common.y||o->pos[2]!=a->common.z)
            return false;
        ++consumed;
    }
    p->matched_joins=(uint32_t)consumed;
    if(consumed!=v.trailer->join_count)return false;
    p->step=5;
    size_t game_count=0;
    while(game_count<v.trailer->setting_count&&!(v.settings[game_count].source_field&MARVEL_SETTING_ENGINE_FIELD))++game_count;
    if(game_count!=76||
        !marvel_stage01_shared_settings_matches(source[1],v.settings,game_count)||
        !marvel_stage01_engine_shared_settings_matches(source[0],v.settings+game_count,v.trailer->setting_count-game_count))
        return false;
    p->matched_settings=v.trailer->setting_count;
    p->step=6;
    if(!p->attacks->mounted_exact||p->attacks->catalog.count!=576||!p->attacks->rows||!p->attacks->damages)
        return false;
    size_t at=0;
    for(size_t i=0;i<p->attacks->catalog.count;++i) {
        const MarvelCookedAttackOccurrence *a=p->attacks->rows+i;
        if(a->source_ordinal!=i)return false;
        size_t chosen=SIZE_MAX;
        for(size_t j=0;j<p->attacks->damage_count;++j)
            if(a->row.damage_type.size&&same(a->row.damage_type,p->attacks->damages[j].name))chosen=j;
        if(chosen==SIZE_MAX)continue;
        const MarvelCookedDamageType *d=p->attacks->damages+chosen;
        if(!request(&v,&at,i,chosen,1,d->slowed_fx,d->slowed_fx_pool)||
            !request(&v,&at,i,chosen,2,d->cosmic_hold_fx,d->cosmic_hold_fx_pool))return false;
    }
    p->matched_pool_requests=(uint32_t)at;
    if(at!=v.trailer->attack_pool_count)return false;
    marvel_source_sha256(bytes,extent,p->level_sha256);
    p->step=7;
#if defined(MARVEL_COMBINED_CLASS_GATE_BUILD)||defined(MARVEL_EAGER_ONE_GATE_BUILD)
#ifdef MARVEL_DIRECT_PARTICLE_GATE_BUILD
    if(!p->direct_particle||!p->particle_pool||!marvel_stage01_direct_particle_preflight(p->direct_particle,p->particle_pool,
        p->source,p->catalog,&v,bytes,extent,p->particle_serial))return false;
    p->step=9;
#endif
#ifdef MARVEL_VISUAL_PACKAGE_GATE_BUILD
    if(!p->visual||!marvel_stage01_visual_package_preflight(p->visual,p->stage,p->catalog,p->priorities,
            bytes,extent,p->visual_serial,p->approved_visual_sha,p->approved_art_sha))return false;
    p->step=8;
#endif
#else
#ifdef MARVEL_VISUAL_PACKAGE_GATE_BUILD
    if(!p->visual||!marvel_stage01_visual_package_preflight(p->visual,p->stage,p->catalog,p->priorities,
            bytes,extent,p->visual_serial,p->approved_visual_sha,p->approved_art_sha))return false;
    p->step=8;
#endif
#ifdef MARVEL_DIRECT_PARTICLE_GATE_BUILD
    if(!p->direct_particle||!p->particle_pool||!marvel_stage01_direct_particle_preflight(p->direct_particle,p->particle_pool,
        p->source,p->catalog,&v,bytes,extent,p->particle_serial))return false;
    p->step=9;
#endif
#endif
#ifdef MARVEL_PLAIN_CLASS_GATE_BUILD
    if(!p->plain_classes||!marvel_stage01_plain_class_preflight(p->plain_classes,p->stage,p->catalog,p->attacks,
        p->particle_pool,p->direct_particle,bytes,extent,p->actual_audio_catalog,p->particle_serial))return false;
    p->step=10;
#endif
    p->accepted=true;
    return true;
}
bool marvel_stage01_native_level_metadata_preflight(MarvelStage01LevelMetadataPreflight *p)
{
    if(!p||p->accepted||!p->source||!p->source->admitted||!p->catalog||!p->stage||!p->attacks||
        !p->priorities.data||!p->attack_source.data)return false;
    p->step=1;
    return gameProductReadLevelCandidate("level/Level01_story.lvl",visit,p);
}
