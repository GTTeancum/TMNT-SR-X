#include "marvel_original_frontend_occurrence.h"
#include <string.h>
bool marvel_original_frontend_occurrence_bind(MarvelOriginalFrontendOccurrence*o,MarvelFrontendFlow*f,MarvelOriginalFrontendAudio*a)
{
    if(!o||o->flow||o->audio||!f||f->failed||f->audio_pending_setting||
       f->audio_source_occurrence_required||f->audio_occurrence_serial||!a||!a->prepared||a->failed||!a->ops||
       a->ops->reached_menu_request!=marvel_original_frontend_occurrence_claim||a->ops->ctx!=o)return false;
    o->flow=f;o->audio=a;f->audio_source_occurrence_required=true;return true;
}
bool marvel_original_frontend_occurrence_claim(void*u,const char*setting,bool music,MarvelCookedBytes event)
{
    MarvelOriginalFrontendOccurrence*o=u;uint64_t serial=0;MarvelCookedBytes typed={0};bool source_music;
    if(!o||!o->flow||!o->audio||!o->audio->prepared||o->audio->failed||!event.data||!event.size||
       !marvel_original_frontend_audio_setting(o->audio,setting,&source_music,&typed)||source_music!=music||
       typed.size!=event.size||memcmp(typed.data,event.data,event.size)||
       !marvel_frontend_flow_claim_source_audio(o->flow,setting,music,&serial)||serial!=o->last_occurrence+1)return false;
    o->last_occurrence=serial;return true;
}
