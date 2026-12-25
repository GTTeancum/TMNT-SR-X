#include "marvel_stage01_boss_audio_parameter_bridge.h"
#include <string.h>
bool marvel_stage01_boss_audio_parameter_reached(const void*source,const MarvelOriginalAudioParameter*p,float value)
{
    const MarvelStage01BossEagerRuntime*b=source;const MarvelStage01SubtypeActor*s=b?b->source:NULL;
    const MarvelStage01LiveCharacter*a=s?s->actor:NULL;
    const MarvelStage01SourceRegistryRow*r=NULL;MarvelCommonContext context;
    if(!b||b->failed||!b->audio_write_in_flight||b->audio_write_visits!=b->reset_visits||
       b->audio_written!=(b->reset_visits!=0)||b->reset!=(b->reset_visits!=0)||!b->beam_init||!b->enraged_init||
       !b->outro_init||!s||!a||a->reset_visits!=b->reset_visits||!a->base.initialized||a->failed||a->pool_allocated||!a->admitted||
       a->source->type!=MARVEL_COOKED_STAGE_BEETLE||a->join->source_ordinal!=28||
       !b->session||!b->session->prepared||b->session->failed||!b->session->registry||
       !marvel_stage01_source_registry_find_body(b->session->registry,&a->native.common.obj,&r)||!r||
       r->member_id!=b->member||r->source!=a->source||r->pooled||r->external||
       !marvel_stage01_product_common_read_context(b->session->common,&context)||
       context.active_scene!=a->scene||context.editor||!p||(b->session->registry->class_proof&&p->writes!=b->audio_write_visits)||!marvel_cooked_string_equals(p->name,"BossEnraged")||
       p->minimum!=0.f||p->maximum!=1.f||p->initial!=0.f||value!=0.f)return false;
    return true;
}
bool marvel_stage01_boss_audio_parameter_set(void*ctx,const MarvelStage01BossEagerRuntime*b,const char*name,float v)
{
    MarvelOriginalAudioParameterOwner*owner=ctx;MarvelOriginalAudioParameter p,before;
    if(!owner||!name||strcmp(name,"BossEnraged")||!marvel_original_audio_parameter_read(owner,name,&before)||
       !marvel_stage01_boss_audio_parameter_reached(b,&before,v)||
       !marvel_original_audio_parameter_set(owner,b,name,v)||!marvel_original_audio_parameter_read(owner,name,&p))return false;
    return p.writes==before.writes+1&&p.current==v&&p.target==v;
}
